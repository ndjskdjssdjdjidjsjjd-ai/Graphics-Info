#include <Geode/Geode.hpp>
#include <Geode/modify/OptionsLayer.hpp>
#include <Geode/ui/GeodeUI.hpp>

using namespace geode::prelude;

// 0 = Low, 1 = Medium, 2 = High
static int indexFromName(std::string const& q) {
    if (q == "Low") return 0;
    if (q == "High") return 2;
    return 1;
}

static std::string nameFromIndex(int i) {
    if (i <= 0) return "Low";
    if (i >= 2) return "High";
    return "Medium";
}

// The game's current quality, worked out from its content scale (1 / 2 / 4)
static int currentIndex() {
    float s = CCDirector::get()->getContentScaleFactor();
    if (s >= 3.5f) return 2;
    if (s >= 1.5f) return 1;
    return 0;
}

$execute {
    listenForSettingChanges<std::string>("texture-quality", [](std::string q) {
        auto gm = GameManager::get();
        // Works out how the game numbers its qualities, so it stays correct
        int offset = gm->m_texQuality - currentIndex();
        int wanted = offset + indexFromName(q);
        if (gm->m_texQuality == wanted) return;

        gm->m_texQuality = wanted;
        gm->doQuickSave();
        FLAlertLayer::create(
            "Graphics",
            "Texture quality saved. Restart the game to apply it.",
            "OK"
        )->show();
    });
}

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
        // Show the game's current quality in the dropdown before opening it
        Mod::get()->setSettingValue<std::string>(
            "texture-quality", nameFromIndex(currentIndex())
        );
        openSettingsPopup(Mod::get());
    }
};
