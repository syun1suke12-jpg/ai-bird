
#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

class $modify(AutoDecoratorEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) {
            return false;
        }

        auto menu = CCMenu::create();

        auto label = CCLabelBMFont::create(
            "AUTO DECORATOR",
            "bigFont.fnt"
        );

        auto button = CCMenuItemLabel::create(
            label,
            this,
            menu_selector(AutoDecoratorEditorUI::onOpenDecorator)
        );

        menu->addChild(button);

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        menu->setPosition(
            CCPoint(105, winSize.height - 45)
        );

        this->addChild(menu, 1000);

        return true;
    }

    void onOpenDecorator(CCObject*) {
        FLAlertLayer::create(
            "GD Auto Decorator",
            "Choose Decoration Theme\n\n"
            "1. NEON CIRCUIT\n"
            "2. GALAXY\n"
            "3. CELESTIAL\n"
            "4. POLAR TIDE\n"
            "5. CRIMSON DREAD\n"
            "6. BLOODCRYPT\n\n"
            "Theme menu prototype",
            "OK"
        )->show();
    }
};
