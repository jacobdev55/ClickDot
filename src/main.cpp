#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

namespace {
    bool g_isPressed = false;

    ccColor3B getIndicatorColor() {
        auto color = Mod::get()->getSettingValue<std::string>("color");

        if (color == "blue")  return ccc3(55, 145, 255);
        if (color == "red")   return ccc3(255, 75, 75);
        if (color == "white") return ccc3(245, 245, 245);
        return ccc3(255, 220, 45); // yellow default
    }
}

// Observe the same press/release events Geometry Dash receives.
// No game files are edited and no external overlay permission is needed.
class $modify(ClickDotInput, GJBaseGameLayer) {
    void handleButton(bool down, int button, bool player1) {
        if (player1 && button == 1) {
            g_isPressed = down;
        }
        GJBaseGameLayer::handleButton(down, button, player1);
    }
};

class $modify(ClickDotPlayLayer, PlayLayer) {
    struct Fields {
        CCLayerColor* plate = nullptr;
        CCLabelBMFont* label = nullptr;
    };

    bool init(GJGameLevel* level, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects)) return false;

        auto plate = CCLayerColor::create(ccc4(25, 25, 25, 190), 74.f, 34.f);
        if (!plate) return true;

        plate->setAnchorPoint({0.f, 0.f});
        plate->setPosition({18.f, 18.f});
        plate->setZOrder(10000);
        this->addChild(plate);

        auto label = CCLabelBMFont::create("CLICK", "bigFont.fnt");
        if (label) {
            label->setPosition({37.f, 17.f});
            label->setScale(0.34f);
            label->setColor(ccc3(255, 255, 255));
            plate->addChild(label);
        }

        m_fields->plate = plate;
        m_fields->label = label;
        g_isPressed = false;
        return true;
    }

    void update(float dt) {
        PlayLayer::update(dt);

        auto plate = m_fields->plate;
        if (!plate) return;

        bool enabled = Mod::get()->getSettingValue<bool>("enabled");
        plate->setVisible(enabled);

        if (!enabled) return;

        auto color = getIndicatorColor();
        if (g_isPressed) {
            plate->setColor(color);
            plate->setOpacity(255);
            if (m_fields->label) m_fields->label->setString("HOLD");
        } else {
            plate->setColor(ccc3(25, 25, 25));
            plate->setOpacity(190);
            if (m_fields->label) m_fields->label->setString("CLICK");
        }
    }

    void onQuit() {
        g_isPressed = false;
        PlayLayer::onQuit();
    }
};
