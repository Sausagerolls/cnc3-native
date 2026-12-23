import XCTest
@testable import CNC3Launcher

final class ParsingTests: XCTestCase {
    private var root: URL!

    override func setUpWithError() throws {
        root = FileManager.default.temporaryDirectory.appendingPathComponent(UUID().uuidString)
        try FileManager.default.createDirectory(at: root, withIntermediateDirectories: true)
    }
    override func tearDownWithError() throws { try FileManager.default.removeItem(at: root) }

    private func makeGame(_ path: String, _ title: Game = .tiberium) throws -> URL {
        let folder = root.appendingPathComponent(path)
        try FileManager.default.createDirectory(at: folder.appendingPathComponent(title.program).deletingLastPathComponent(), withIntermediateDirectories: true)
        try Data().write(to: folder.appendingPathComponent(title.program))
        return folder
    }

    func testFindsTheGameInALibrary() throws {
        let game = try makeGame("SteamLibrary/steamapps/common/Tiberium")
        XCTAssertEqual(GameFolder.find(.tiberium, in: root)?.standardizedFileURL.path, game.standardizedFileURL.path)
        XCTAssertEqual(GameFolder.find(.tiberium, in: game)?.standardizedFileURL.path, game.standardizedFileURL.path)
        XCTAssertEqual(GameFolder.find(.tiberium, in: game.appendingPathComponent("RetailExe"))?.standardizedFileURL.path, game.standardizedFileURL.path)
    }

    func testFindsNothingInAnEmptyFolder() { XCTAssertNil(GameFolder.find(.tiberium, in: root)) }

    func testFindsEachGameInOneLibrary() throws {
        let first = try makeGame("Library/common/A"), second = try makeGame("Library/common/B", .kane)
        XCTAssertEqual(GameFolder.find(.tiberium, in: root)?.standardizedFileURL.path, first.standardizedFileURL.path)
        XCTAssertEqual(GameFolder.find(.kane, in: root)?.standardizedFileURL.path, second.standardizedFileURL.path)
    }

    func testListsForBothGamesStayApart() {
        let item = Requirement.parse("MISSING|dll|d3dx9_29.dll|Not found|auto")[0]
        let both = Game.allCases.map { item.belonging(to: $0) }
        XCTAssertEqual(Set(both.map(\.id)).count, 2)
        XCTAssertEqual(both.map(\.fixID), ["dll", "dll"])
        XCTAssertEqual(both[1].name, "d3dx9_29.dll (Kane's Wrath)")
    }

    func testAppIDs() {
        XCTAssertEqual(Game.tiberium.appID(from: "a.b"), "a.b")
        XCTAssertEqual(Game.kane.appID(from: "a.b"), "a.b.kane")
        XCTAssertEqual(Title.both.games, [.tiberium, .kane])
    }

    func testRequirements() {
        let found = Requirement.parse("OK|rust|Rust|1.98|\nnoise\nMISSING|xcode|Xcode|Not found|https://example.com\nMISSING|java|Java|Not found|auto\n")
        XCTAssertEqual(found.map(\.id), ["rust", "xcode", "java"])
        XCTAssertEqual(found.map(\.isInstalled), [true, false, false])
        XCTAssertNil(found[0].link)
        XCTAssertEqual(found[1].link?.host, "example.com")
        XCTAssertNil(found[2].link)
    }

    func testDevices() {
        XCTAssertEqual(Choice.parse("a1|My phone\n\nbad\n"), [Choice(id: "a1", name: "My phone")])
    }
}
