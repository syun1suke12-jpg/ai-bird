
#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <algorithm>
#include <string>
#include <cmath>

using namespace geode::prelude;

static int g_theme = 0;
static int g_amount = 1;

static const char* THEMES[] = {
    "NEON CIRCUIT", "GALAXY", "CELESTIAL",
    "POLAR TIDE", "CRIMSON DREAD", "BLOODCRYPT"
};

static const char* AMOUNTS[] = {
    "LOW", "NORMAL", "HIGH"
};

static const cocos2d::ccColor3B BODY[] = {
    {12, 22, 48}, {25, 12, 55}, {65, 75, 115},
    {20, 55, 85}, {35, 8, 15}, {25, 8, 18}
};

static const cocos2d::ccColor3B PRIMARY[] = {
    {30, 235, 255}, {150, 80, 255}, {255, 240, 190},
    {100, 220, 255}, {255, 40, 55}, {190, 15, 35}
};

static const cocos2d::ccColor3B SECONDARY[] = {
    {255, 45, 190}, {70, 160, 255}, {255, 190, 110},
    {210, 245, 255}, {120, 5, 20}, {255, 65, 35}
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
            item->setPosition({(i - 1) * 95.f, 0.f});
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
        g_theme = std::max(0, std::min(5, sender->getTag()));
        updateStatus();
    }

    void onAmount(CCObject* sender) {
        g_amount = std::max(0, std::min(2, sender->getTag()));
        updateStatus();
    }

    void updateStatus() {
        if (!m_status) return;

        std::string s =
            std::string(THEMES[g_theme]) + " / " + AMOUNTS[g_amount];

        m_status->setString(s.c_str());
    }

    // Add a non-colliding decoration block.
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

    void line(
        float x, float y, int count,
        float dx, float dy,
        cocos2d::ccColor3B color,
        float scale = 1.f
    ) {
        for (int i = 0; i < count; i++) {
            block(
                x + dx * i,
                y + dy * i,
                color,
                scale
            );
        }
    }

    void diamond(
        float x, float y,
        cocos2d::ccColor3B color,
        float size = 1.f
    ) {
        block(x, y, color, size, 45.f);
        block(x - 18.f * size, y, color, size * 0.65f, 45.f);
        block(x + 18.f * size, y, color, size * 0.65f, 45.f);
        block(x, y + 18.f * size, color, size * 0.65f, 45.f);
        block(x, y - 18.f * size, color, size * 0.65f, 45.f);
    }

    // NEON CIRCUIT
    void neon(float x) {
        int h = g_amount == 0 ? 4 :
                (g_amount == 1 ? 6 : 8);
        int w = g_amount == 0 ? 5 :
                (g_amount == 1 ? 7 : 9);

        float left = x - (w - 1) * 15.f;

        for (int r = 0; r < h; r++) {
            for (int c = 0; c < w; c++) {
                bool edge = r == 0 || r == h - 1 ||
                            c == 0 || c == w - 1;
                bool window = !edge && (r + c) % 2 == 0;

                auto color = edge ? PRIMARY[0] :
                    (window ? SECONDARY[0] : BODY[0]);

                block(
                    left + c * 30.f,
                    130.f + r * 30.f,
                    color, 0.9f, 0.f,
                    edge ? 255 : 210
                );
            }
        }

        line(left, 130.f + h * 30.f, w,
             30.f, 0.f, SECONDARY[0]);

        line(x, 130.f + h * 30.f + 30.f,
             3, 0.f, 30.f, PRIMARY[0]);

        for (int side = -1; side <= 1; side += 2) {
            float sx = x + side * (w * 15.f + 30.f);

            line(sx, 160.f, h, 0.f, 45.f,
                 PRIMARY[0], 0.8f);

            block(
                sx, 160.f + h * 45.f,
                SECONDARY[0], 1.3f
            );
        }

        line(x - 150.f, 150.f, 4,
             30.f, 0.f, SECONDARY[0], 0.45f);

        line(x + 90.f, 210.f, 4,
             30.f, 0.f, PRIMARY[0], 0.45f);
    }

    // GALAXY
    void galaxy(float x) {
        float cy = 250.f;

        float radius = g_amount == 0 ? 65.f :
                       (g_amount == 1 ? 90.f : 115.f);

        for (int r = -2; r <= 2; r++) {
            for (int c = -2; c <= 2; c++) {
                if (c * c + r * r <= 5) {
                    block(
                        x + c * 25.f,
                        cy + r * 25.f,
                        BODY[1], 1.15f
                    );
                }
            }
        }

        for (int i = 0; i < 16; i++) {
            float a = i * 6.2831853f / 16.f;

            block(
                x + std::cos(a) * radius,
                cy + std::sin(a) * radius * 0.42f,
                i % 2 ? PRIMARY[1] : SECONDARY[1],
                0.85f, 0.f, 230
            );
        }

        diamond(x - 145.f, cy + 75.f, PRIMARY[1], 0.8f);
        diamond(x + 150.f, cy - 55.f, SECONDARY[1], 0.7f);
        diamond(x + 5.f, cy + 145.f, PRIMARY[1], 0.65f);

        block(x - 155.f, cy + 10.f, SECONDARY[1], 1.8f);
        block(x + 155.f, cy + 110.f, PRIMARY[1], 1.4f);

        for (int i = 0; i < 7; i++) {
            block(
                x - 180.f + i * 55.f,
                155.f + (i % 3) * 23.f,
                BODY[1], 0.65f, i * 13.f, 170
            );
        }
    }

    // CELESTIAL
    void celestial(float x) {
        int width = g_amount == 0 ? 5 :
                    (g_amount == 1 ? 7 : 9);

        line(x - width * 15.f, 135.f, width,
             30.f, 0.f, SECONDARY[2], 1.1f);

        for (int side = -1; side <= 1; side += 2) {
            float sx = x + side * width * 15.f;

            line(sx, 165.f, 5, 0.f, 30.f,
                 PRIMARY[2], 1.1f);

            block(sx, 315.f, SECONDARY[2], 1.4f);
            block(sx, 330.f, PRIMARY[2], 0.8f);
        }

        line(x - width * 15.f, 330.f, width,
             30.f, 0.f, PRIMARY[2], 1.1f);

        for (int i = 0; i < 4; i++) {
            line(
                x - 75.f + i * 15.f,
                345.f + i * 15.f,
                11 - i * 2,
                15.f, 0.f,
                SECONDARY[2], 0.85f
            );
        }

        line(x, 375.f, 4, 0.f, 25.f,
             PRIMARY[2], 0.75f);

        diamond(x, 425.f, SECONDARY[2], 1.1f);

        line(x - 180.f, 115.f, 5,
             30.f, 0.f, PRIMARY[2], 0.55f);

        line(x + 60.f, 100.f, 5,
             30.f, 0.f, SECONDARY[2], 0.55f);
    }

    // POLAR TIDE
    void polar(float x) {
        int h = g_amount == 0 ? 4 :
                (g_amount == 1 ? 6 : 8);

        for (int r = 0; r < h; r++) {
            int width = h - r;

            for (int c = -width; c <= width; c++) {
                block(
                    x + c * 18.f,
                    140.f + r * 27.f,
                    (r + c) % 2 == 0 ? PRIMARY[3] : BODY[3],
                    0.9f, 0.f, 230
                );
            }
        }

        for (int side = -1; side <= 1; side += 2) {
            float sx = x + side * 145.f;

            for (int i = 0; i < 5; i++) {
                block(
                    sx + side * i * 12.f,
                    145.f + i * 34.f,
                    i % 2 ? SECONDARY[3] : PRIMARY[3],
                    1.0f + i * 0.08f,
                    side * -12.f
                );
            }
        }

        diamond(x - 180.f, 250.f, SECONDARY[3], 0.9f);
        diamond(x + 185.f, 300.f, PRIMARY[3], 1.1f);

        line(x - 150.f, 125.f, 11, 30.f,
             0.f, SECONDARY[3], 0.55f);
    }

    // CRIMSON DREAD
    void crimson(float x) {
        int h = g_amount == 0 ? 4 :
                (g_amount == 1 ? 6 : 8);

        for (int r = 0; r < h; r++) {
            for (int c = -3; c <= 3; c++) {
                bool edge = c == -3 || c == 3 ||
                            r == 0 || r == h - 1;

                block(
                    x + c * 25.f,
                    140.f + r * 30.f,
                    edge ? PRIMARY[4] : BODY[4],
                    1.f, 0.f, 245
                );

                if (!edge && c == 0 && r % 2 == 0) {
                    block(
                        x, 140.f + r * 30.f,
                        SECONDARY[4], 0.65f
                    );
                }
            }
        }

        for (int side = -1; side <= 1; side += 2) {
            float sx = x + side * 110.f;

            line(sx, 170.f, 5, 0.f, 30.f, BODY[4]);

            for (int i = 0; i < 4; i++) {
                block(
                    sx + (i - 2) * 12.f,
                    320.f + i * 15.f,
                    PRIMARY[4], 0.9f
                );
            }

            block(sx, 390.f, SECONDARY[4], 1.2f);
        }

        line(x - 75.f, 350.f, 7,
             25.f, 0.f, PRIMARY[4]);

        for (int i = 0; i < 4; i++) {
            block(
                x, 365.f + i * 25.f,
                SECONDARY[4], 0.9f
            );
        }

        for (int side = -1; side <= 1; side += 2) {
            for (int r = 0; r < 3; r++) {
                block(
                    x + side * 50.f,
                    190.f + r * 45.f,
                    SECONDARY[4], 0.65f
                );
            }
        }
    }

    // BLOODCRYPT
    void bloodcrypt(float x) {
        int count = g_amount == 0 ? 3 :
                    (g_amount == 1 ? 5 : 7);

        for (int r = 0; r < 3; r++) {
            line(
                x - 75.f + r * 15.f,
                155.f + r * 30.f,
                11 - r * 2,
                30.f, 0.f,
                BODY[5], 1.1f
            );
        }

        diamond(x, 285.f, PRIMARY[5], 1.2f);
        block(x, 330.f, SECONDARY[5], 1.3f);

        for (int i = 0; i < count; i++) {
            float tx = x - (count - 1) * 45.f + i * 90.f;

            line(tx, 130.f, 3, 0.f, 25.f,
                 BODY[5], 1.0f);

            block(tx, 205.f, SECONDARY[5], 0.9f);
            block(tx - 15.f, 190.f, PRIMARY[5], 0.65f);
            block(tx + 15.f, 190.f, PRIMARY[5], 0.65f);
        }

        for (int i = 0; i < 3; i++) {
            float bx = x - 90.f + i * 90.f;

            block(bx, 115.f, SECONDARY[5], 0.8f, 45.f);
            block(bx, 115.f, SECONDARY[5], 0.8f, -45.f);
            block(bx - 25.f, 90.f, PRIMARY[5], 0.5f);
            block(bx + 25.f, 90.f, PRIMARY[5], 0.5f);
        }

        line(x - 180.f, 145.f, 5, 0.f, 35.f,
             BODY[5], 1.2f);

        line(x + 180.f, 145.f, 5, 0.f, 35.f,
             BODY[5], 1.2f);
    }

    // Additional environment details
    void ambientAt(float x, int variant) {
        int t = g_theme;

        auto mainColor = PRIMARY[t];
        auto subColor = SECONDARY[t];
        auto darkColor = BODY[t];

        float side = (variant % 2 == 0) ? 1.f : -1.f;
        float y = 145.f + (variant % 3) * 24.f;

        switch (variant % 4) {
            case 0: {
                line(
                    x + side * 190.f, y,
                    4, 0.f, 28.f, mainColor, 0.55f
                );

                diamond(
                    x + side * 190.f,
                    y + 125.f, subColor, 0.65f
                );

                block(
                    x + side * 190.f,
                    y - 25.f, darkColor, 1.2f
                );
                break;
            }

            case 1: {
                for (int i = 0; i < 5; i++) {
                    float px = x + side * (170.f + i * 25.f);
                    float py = y + (i % 2) * 38.f;

                    block(
                        px, py,
                        i % 2 ? mainColor : subColor,
                        0.55f + (i % 3) * 0.12f,
                        side * (i * 12.f), 220
                    );
                }
                break;
            }

            case 2: {
                line(
                    x - 210.f, y + 35.f,
                    4, 25.f, 0.f, darkColor, 0.7f
                );

                line(
                    x + 120.f, y + 70.f,
                    4, 25.f, 0.f, mainColor, 0.55f
                );

                block(
                    x + side * 210.f,
                    y + 115.f, subColor, 0.9f
                );
                break;
            }

            case 3: {
                for (int i = 0; i < 4; i++) {
                    float px = x + side * (170.f + i * 30.f);

                    line(
                        px, y, 2 + i,
                        0.f, 22.f,
                        i % 2 ? subColor : mainColor,
                        0.65f
                    );
                }

                diamond(
                    x + side * 270.f,
                    y + 100.f, mainColor, 0.55f
                );
                break;
            }
        }
    }

    void generateAt(float x) {
        switch (g_theme) {
            case 0: neon(x); break;
            case 1: galaxy(x); break;
            case 2: celestial(x); break;
            case 3: polar(x); break;
            case 4: crimson(x); break;
            case 5: bloodcrypt(x); break;
            default: neon(x); break;
        }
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

        float spacing = g_amount == 0 ? 1250.f :
                        (g_amount == 1 ? 850.f : 600.f);

        float start = minX + 220.f;
        float end = maxX - 220.f;

        if (end < start) {
            start = (minX + maxX) * 0.5f;
            end = start;
        }

        int safety = 0;
        int variant = 0;

        for (float x = start;
             x <= end && safety < 120;
             x += spacing) {

            generateAt(x);
            ambientAt(x, variant);

            if (g_amount == 2) {
                ambientAt(x + 260.f, variant + 1);
            }

            variant++;
            safety++;
        }

        if (safety == 0) {
            float center = (minX + maxX) * 0.5f;

            generateAt(center);
            ambientAt(center, 0);
        }

        std::string result =
            "ADDED: " + std::to_string(m_added);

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
            menu_selector(AutoDecoratorEditorUI::onOpenDecorator)
        );

        menu->addChild(button);

        auto size = CCDirector::sharedDirector()->getWinSize();
        menu->setPosition({100.f, size.height - 45.f});

        this->addChild(menu, 1000);
        return true;
    }

    void onOpenDecorator(CCObject*) {
        auto popup = DecoratorPopup::create(this);
        if (popup) popup->show();
    }
};
