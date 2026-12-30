
#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <algorithm>
#include <string>
#include <cmath>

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
    "LOW", "NORMAL", "HIGH"
};

static const cocos2d::ccColor3B BODY[] = {
    {12, 22, 48},
    {25, 12, 55},
    {65, 75, 115},
    {20, 55, 85},
    {35, 8, 15},
    {25, 8, 18}
};

static const cocos2d::ccColor3B PRIMARY[] = {
    {30, 235, 255},
    {150, 80, 255},
    {255, 240, 190},
    {100, 220, 255},
    {255, 40, 55},
    {190, 15, 35}
};

static const cocos2d::ccColor3B SECONDARY[] = {
    {255, 45, 190},
    {70, 160, 255},
    {255, 190, 110},
    {210, 245, 255},
    {120, 5, 20},
    {255, 65, 35}
};

class DecoratorPopup : public geode::Popup {
protected:
    EditorUI* m_editor = nullptr;
    CCLabelBMFont* m_status = nullptr;
    int m_added = 0;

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
            "BUILD ARCHITECTURE!", "bigFont.fnt"
        );
        decorateLabel->setScale(0.58f);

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
        g_theme = std::max(
            0, std::min(5, sender->getTag())
        );
        updateStatus();
    }

    void onAmount(CCObject* sender) {
        g_amount = std::max(
            0, std::min(2, sender->getTag())
        );
        updateStatus();
    }

    void updateStatus() {
        if (!m_status) return;

        std::string s =
            std::string(THEMES[g_theme]) +
            " / " + AMOUNTS[g_amount];

        m_status->setString(s.c_str());
    }

    // Basic non-colliding decoration.
    bool block(
        float x, float y,
        cocos2d::ccColor3B color,
        float scale = 1.f,
        float rotation = 0.f,
        unsigned char opacity = 255
    ) {
        if (!m_editor) return false;

        auto obj = m_editor->createObject(1, {x, y});
        if (!obj) return false;

        obj->m_isNoTouch = true;
        obj->setColor(color);
        obj->setOpacity(opacity);
        obj->setScale(scale);
        obj->setRotation(rotation);

        m_added++;
        return true;
    }

    // Native Geometry Dash decoration object.
    bool part(
        int id,
        float x, float y,
        cocos2d::ccColor3B color,
        float scale = 1.f,
        float rotation = 0.f,
        unsigned char opacity = 255
    ) {
        if (!m_editor) return false;

        auto obj = m_editor->createObject(id, {x, y});
        if (!obj) return false;

        // Prevent generated decorations from blocking gameplay.
        obj->m_isNoTouch = true;

        obj->setColor(color);
        obj->setOpacity(opacity);
        obj->setScale(scale);
        obj->setRotation(rotation);

        m_added++;
        return true;
    }

    void row(
        int id, float x, float y, int count,
        float spacing, cocos2d::ccColor3B color,
        float scale = 1.f
    ) {
        for (int i = 0; i < count; i++) {
            part(
                id,
                x + i * spacing,
                y,
                color,
                scale
            );
        }
    }

    void column(
        int id, float x, float y, int count,
        float spacing, cocos2d::ccColor3B color,
        float scale = 1.f
    ) {
        for (int i = 0; i < count; i++) {
            part(
                id,
                x,
                y + i * spacing,
                color,
                scale
            );
        }
    }

    // -------------------------------------------------
    // NEON CIRCUIT: futuristic city
    // -------------------------------------------------

    void buildNeon(float x) {
        int floors = g_amount == 0 ? 3 :
                     g_amount == 1 ? 5 : 7;

        float left = x - 135.f;
        float right = x + 135.f;

        row(114, left, 120, 7, 45.f, BODY[0], 0.9f);

        column(121, left, 165, floors, 45.f, PRIMARY[0]);
        column(122, right, 165, floors, 45.f, PRIMARY[0]);

        row(117, left, 165 + floors * 45.f,
            7, 45.f, SECONDARY[0]);

        for (int i = 0; i < floors; i++) {
            float y = 180.f + i * 45.f;

            part(233, x - 90.f, y, SECONDARY[0], 0.8f);
            part(233, x, y, PRIMARY[0], 0.8f);
            part(233, x + 90.f, y, SECONDARY[0], 0.8f);
        }

        part(225, left - 30.f, 230.f, PRIMARY[0], 1.1f);
        part(225, right + 30.f, 230.f, SECONDARY[0], 1.1f);

        part(229, x - 90.f, 165.f, PRIMARY[0], 0.8f);
        part(229, x + 90.f, 165.f, SECONDARY[0], 0.8f);

        // Rooftop antenna.
        column(122, x, 165.f + floors * 45.f,
               3, 30.f, PRIMARY[0], 0.65f);

        part(235, x, 350.f + floors * 25.f,
             SECONDARY[0], 1.3f);
    }

    // -------------------------------------------------
    // GALAXY: observatory and floating clouds
    // -------------------------------------------------

    void buildGalaxy(float x) {
        int floors = g_amount == 0 ? 3 :
                     g_amount == 1 ? 5 : 7;

        row(114, x - 120.f, 120.f,
            6, 48.f, BODY[1]);

        column(121, x - 120.f, 165.f,
               floors, 45.f, PRIMARY[1]);

        column(121, x + 120.f, 165.f,
               floors, 45.f, PRIMARY[1]);

        row(117, x - 120.f, 165.f + floors * 45.f,
            6, 48.f, SECONDARY[1]);

        // Observatory dome silhouette.
        part(225, x - 90.f, 330.f, PRIMARY[1], 1.3f);
        part(225, x + 90.f, 330.f, SECONDARY[1], 1.3f);
        part(229, x, 375.f, PRIMARY[1], 1.1f);

        // Floating clouds.
        part(130, x - 220.f, 300.f, SECONDARY[1], 1.0f);
        part(129, x + 220.f, 350.f, PRIMARY[1], 1.1f);
        part(131, x - 170.f, 410.f, PRIMARY[1], 0.9f);
        part(130, x + 175.f, 435.f, SECONDARY[1], 0.8f);

        part(233, x, 210.f, PRIMARY[1], 1.1f);
        part(233, x - 60.f, 210.f, SECONDARY[1], 0.8f);
        part(233, x + 60.f, 210.f, SECONDARY[1], 0.8f);
    }

    // -------------------------------------------------
    // CELESTIAL: grand temple
    // -------------------------------------------------

    void buildCelestial(float x) {
        int height = g_amount == 0 ? 4 :
                     g_amount == 1 ? 6 : 8;

        // Wide temple foundation.
        row(114, x - 180.f, 120.f,
            9, 45.f, BODY[2], 1.1f);

        // Temple columns.
        column(121, x - 150.f, 165.f,
               height, 35.f, PRIMARY[2], 1.1f);

        column(121, x - 50.f, 165.f,
               height, 35.f, SECONDARY[2], 0.9f);

        column(121, x + 50.f, 165.f,
               height, 35.f, SECONDARY[2], 0.9f);

        column(121, x + 150.f, 165.f,
               height, 35.f, PRIMARY[2], 1.1f);

        // Temple roof.
        row(117, x - 180.f, 165.f + height * 35.f,
            9, 45.f, PRIMARY[2]);

        row(114, x - 120.f, 195.f + height * 35.f,
            7, 40.f, SECONDARY[2], 0.8f);

        // Sacred light windows.
        part(233, x - 100.f, 250.f, SECONDARY[2], 1.2f);
        part(233, x, 250.f, PRIMARY[2], 1.5f);
        part(233, x + 100.f, 250.f, SECONDARY[2], 1.2f);

        // Upper temple ornament.
        part(235, x, 260.f + height * 35.f,
             PRIMARY[2], 1.5f);

        part(225, x - 150.f, 310.f, SECONDARY[2], 0.9f);
        part(225, x + 150.f, 310.f, SECONDARY[2], 0.9f);
    }

    // -------------------------------------------------
    // POLAR TIDE: ice castle
    // -------------------------------------------------

    void buildPolar(float x) {
        int height = g_amount == 0 ? 3 :
                     g_amount == 1 ? 5 : 7;

        row(114, x - 150.f, 120.f,
            7, 50.f, BODY[3]);

        column(121, x - 150.f, 165.f,
               height, 40.f, PRIMARY[3]);

        column(121, x + 150.f, 165.f,
               height, 40.f, PRIMARY[3]);

        row(117, x - 150.f, 165.f + height * 40.f,
            7, 50.f, SECONDARY[3]);

        // Ice towers.
        part(177, x - 150.f, 350.f, PRIMARY[3], 1.1f);
        part(178, x, 350.f, SECONDARY[3], 1.4f);
        part(179, x + 150.f, 350.f, PRIMARY[3], 1.1f);

        // Crystal-like side decorations.
        part(177, x - 210.f, 200.f, SECONDARY[3], 0.8f);
        part(179, x + 210.f, 200.f, SECONDARY[3], 0.8f);

        part(130, x - 220.f, 400.f, SECONDARY[3], 0.8f);
        part(131, x + 220.f, 420.f, PRIMARY[3], 0.9f);

        row(234, x - 100.f, 205.f,
            5, 50.f, PRIMARY[3], 0.8f);
    }

    // -------------------------------------------------
    // CRIMSON DREAD: dark fortress
    // -------------------------------------------------

    void buildCrimson(float x) {
        int height = g_amount == 0 ? 4 :
                     g_amount == 1 ? 6 : 8;

        row(114, x - 150.f, 120.f,
            7, 50.f, BODY[4]);

        column(121, x - 150.f, 165.f,
               height, 40.f, PRIMARY[4]);

        column(122, x + 150.f, 165.f,
               height, 40.f, PRIMARY[4]);

        row(117, x - 150.f, 165.f + height * 40.f,
            7, 50.f, BODY[4]);

        // Fortress towers and thorns.
        part(123, x - 150.f, 350.f, SECONDARY[4], 1.0f);
        part(128, x + 150.f, 350.f, PRIMARY[4], 1.1f);
        part(124, x, 380.f, PRIMARY[4], 1.0f);

        part(125, x - 90.f, 250.f, SECONDARY[4]);
        part(126, x + 90.f, 250.f, SECONDARY[4]);

        // Dark brick decoration.
        row(245, x - 100.f, 180.f,
            5, 50.f, BODY[4], 0.9f);

        part(246, x - 150.f, 215.f, PRIMARY[4]);
        part(246, x + 150.f, 215.f, PRIMARY[4]);
    }

    // -------------------------------------------------
    // BLOODCRYPT: underground crypt temple
    // -------------------------------------------------

    void buildBloodcrypt(float x) {
        int width = g_amount == 0 ? 5 :
                    g_amount == 1 ? 7 : 9;

        row(113, x - width * 25.f, 120.f,
            width * 2 + 1, 50.f, BODY[5], 0.9f);

        // Heavy crypt walls.
        column(122, x - 150.f, 165.f,
               6, 40.f, PRIMARY[5]);

        column(122, x + 150.f, 165.f,
               6, 40.f, PRIMARY[5]);

        // Brick ceiling.
        row(117, x - 150.f, 405.f,
            7, 50.f, SECONDARY[5]);

        row(245, x - 100.f, 165.f,
            5, 50.f, BODY[5], 0.9f);

        // Crypt pillars.
        column(121, x - 75.f, 165.f,
               5, 45.f, SECONDARY[5], 0.8f);

        column(121, x + 75.f, 165.f,
               5, 45.f, SECONDARY[5], 0.8f);

        // Entrance decoration.
        part(123, x - 75.f, 390.f, PRIMARY[5]);
        part(128, x + 75.f, 390.f, PRIMARY[5]);

        part(225, x - 75.f, 440.f, SECONDARY[5], 0.8f);
        part(225, x + 75.f, 440.f, SECONDARY[5], 0.8f);

        part(246, x, 220.f, PRIMARY[5], 1.3f);
    }

    // Theme-specific building dispatcher.
    void buildArchitecture(float x) {
        switch (g_theme) {
            case 0: buildNeon(x); break;
            case 1: buildGalaxy(x); break;
            case 2: buildCelestial(x); break;
            case 3: buildPolar(x); break;
            case 4: buildCrimson(x); break;
            case 5: buildBloodcrypt(x); break;
            default: buildNeon(x); break;
        }
    }

    // Additional environment decoration.
    void ambientAt(float x, int variant) {
        auto mainColor = PRIMARY[g_theme];
        auto subColor = SECONDARY[g_theme];

        float side = variant % 2 == 0 ? 1.f : -1.f;
        float y = 145.f + (variant % 3) * 30.f;

        for (int i = 0; i < 4; i++) {
            block(
                x + side * (200.f + i * 25.f),
                y + i * 30.f,
                i % 2 == 0 ? mainColor : subColor,
                0.6f,
                i * 12.f,
                210
            );
        }

        part(
            233,
            x + side * 250.f,
            y + 110.f,
            mainColor,
            0.7f,
            0.f,
            180
        );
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

        float minX = 999999.f;
        float maxX = -999999.f;

        for (unsigned int i = 0; i < objects->count(); i++) {
            auto obj = static_cast<GameObject*>(
                objects->objectAtIndex(i)
            );

            if (!obj) continue;

            minX = std::min(minX, obj->getPositionX());
            maxX = std::max(maxX, obj->getPositionX());
        }

        if (minX > maxX) {
            m_status->setString("LEVEL RANGE ERROR");
            return;
        }

        m_added = 0;

        float spacing =
            g_amount == 0 ? 1600.f :
            g_amount == 1 ? 1250.f :
                            950.f;

        float start = minX + 300.f;
        float end = maxX - 300.f;

        if (end < start) {
            start = (minX + maxX) * 0.5f;
            end = start;
        }

        int safety = 0;
        int variant = 0;

        for (float x = start;
             x <= end && safety < 100;
             x += spacing) {

            buildArchitecture(x);
            ambientAt(x, variant);

            if (g_amount == 2) {
                buildArchitecture(x + 500.f);
                ambientAt(x + 500.f, variant + 1);
            }

            variant++;
            safety++;
        }

        if (safety == 0) {
            float center = (minX + maxX) * 0.5f;
            buildArchitecture(center);
            ambientAt(center, 0);
        }

        std::string result =
            "BUILD COMPLETE: " + std::to_string(m_added);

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
