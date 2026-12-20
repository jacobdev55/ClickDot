
#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

namespace {
    bool g_p1Pressed = false;
    bool g_p2Pressed = false;

    int g_p1Count = 0;
    int g_p2Count = 0;

    ccColor3B getIndicatorColor() {
        auto color = Mod::get()->getSettingValue<std::string>("color");

        if (color == "blue")  return ccc3(55, 145, 255);
        if (color == "red")   return ccc3(255, 75, 75);
        if (color == "white") return ccc3(245, 245, 245);

        return ccc3(255, 220, 45);
    }
}

// Track P1 and P2 jump inputs independently.
class $modify(ClickDotInput, GJBaseGameLayer) {
    void handleButton(bool down, int button, bool player1) {
        if (button == 1) {
            if (player1) {
                if (down && !g_p1Pressed) {
                    ++g_p1Count;
                }
                g_p1Pressed = down;
            } else {
                if (down && !g_p2Pressed) {
                    ++g_p2Count;
                }
                g_p2Pressed = down;
            }
        }

        GJBaseGameLayer::handleButton(down, button, player1);
    }
};

class $modify(ClickDotPlayLayer, PlayLayer) {
    struct Fields {
        CCNode* viewer = nullptr;

        CCLayerColor* p1Plate = nullptr;
        CCLayerColor* p2Plate = nullptr;

        CCLabelBMFont* p1Label = nullptr;
        CCLabelBMFont* p2Label = nullptr;
    };

    bool init(GJGameLevel* level, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects)) {
            return false;
        }

        g_p1Pressed = false;
        g_p2Pressed = false;
        g_p1Count = 0;
        g_p2Count = 0;

        auto viewer = CCNode::create();
        if (!viewer) return true;

        viewer->setPosition({18.f, 18.f});
        viewer->setZOrder(10000);
        this->addChild(viewer);

        auto p1 = CCLayerColor::create(
            ccc4(25, 25, 25, 220), 90.f, 42.f
        );

        auto p2 = CCLayerColor::create(
            ccc4(25, 25, 25, 220), 90.f, 42.f
        );

        if (!p1 || !p2) return true;

        p1->setPosition({0.f, 48.f});
        p2->setPosition({0.f, 0.f});

        viewer->addChild(p1);
        viewer->addChild(p2);

        auto p1Label = CCLabelBMFont::create(
            "P1: 0", "bigFont.fnt"
        );

        auto p2Label = CCLabelBMFont::create(
            "P2: 0", "bigFont.fnt"
        );

        if (p1Label) {
            p1Label->setPosition({45.f, 21.f});
            p1Label->setScale(0.42f);
            p1->addChild(p1Label);
        }

        if (p2Label) {
            p2Label->setPosition({45.f, 21.f});
            p2Label->setScale(0.42f);
            p2->addChild(p2Label);
        }

        m_fields->viewer = viewer;
        m_fields->p1Plate = p1;
        m_fields->p2Plate = p2;
        m_fields->p1Label = p1Label;
        m_fields->p2Label = p2Label;

        return true;
    }

    void update(float dt) {
        PlayLayer::update(dt);

        auto viewer = m_fields->viewer;
        if (!viewer) return;

        bool enabled =
            Mod::get()->getSettingValue<bool>("enabled");

        auto size =
            Mod::get()->getSettingValue<int64_t>("size");

        viewer->setScale(
            static_cast<float>(size) / 100.f
        );

        viewer->setVisible(enabled);

        if (!enabled) return;

        auto color = getIndicatorColor();
        auto dark = ccc3(25, 25, 25);

        // Invert P1 colors while pressed.
        m_fields->p1Plate->setColor(
            g_p1Pressed ? color : dark
        );

        m_fields->p1Label->setColor(
            g_p1Pressed ? dark : color
        );

        // Invert P2 colors while pressed.
        m_fields->p2Plate->setColor(
            g_p2Pressed ? color : dark
        );

        m_fields->p2Label->setColor(
            g_p2Pressed ? dark : color
        );

        if (m_fields->p1Label) {
            auto text = fmt::format(
                "P1: {}", g_p1Count
            );
            m_fields->p1Label->setString(text.c_str());
        }

        if (m_fields->p2Label) {
            auto text = fmt::format(
                "P2: {}", g_p2Count
            );
            m_fields->p2Label->setString(text.c_str());
        }
    }

    void onQuit() {
        g_p1Pressed = false;
        g_p2Pressed = false;
        g_p1Count = 0;
        g_p2Count = 0;

        PlayLayer::onQuit();
    }
};
