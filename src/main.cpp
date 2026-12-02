#include <Geode/Geode.hpp>
#include <Geode/modify/OptionsLayer.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/ui/GeodeUI.hpp>

using namespace geode::prelude;

static void applyGraphics() {
    auto mod = Mod::get();
    CCDirector::get()->setDisplayStats(mod->getSettingValue<bool>("show-fps"));

    if (mod->getSettingValue<bool>("use-fps-cap")) {
        auto fps = mod->getSettingValue<int64_t>("fps-cap");
        if (fps > 0) {
            CCApplication::sharedApplication()->setAnimationInterval(
                1.0 / static_cast<double>(fps)
            );
        }
    }
}

$execute {
    listenForSettingChanges<bool>("show-fps", [](bool) { applyGraphics(); });
    listenForSettingChanges<bool>("use-fps-cap", [](bool) { applyGraphics(); });
    listenForSettingChanges<int64_t>("fps-cap", [](int64_t) { applyGraphics(); });
}

class $modify(GfxMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;
        applyGraphics();
        return true;
    }
};

class $modify(GfxOptionsLayer, OptionsLayer) {
    void customSetup() {
        OptionsLayer::customSetup();

        auto spr = ButtonSprite::create("Graphics");
        auto btn = CCMenuItemSpriteExtra::create(
            spr, this, menu_selector(GfxOptionsLayer::onGraphics)
        );
        btn->setID("graphics-settings-button"_spr);

        CCNode* menu = m_buttonMenu;
        if (!menu) return;
        menu->addChild(btn);

        auto win = CCDirector::get()->getWinSize();
        btn->setPosition(menu->convertToNodeSpace(
            CCPoint(win.width - 70.f, win.height * 0.3f)
        ));
    }

    void onGraphics(CCObject*) {
        openSettingsPopup(Mod::get());
    }
};
