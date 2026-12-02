#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <cmath>

using namespace geode::prelude;

static std::string qualityName(float scale) {
    if (scale >= 3.5f) return "High (UHD)";
    if (scale >= 1.5f) return "Medium (HD)";
    return "Low (SD)";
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
        int fps = interval > 0 ? static_cast<int>(std::round(1.0 / interval)) : 0;

        auto text = fmt::format(
            "<cy>Screen size:</c> {} x {} px\n"
            "<cy>Game view:</c> {:.0f} x {:.0f}\n"
            "<cy>Texture quality:</c> {} (x{:.0f})\n"
            "<cy>FPS cap:</c> {}",
            static_cast<int>(frame.width), static_cast<int>(frame.height),
            win.width, win.height,
            qualityName(scale), scale,
            fps
        );

        FLAlertLayer::create("Graphics Info", text, "OK")->show();
    }
};
