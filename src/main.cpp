
#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <cstdlib>

using namespace geode::prelude;

class $modify(AutoDecoratorEditorUI, EditorUI) {

struct Fields {
    int m_selectedTheme = 0;
    int m_intensity = 2;
};

    const char* m_themeNames[6] = {
        "NEON CIRCUIT",
        "GALAXY",
        "CELESTIAL",
        "POLAR TIDE",
        "CRIMSON DREAD",
        "BLOODCRYPT"
    };

    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) {
            return false;
        }

        auto menu = CCMenu::create();

        const char* labels[8] = {
            "NEON CIRCUIT",
            "GALAXY",
            "CELESTIAL",
            "POLAR TIDE",
            "CRIMSON DREAD",
            "BLOODCRYPT",
            "INTENSITY",
            "DECORATE!"
        };

        for (int i = 0; i < 8; i++) {
            auto label = CCLabelBMFont::create(
                labels[i],
                "bigFont.fnt"
            );

            label->setScale(0.48f);

            auto item = CCMenuItemLabel::create(
                label,
                this,
                menu_selector(
                    AutoDecoratorEditorUI::onMenuButton
                )
            );

            item->setTag(i);
            item->setPosition(
                CCPoint(85, -i * 30)
            );

            menu->addChild(item);
        }

        menu->setPosition(
            CCPoint(0, CCDirector::sharedDirector()
                ->getWinSize().height - 45)
        );

        this->addChild(menu, 1000);

        return true;
    }

    void onMenuButton(CCObject* sender) {
        int tag = sender->getTag();

        if (tag >= 0 && tag < 6) {
            m_selectedTheme = tag;

            FLAlertLayer::create(
                "Theme Selected",
                m_themeNames[tag],
                "OK"
            )->show();

            return;
        }

        if (tag == 6) {
            m_intensity++;

            if (m_intensity > 3) {
                m_intensity = 1;
            }

            FLAlertLayer::create(
                "Decoration Intensity",
                m_intensity == 1 ? "LOW" :
                m_intensity == 2 ? "MEDIUM" : "HIGH",
                "OK"
            )->show();

            return;
        }

        if (tag == 7) {
            decorateLevel();
        }
    }

    void decorateLevel() {
        int count = m_intensity * 8;
        int created = 0;

        for (int i = 0; i < count; i++) {

            float x = 120.0f + i * 100.0f;
            float y = 145.0f + (i % 4) * 45.0f;

            int objectID = 503;

            switch (m_selectedTheme) {

                case 0: // NEON CIRCUIT
                    objectID = (i % 2 == 0) ? 503 : 236;
                    break;

                case 1: // GALAXY
                    objectID = (i % 2 == 0) ? 3804 : 1887;
                    break;

                case 2: // CELESTIAL
                    objectID = (i % 2 == 0) ? 48 : 1887;
                    break;

                case 3: // POLAR TIDE
                    objectID = (i % 2 == 0) ? 3814 : 1887;
                    break;

                case 4: // CRIMSON DREAD
                    objectID = (i % 2 == 0) ? 3834 : 236;
                    break;

                case 5: // BLOODCRYPT
                    objectID = (i % 2 == 0) ? 3834 : 1887;
                    break;
            }

            auto object = this->createObject(
                objectID,
                CCPoint(x, y)
            );

            if (object) {
                cocos2d::ccColor3B color;

                switch (m_selectedTheme) {
                    case 0:
                        color = cocos2d::ccColor3B(0, 229, 255);
                        break;
                    case 1:
                        color = cocos2d::ccColor3B(150, 90, 255);
                        break;
                    case 2:
                        color = cocos2d::ccColor3B(255, 245, 210);
                        break;
                    case 3:
                        color = cocos2d::ccColor3B(100, 220, 255);
                        break;
                    case 4:
                        color = cocos2d::ccColor3B(220, 30, 45);
                        break;
                    default:
                        color = cocos2d::ccColor3B(160, 20, 35);
                        break;
                }

                object->setColor(color);
                object->setOpacity(190);
                object->setScale(0.7f);

                created++;
            }
        }

        FLAlertLayer::create(
            "GD Auto Decorator",
            (
                "Decoration objects created: "
                + std::to_string(created)
            ).c_str(),
            "OK"
        )->show();
    }
};
