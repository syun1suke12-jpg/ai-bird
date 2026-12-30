
#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

static int g_selectedTheme = 0;
static int g_decorationAmount = 1;

static const char* THEME_NAMES[] = {
    "NEON CIRCUIT",
    "GALAXY",
    "CELESTIAL",
    "POLAR TIDE",
    "CRIMSON DREAD",
    "BLOODCRYPT"
};

static const char* AMOUNT_NAMES[] = {
    "LOW",
    "NORMAL",
    "HIGH"
};

class DecoratorPopup : public geode::Popup {
protected:
    CCMenu* m_themeMenu = nullptr;
    CCLabelBMFont* m_status = nullptr;

    bool init() {
        if (!Popup::init(360.f, 300.f))
            return false;

        setTitle("GD AUTO DECORATOR");

        auto subtitle = CCLabelBMFont::create(
            "CHOOSE YOUR STYLE",
            "goldFont.fnt"
        );
        subtitle->setScale(0.5f);
        subtitle->setPosition({180, 245});
        m_mainLayer->addChild(subtitle);

        m_themeMenu = CCMenu::create();
        m_themeMenu->setPosition({180, 165});
        m_mainLayer->addChild(m_themeMenu);

        refreshThemes();

        auto amountTitle = CCLabelBMFont::create(
            "DECORATION AMOUNT",
            "goldFont.fnt"
        );
        amountTitle->setScale(0.45f);
        amountTitle->setPosition({180, 92});
        m_mainLayer->addChild(amountTitle);

        auto amountMenu = CCMenu::create();
        amountMenu->setPosition({180, 60});
        m_mainLayer->addChild(amountMenu);

        for (int i = 0; i < 3; i++) {
            auto label = CCLabelBMFont::create(
                AMOUNT_NAMES[i],
                "bigFont.fnt"
            );
            label->setScale(0.45f);

            auto item = CCMenuItemLabel::create(
                label,
                this,
                menu_selector(DecoratorPopup::onSelectAmount)
            );
            item->setTag(i);
            item->setPosition({
                (i - 1) * 95.f, 0.f
            });
            amountMenu->addChild(item);
        }

        m_status = CCLabelBMFont::create(
            "READY",
            "bigFont.fnt"
        );
        m_status->setScale(0.4f);
        m_status->setPosition({180, 25});
        m_mainLayer->addChild(m_status);

        return true;
    }

    void refreshThemes() {
        m_themeMenu->removeAllChildren();

        for (int i = 0; i < 6; i++) {
            std::string name =
                (i == g_selectedTheme ? "> " : "") +
                std::string(THEME_NAMES[i]);

            auto label = CCLabelBMFont::create(
                name.c_str(),
                "bigFont.fnt"
            );
            label->setScale(0.42f);

            auto item = CCMenuItemLabel::create(
                label,
                this,
                menu_selector(DecoratorPopup::onSelectTheme)
            );

            item->setTag(i);
            item->setPosition({
                (i % 2 == 0) ? -85.f : 85.f,
                35.f - (i / 2) * 35.f
            });

            m_themeMenu->addChild(item);
        }
    }

    void onSelectTheme(CCObject* sender) {
        g_selectedTheme = sender->getTag();
        refreshThemes();
        updateStatus();
    }

    void onSelectAmount(CCObject* sender) {
        g_decorationAmount = sender->getTag();
        updateStatus();
    }

    void updateStatus() {
        std::string message =
            std::string(THEME_NAMES[g_selectedTheme]) +
            " / " + AMOUNT_NAMES[g_decorationAmount];

        m_status->setString(message.c_str());
    }

public:
    static DecoratorPopup* create() {
        auto ret = new DecoratorPopup();

        if (ret->init()) {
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
            "AUTO DECORATOR",
            "bigFont.fnt"
        );
        label->setScale(0.45f);

        auto button = CCMenuItemLabel::create(
            label,
            this,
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

        addChild(menu, 1000);

        return true;
    }

    void onOpenDecorator(CCObject*) {
        auto popup = DecoratorPopup::create();
        if (popup)
            popup->show();
    }
};
