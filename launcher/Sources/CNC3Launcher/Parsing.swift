import Foundation

enum Target: String, CaseIterable, Identifiable {
    case ios, android, mac
    var id: String { rawValue }
    var label: String {
        switch self {
        case .ios: "iPhone or iPad"
        case .android: "Android"
        case .mac: "This Mac"
        }
    }
}

/// What the player wants to install.
enum Title: String, CaseIterable, Identifiable {
    case tiberium, kane, both
    var id: String { rawValue }
    var label: String {
        switch self {
        case .tiberium: "Tiberium Wars"
        case .kane: "Kane's Wrath"
        case .both: "Both"
        }
    }
    var games: [Game] { self == .both ? Game.allCases : [self == .kane ? .kane : .tiberium] }
}

enum Game: String, CaseIterable {
    case tiberium, kane
    /// The name of the installed app
    var name: String { self == .kane ? "Kane's Wrath" : "Tiberium Wars" }
    var program: String { self == .kane ? "RetailExe/1.2/cnc3ep1.dat" : "RetailExe/1.9/cnc3game.dat" }
    var steamFolder: String { self == .kane ? "Command and Conquer 3 - Kane's Wrath" : "Command and Conquer 3 Tiberium Wars" }
    var bundle: String { "io.github.sausagerolls.cnc3" + (self == .kane ? ".kane" : "") }
    /// Each game is an app of its own, so it needs its own app ID.
    func appID(from base: String) -> String { base.isEmpty || self == .tiberium ? base : base + ".kane" }
}

/// One line of `cnc3.sh doctor` or `cnc3.sh files`.
struct Requirement: Identifiable, Equatable {
    let id: String
    let name: String
    let detail: String
    let isInstalled: Bool
    /// "auto", "settings", a web address, or nothing
    let fix: String
    /// Set when the list covers both games
    var game: Game? = nil
    var fixID: String { game == nil ? id : String(id.dropFirst(game!.rawValue.count + 1)) }

    func belonging(to game: Game) -> Requirement {
        Requirement(id: game.rawValue + "." + id, name: Game.allCases.contains(where: { name.hasPrefix($0.name) }) ? name : "\(name) (\(Title(rawValue: game.rawValue)!.label))", detail: detail, isInstalled: isInstalled, fix: fix, game: game)
    }

    var link: URL? { isInstalled ? nil : URL(string: fix).flatMap { $0.scheme == "https" ? $0 : nil } }

    static func parse(_ output: String) -> [Requirement] {
        output.split(separator: "\n").compactMap { line in
            let f = line.split(separator: "|", omittingEmptySubsequences: false).map(String.init)
            guard f.count == 5, f[0] == "OK" || f[0] == "MISSING" else { return nil }
            return Requirement(id: f[1], name: f[2], detail: f[3], isInstalled: f[0] == "OK", fix: f[4])
        }
    }
}

/// An `id|name` line of `cnc3.sh devices` or `cnc3.sh teams`.
struct Choice: Identifiable, Hashable {
    let id: String
    let name: String

    static func parse(_ output: String) -> [Choice] {
        output.split(separator: "\n").compactMap { line in
            let f = line.split(separator: "|", maxSplits: 1).map(String.init)
            return f.count == 2 ? Choice(id: f[0], name: f[1]) : nil
        }
    }
}

enum GameFolder {
    /// The folder of a game: the chosen one, or one up to four levels below it, such as a Steam library or a whole drive.
    static func find(_ game: Game, in root: URL) -> URL? {
        let manager = FileManager.default
        var level = [root]
        if root.lastPathComponent.lowercased() == "retailexe" { level.append(root.deletingLastPathComponent()) }
        for _ in 0...4 {
            for folder in level where manager.fileExists(atPath: folder.appendingPathComponent(game.program).path) { return folder }
            level = level.flatMap { folder in
                ((try? manager.contentsOfDirectory(at: folder, includingPropertiesForKeys: [.isDirectoryKey], options: [.skipsHiddenFiles, .skipsPackageDescendants])) ?? [])
                    .filter { (try? $0.resourceValues(forKeys: [.isDirectoryKey]).isDirectory) == true }
            }.sorted { $0.path < $1.path }
        }
        return nil
    }

    /// Where Steam puts a game on a Mac: in a CrossOver bottle, or in a library on another drive.
    static func usual(_ game: Game) -> URL? {
        let manager = FileManager.default
        let name = "steamapps/common/" + game.steamFolder
        func inside(_ path: String) -> [String] { ((try? manager.contentsOfDirectory(atPath: path)) ?? []).map { path + "/" + $0 } }
        let bottles = inside(NSHomeDirectory() + "/Library/Application Support/CrossOver/Bottles").map { $0 + "/drive_c/Program Files (x86)/Steam" }
        let drives = (inside("/Volumes") + [NSHomeDirectory()]).flatMap { [$0 + "/SteamLibrary", $0 + "/Steam"] }
        return (bottles + drives).map { URL(fileURLWithPath: $0 + "/" + name) }.first { manager.fileExists(atPath: $0.appendingPathComponent(game.program).path) }
    }
}
