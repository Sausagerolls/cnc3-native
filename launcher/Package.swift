// swift-tools-version:5.9
import PackageDescription

let package = Package(
    name: "CNC3Launcher",
    platforms: [.macOS(.v14)],
    targets: [
        .executableTarget(name: "CNC3Launcher"),
        .testTarget(name: "CNC3LauncherTests", dependencies: ["CNC3Launcher"]),
    ]
)
