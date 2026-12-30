
#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

static int g_selectedTheme = 0;

static const char* THEME_NAMES[6] = {
    "NEON CIRCUIT",
    "GALAXY",
    "CELESTIAL",
    "POLAR TIDE",
    "CRIMSON DREAD",
    "BLOODCRYPT"
};

// テーマごとの装飾オブジェクトID
static const int THEME_OBJECTS[6][6] = {
    {503, 1887, 503, 1887, 503, 1887},
    {3804, 236, 3804, 236, 3804, 236},
    {503, 236, 503, 236, 503, 236},
    {3814, 3804, 3814, 3804, 3814, 3804},
    {3834, 1887, 3834, 1887, 3834, 1887},
    {3834, 236, 3834, 236, 3834, 236}
};

class DecoratorPopup : public geode::Popup {
protected:
    EditorUI* m_editor = nullptr;
    CCMenu* m_themeMenu = nullptr;
    CCLabelBMFont* m_statusLabel = nullptr;

    bool init(EditorUI* editor) {
        if (!Popup::init(360.f, 260.f)) {
            return false;
        }

        m_editor = editor;

        this->setTitle("GD AUTO DECORATOR");

        auto subtitle = CCLabelBMFont::create(
            "SELECT YOUR DECORATION STYLE",
            "goldFont.fnt"
        );

        subtitle->setScale(0.42f);
        subtitle->setPosition({180.f, 205.f});
        m_mainLayer->addChild(subtitle);

        m_themeMenu = CCMenu::create();
        m_themeMenu->setPosition({180.f, 105.f});
        m_mainLayer->addChild(m_themeMenu);

        refreshThemes();

        auto decorateLabel = CCLabelBMFont::create(
            "DECORATE!",
            "bigFont.fnt"
        );

        decorateLabel->setScale(0.65f);

        auto decorateButton = CCMenuItemLabel::create(
            decorateLabel,
            this,
            menu_selector(DecoratorPopup::onDecorate)
        );

        decorateButton->setPosition({180.f, 48.f});
        m_mainLayer->addChild(decorateButton);

        m_statusLabel = CCLabelBMFont::create(
            "",
            "bigFont.fnt"
        );

        m_statusLabel->setScale(0.38f);
        m_statusLabel->setPosition({180.f, 20.f});
        m_mainLayer->addChild(m_statusLabel);

        updateStatus();

        return true;
    }

    void refreshThemes() {
        m_themeMenu->removeAllChildren();

        for (int i = 0; i < 6; i++) {
            std::string text =
                (i == g_selectedTheme ? "[SELECTED] " : "") +
                std::string(THEME_NAMES[i]);

            auto label = CCLabelBMFont::create(
                text.c_str(),
                "bigFont.fnt"
            );

            label->setScale(0.43f);

            auto button = CCMenuItemLabel::create(
                label,
                this,
                menu_selector(DecoratorPopup::onSelectTheme)
            );

            button->setTag(i);

            float x = (i % 2 == 0) ? -85.f : 85.f;
            float y = 65.f - (i / 2) * 55.f;

            button->setPosition({x, y});
            m_themeMenu->addChild(button);
        }
    }

    void updateStatus() {
        std::string text =
            "CURRENT STYLE: " +
            std::string(THEME_NAMES[g_selectedTheme]);

        m_statusLabel->setString(text.c_str());
    }

    void onSelectTheme(CCObject* sender) {
        g_selectedTheme = sender->getTag();

        refreshThemes();
        updateStatus();
    }

    void onDecorate(CCObject*) {
        if (!m_editor) {
            return;
        }

        // クリック位置を基準に装飾を追加
        CCPoint basePosition = {0.f, 0.f};
        bool gotBasePosition = false;

        const float offsets[6][2] = {
            {-90.f, 45.f},
            {-45.f, 90.f},
            {0.f, 45.f},
            {45.f, 90.f},
            {90.f, 45.f},
            {0.f, 120.f}
        };

        int created = 0;

        for (int i = 0; i < 6; i++) {
            int objectID = THEME_OBJECTS[g_selectedTheme][i];

            // エディター標準のオブジェクト生成処理を利用
            auto object = m_editor->onCreateObject(objectID);

            if (!object) {
                continue;
            }

            if (!gotBasePosition) {
                basePosition = object->getPosition();
                gotBasePosition = true;
            }

            object->setPosition({
                basePosition.x + offsets[i][0],
                basePosition.y + offsets[i][1]
            });

            // 接触判定を無効化
            object->m_isNoTouch = true;

            object->setOpacity(180);
            object->setScale(0.65f);

            created++;
        }

        if (m_statusLabel) {
            std::string message =
                "ADDED: " + std::to_string(created);

            m_statusLabel->setString(message.c_str());
        }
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
    struct Fields {
        bool m_buttonAdded = false;
    };

    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) {
            return false;
        }

        auto menu = CCMenu::create();

        auto label = CCLabelBMFont::create(
            "AUTO DECORATOR",
            "bigFont.fnt"
        );

        label->setScale(0.45f);

        auto button = CCMenuItemLabel::create(
            label,
            this,
            menu_selector(AutoDecoratorEditorUI::onOpenDecorator)
        );

        menu->addChild(button);

        auto size = CCDirector::sharedDirector()->getWinSize();

        menu->setPosition({
            100.f,
            size.height - 45.f
        });

        this->addChild(menu, 1000);

        return true;
    }

    void onOpenDecorator(CCObject*) {
        auto popup = DecoratorPopup::create(this);

        if (popup) {
            popup->show();
        }
    }
};
