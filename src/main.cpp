
#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <algorithm>
#include <string>

using namespace geode::prelude;

// ==========================================
// GD AUTO DECORATOR
// ==========================================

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

// テーマ別カラー
static const cocos2d::ccColor3B THEME_BODY[] = {
    {12, 22, 48},
    {25, 12, 55},
    {65, 75, 115},
    {20, 55, 85},
    {35, 8, 15},
    {25, 8, 18}
};

static const cocos2d::ccColor3B THEME_PRIMARY[] = {
    {30, 235, 255},
    {150, 80, 255},
    {255, 240, 190},
    {100, 220, 255},
    {255, 40, 55},
    {190, 15, 35}
};

static const cocos2d::ccColor3B THEME_SECONDARY[] = {
    {255, 45, 190},
    {70, 160, 255},
    {255, 190, 110},
    {210, 245, 255},
    {120, 5, 20},
    {255, 65, 35}
};

// ==========================================
// POPUP
// ==========================================

class DecoratorPopup : public geode::Popup {
protected:

    EditorUI* m_editor = nullptr;
    CCLabelBMFont* m_status = nullptr;

    bool init(EditorUI* editor) {

        if (!Popup::init(360.f, 310.f))
            return false;

        m_editor = editor;

        setTitle("GD AUTO DECORATOR");

        // Theme title
        auto themeTitle = CCLabelBMFont::create(
            "SELECT THEME",
            "goldFont.fnt"
        );

        themeTitle->setScale(0.5f);
        themeTitle->setPosition({180, 250});
        m_mainLayer->addChild(themeTitle);

        // Theme menu
        auto themeMenu = CCMenu::create();
        themeMenu->setPosition({180, 185});
        m_mainLayer->addChild(themeMenu);

        for (int i = 0; i < 6; i++) {

            auto label = CCLabelBMFont::create(
                THEMES[i],
                "bigFont.fnt"
            );

            label->setScale(0.42f);

            auto item = CCMenuItemLabel::create(
                label,
                this,
                menu_selector(DecoratorPopup::onTheme)
            );

            item->setTag(i);

            item->setPosition({
                (i % 2 == 0) ? -85.f : 85.f,
                30.f - (i / 2) * 32.f
            });

            themeMenu->addChild(item);
        }

        // Amount title
        auto amountTitle = CCLabelBMFont::create(
            "DECORATION AMOUNT",
            "goldFont.fnt"
        );

        amountTitle->setScale(0.45f);
        amountTitle->setPosition({180, 105});
        m_mainLayer->addChild(amountTitle);

        // Amount menu
        auto amountMenu = CCMenu::create();
        amountMenu->setPosition({180, 75});
        m_mainLayer->addChild(amountMenu);

        for (int i = 0; i < 3; i++) {

            auto label = CCLabelBMFont::create(
                AMOUNTS[i],
                "bigFont.fnt"
            );

            label->setScale(0.45f);

            auto item = CCMenuItemLabel::create(
                label,
                this,
                menu_selector(DecoratorPopup::onAmount)
            );

            item->setTag(i);

            item->setPosition({
                (i - 1) * 95.f,
                0.f
            });

            amountMenu->addChild(item);
        }

        // Decorate button
        auto decorateLabel = CCLabelBMFont::create(
            "DECORATE!",
            "bigFont.fnt"
        );

        decorateLabel->setScale(0.7f);

        auto decorateButton = CCMenuItemLabel::create(
            decorateLabel,
            this,
            menu_selector(DecoratorPopup::onDecorate)
        );

        decorateButton->setPosition({180, 35});

        auto decorateMenu = CCMenu::create();
        decorateMenu->setPosition({0, 0});
        decorateMenu->addChild(decorateButton);

        m_mainLayer->addChild(decorateMenu, 10);

        // Status
        m_status = CCLabelBMFont::create(
            "READY",
            "bigFont.fnt"
        );

        m_status->setScale(0.38f);
        m_status->setPosition({180, 12});

        m_mainLayer->addChild(m_status);

        return true;
    }

    // ======================================
    // THEME SELECTION
    // ======================================

    void onTheme(CCObject* sender) {

        g_theme = sender->getTag();

        updateStatus();
    }

    // ======================================
    // AMOUNT SELECTION
    // ======================================

    void onAmount(CCObject* sender) {

        g_amount = sender->getTag();

        updateStatus();
    }

    // ======================================
    // STATUS
    // ======================================

