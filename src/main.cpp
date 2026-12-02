#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <cmath>
#include <string>

using namespace geode::prelude;

static std::string qualityName(float scale) {
    if (scale >= 3.5f) return "High (UHD)";
    if (scale >= 1.5f) return "Medium (HD)";
    return "Low (SD)";
}

static std::string whole(double v) {
    return std::to_string(static_cast<int>(std::lround(v)));
}

class $modify(GfxMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        auto spr = CircleButtonSprite::createWithSpriteFrameName(
            "GJ_infoIcon_001.png", 1.f, CircleBaseColor::Green, CircleBaseSize::Medium
        );
        auto btn = CCMenuItemSpriteExtra::create(
            spr, this, menu_selector(GfxMenuLayer::onGraphicsInfo)
        );
        btn->setID("graphics-info-button"_spr);

        if (auto menu = this->getChildByID("bottom-menu")) {
            menu->addChild(btn);
            menu->updateLayout();
        }
        return true;
    }

    void onGraphicsInfo(CCObject*) {
        auto director = CCDirector::get();
        auto win = director->getWinSize();
        auto frame = director->getOpenGLView()->getFrameSize();
        float scale = director->getContentScaleFactor();
        double interval = director->getAnimationInterval();
        int fps = interval > 0 ? static_cast<int>(std::lround(1.0 / interval)) : 0;

        std::string text =
            "<cy>Screen size:</c> " + whole(frame.width) + " x " + whole(frame.height) + " px\n" +
            "<cy>Game view:</c> " + whole(win.width) + " x " + whole(win.height) + "\n" +
            "<cy>Texture quality:</c> " + qualityName(scale) + " (x" + whole(scale) + ")\n" +
            "<cy>FPS cap:</c> " + std::to_string(fps);

        FLAlertLayer::create("Graphics Info", text.c_str(), "OK")->show();
    }
};
