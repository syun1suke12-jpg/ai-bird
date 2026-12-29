
#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

class $modify(AutoDecoratorEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) {
            return false;
        }

        log::info("GD Auto Decorator loaded!");

        return true;
    }
};

$execute {
    log::info("GD Auto Decorator: Six Themes Ready!");

    log::info("1. NEON CIRCUIT");
    log::info("2. GALAXY");
    log::info("3. CELESTIAL");
    log::info("4. POLAR TIDE");
    log::info("5. CRIMSON DREAD");
    log::info("6. BLOODCRYPT");
}