    void updateStatus() {

        if (!m_status)
            return;

        std::string s =
            std::string(THEMES[g_theme]) +
            " / " +
            AMOUNTS[g_amount];

        m_status->setString(s.c_str());
    }

    // ======================================
    // CREATE DECORATION BLOCK
    // ======================================

    bool addDecorationBlock(
        float x,
        float y,
        cocos2d::ccColor3B color,
        unsigned char opacity = 255
    ) {

        if (!m_editor)
            return false;

        // Basic block object ID
        auto obj = m_editor->createObject(
            1,
            {x, y}
        );

        if (!obj)
            return false;

        // Never collide with gameplay
        obj->m_isNoTouch = true;

        obj->setColor(color);
        obj->setOpacity(opacity);
        obj->setScale(1.0f);

        return true;
    }

    // ======================================
    // NEON CIRCUIT BUILDING
    // ======================================

    int createNeonBuilding(float centerX) {

        int added = 0;

        int width = 7;
        int height = 7;

        if (g_amount == 0) {
            width = 5;
            height = 6;
        }
        else if (g_amount == 2) {
            width = 9;
            height = 9;
        }

        float startX =
            centerX - ((width - 1) * 30.f / 2.f);

        float startY = 105.f;

        auto body = THEME_BODY[g_theme];
        auto primary = THEME_PRIMARY[g_theme];
        auto secondary = THEME_SECONDARY[g_theme];

        // Building facade
        for (int row = 0; row < height; row++) {

            for (int col = 0; col < width; col++) {

                float x = startX + col * 30.f;
                float y = startY + row * 30.f;

                bool edge =
                    row == 0 ||
                    row == height - 1 ||
                    col == 0 ||
                    col == width - 1;

                bool window =
                    !edge &&
                    (row % 2 == 1) &&
                    (col % 2 == 1);

                cocos2d::ccColor3B color = body;

                if (edge) {

                    color = primary;

                }
                else if (window) {

                    if ((row + col) % 4 == 0)
                        color = secondary;
                    else
                        color = primary;

                }

                if (addDecorationBlock(
                    x,
                    y,
                    color,
                    edge ? 255 : 210
                )) {
                    added++;
                }
            }
        }

        // Roof neon line
        float roofY =
            startY + height * 30.f;

        for (int col = 0; col < width; col++) {

            float x = startX + col * 30.f;

            if (addDecorationBlock(
                x,
                roofY,
                secondary,
                255
            )) {
                added++;
            }
        }

        // Central antenna
        float antennaX = centerX;

        for (int i = 1; i <= 3; i++) {

            if (addDecorationBlock(
                antennaX,
                roofY + i * 30.f,
                primary,
                255
            )) {
                added++;
            }
        }

        // Side neon towers
        for (int side = 0; side < 2; side++) {

            float sideX =
                side == 0
                ? startX - 30.f
                : startX + width * 30.f;

            for (int row = 0; row < height - 1; row += 2) {

                float y = startY + row * 30.f;

                if (addDecorationBlock(
                    sideX,
                    y,
                    side == 0 ? primary : secondary,
                    220
                )) {
                    added++;
                }
            }
        }

        return added;
    }

    // ======================================
    // DECORATE BUTTON
    // ======================================

    void onDecorate(CCObject*) {

        if (!m_editor || !m_editor->m_editorLayer) {

            m_status->setString("EDITOR NOT FOUND");
            return;
        }

        auto objects =
            m_editor->m_editorLayer->m_objects;

        if (!objects || objects->count() == 0) {

            m_status->setString("NO OBJECTS FOUND");
            return;
        }

        float minX = 999999.f;
        float maxX = -999999.f;

        // Find level boundaries
        for (unsigned int i = 0; i < objects->count(); i++) {

            auto obj = static_cast<GameObject*>(
                objects->objectAtIndex(i)
            );

            if (!obj)
                continue;

            float x = obj->getPositionX();

            minX = std::min(minX, x);
            maxX = std::max(maxX, x);
        }

        if (minX > maxX) {

            m_status->setString("LEVEL RANGE ERROR");
            return;
        }

        // Place one building at level center
        float centerX = (minX + maxX) / 2.f;

        int added = 0;

        if (g_theme == 0) {

            // NEON CIRCUIT
            added = createNeonBuilding(centerX);

        }
        else {

            // Other themes currently use their own
            // palette with the same building structure.
            added = createNeonBuilding(centerX);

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

// ==========================================
// EDITOR BUTTON
// ==========================================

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
            100.f,
            size.height - 45.f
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
