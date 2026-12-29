# GD Auto Decorator — Geode fix source v0.1.1

Target configuration: Geometry Dash 2.2091, Geode v6.2.0, Android arm64.

This package is a revised Geode source scaffold, not a compiled or verified `.geode` mod.
It corrects the project metadata/build workflow attempt and keeps the six theme JSON files.

The C++ entry point only logs that the mod loaded. It does NOT yet provide an in-game
theme menu, auto-decoration placement, preview, or undo.

Upload the CONTENTS of this ZIP to the root of the GitHub repository, replacing the
previous `mod.json`, `CMakeLists.txt`, `src/main.cpp`, `.github/workflows/build.yml`,
and theme JSON files. Then run the GitHub Actions workflow. If the build fails, share
the full Actions log. Do not install a package unless the workflow successfully
produces a `.geode` artifact and Geode accepts it.
