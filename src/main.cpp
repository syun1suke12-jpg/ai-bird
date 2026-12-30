#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <algorithm>

using namespace geode::prelude;

static int g_theme = 0;
static int g_amount = 1;

static const char* THEMES[] = {
    "NEON CIRCUIT",
    "GALAXY",
    "CELESTIAL",
    "POLAR TIDE",
    "CRIMSON DREAD",
    "BLOODCRYPT"
};

static const char* AMOUNTS[] = {
    "LOW",
    "NORMAL",
    "HIGH"
};

static const ccColor3B COLORS[] = {
    {40, 220, 255},
    {160, 90, 255},
    {255, 235, 170},
    {100, 210, 255},
    {255, 55, 65},
    {170, 20, 35}
};

class DecoratorPopup : public geode::Popup {
protected:
    EditorUI* m_editor = nullptr;
    CCLabelBMFont* m_status = nullptr;

    bool init(EditorUI* editor) {
        if (!Popup::init(360.f, 310.f))
            return false;

        m_editor = editor;
        setTitle("GD AUTO DECORATOR");

        auto themeTitle = CCLabelBMFont::create(
            "SELECT THEME", "goldFont.fnt"
        );
        themeTitle->setScale(0.5f);
        themeTitle->setPosition({180, 250});
        m_mainLayer->addChild(themeTitle);

        auto themeMenu = CCMenu::create();
        themeMenu->setPosition({180, 185});
        m_mainLayer->addChild(themeMenu);

        for (int i = 0; i < 6; i++) {
            auto label = CCLabelBMFont::create(
                THEMES[i], "bigFont.fnt"
            );
            label->setScale(0.42f);

            auto item = CCMenuItemLabel::create(
                label, this,
                menu_selector(DecoratorPopup::onTheme)
            );

            item->setTag(i);
            item->setPosition({
                (i % 2 == 0) ? -85.f : 85.f,
                30.f - (i / 2) * 32.f
            });
            themeMenu->addChild(item);
        }

        auto amountTitle = CCLabelBMFont::create(
            "DECORATION AMOUNT", "goldFont.fnt"
        );
        amountTitle->setScale(0.45f);
        amountTitle->setPosition({180, 105});
        m_mainLayer->addChild(amountTitle);

        auto amountMenu = CCMenu::create();
        amountMenu->setPosition({180, 75});
        m_mainLayer->addChild(amountMenu);

        for (int i = 0; i < 3; i++) {
            auto label = CCLabelBMFont::create(
                AMOUNTS[i], "bigFont.fnt"
            );
            label->setScale(0.45f);

            auto item = CCMenuItemLabel::create(
                label, this,
                menu_selector(DecoratorPopup::onAmount)
            );
            item->setTag(i);
            item->setPosition({
                (i - 1) * 95.f, 0.f
            });
            amountMenu->addChild(item);
        }

        auto decorateLabel = CCLabelBMFont::create(
            "DECORATE!", "bigFont.fnt"
        );
        decorateLabel->setScale(0.7f);

        auto decorateButton = CCMenuItemLabel::create(
            decorateLabel, this,
            menu_selector(DecoratorPopup::onDecorate)
        );
        decorateButton->setPosition({180, 35});

        auto decorateMenu = CCMenu::create();
        decorateMenu->setPosition({0, 0});
        decorateMenu->addChild(decorateButton);
        m_mainLayer->addChild(decorateMenu, 10);

        m_status = CCLabelBMFont::create(
            "READY", "bigFont.fnt"
        );
        m_status->setScale(0.38f);
        m_status->setPosition({180, 12});
        m_mainLayer->addChild(m_status);

        return true;
    }

    void onTheme(CCObject* sender) {
        g_theme = sender->getTag();
        updateStatus();
    }

    void onAmount(CCObject* sender) {
        g_amount = sender->getTag();
        updateStatus();
    }

    void updateStatus() {
        std::string s =
            std::string(THEMES[g_theme]) +
            " / " + AMOUNTS[g_amount];

        m_status->setString(s.c_str());
    }

    void onDecorate(CCObject*) {
        if (!m_editor || !m_editor->m_editorLayer) {
            m_status->setString("EDITOR NOT FOUND");
            return;
        }

        auto objects = m_editor->m_editorLayer->m_objects;

        if (!objects || objects->count() == 0) {
            m_status->setString("NO OBJECTS FOUND");
            return;
        }

        // レベル内の既存オブジェクトから最大X座標を調べる
        float maxX = 0.f;

        for (unsigned int i = 0; i < objects->count(); i++) {
            auto obj = static_cast<GameObject*>(
                objects->objectAtIndex(i)
            );

            if (!obj)
                continue;

            maxX = std::max(maxX, obj->getPositionX());
        }

        // 装飾量に応じて配置間隔を変える
        float spacing = 600.f;

        if (g_amount == 0)
            spacing = 1200.f;
        else if (g_amount == 2)
            spacing = 300.f;

        // 使用する装飾オブジェクトID
        const int decorationIDs[] = {
            503, 1887, 236
        };

        int added = 0;

        for (float x = 300.f; x < maxX; x += spacing) {
            for (int j = 0; j < 3; j++) {
                int objectID = decorationIDs[j];

                float y = 165.f + j * 55.f;

                auto obj = m_editor->createObject(
                    objectID,
                    {x + j * 35.f, y}
                );

                if (!obj)
                    continue;

                // 接触判定なしにする
                obj->m_isNoTouch = true;

                // テーマ色と見た目
                obj->setColor(COLORS[g_theme]);
                obj->setOpacity(180);
                obj->setScale(0.65f);

                added++;
            }
        }

        std::string result =
            "ADDED: " + std::to_string(added);

        m_status->setString(result.c_str());
    }

public:
    static DecoratorPopup* create(EditorUI* editor) {
        auto ret = new DecoratorPopup();

        if (ret->init(editor)) {
            ret->autorelease();
            return ret;
        }

        delete ret;
        return nullptr;
    }
};

class $modify(AutoDecoratorEditorUI, EditorUI) {
    bool init(LevelEditorLayer* layer) {
        if (!EditorUI::init(layer))
            return false;

        auto menu = CCMenu::create();

        auto label = CCLabelBMFont::create(
            "AUTO DECORATOR", "bigFont.fnt"
        );
        label->setScale(0.45f);

        auto button = CCMenuItemLabel::create(
            label, this,
            menu_selector(
                AutoDecoratorEditorUI::onOpenDecorator
            )
        );

        menu->addChild(button);

        auto size =
            CCDirector::sharedDirector()->getWinSize();

        menu->setPosition({
            100.f, size.height - 45.f
        });

        this->addChild(menu, 1000);

        return true;
    }

    void onOpenDecorator(CCObject*) {
        auto popup = DecoratorPopup::create(this);

        if (popup)
            popup->show();
    }
};
