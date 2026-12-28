#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/utils/web.hpp>
#include <Geode/loader/Event.hpp>
#include <vector>
#include <string>

using namespace geode::prelude;

// ============================================================================
// Data Structures
// ============================================================================

struct GBModEntry {
    std::string id;
    std::string name;
    std::string version;
    std::string downloadUrl;
};

struct DecoStyle {
    int id;
    std::string name;
    std::string category;
    int baseObjectId;
    int accentObjectId;
    float scale;
    float offsetX;
    float offsetY;
    float rotation;
    ccColor3B color;
    GLubyte opacity;
};

namespace {
    int g_selectedStyleIndex = 0;

    std::vector<GBModEntry> getGBInstallerList() {
        return {
            { "gb.auto_glow", "GB Auto Glow", "1.0.0", "https://example.com/gb-mods/auto-glow.geode" },
            { "gb.block_bevel", "GB Block Bevel", "1.1.0", "https://example.com/gb-mods/block-bevel.geode" },
            { "gb.pulse_pack", "GB Pulse Presets", "0.9.0", "https://example.com/gb-mods/pulse-pack.geode" },
            { "gb.neon_grid", "GB Neon Grid", "1.0.2", "https://example.com/gb-mods/neon-grid.geode" },
            { "gb.core_helper", "GB Core Helper", "1.2.0", "https://example.com/gb-mods/core-helper.geode" }
        };
    }

    const std::vector<DecoStyle>& getDecoStyles() {
        static const std::vector<DecoStyle> styles = {
            // Glow & Neon (1-10)
            { 1,  "Soft Neon Glow",       "Glow", 1865, 1866, 1.15f,  0.f,  0.f,   0.f, {   0, 240, 255 }, 180 },
            { 2,  "Cyber Magenta",        "Glow", 1865, 1866, 1.25f,  0.f,  2.f,   0.f, { 255,  40, 200 }, 200 },
            { 3,  "Acid Lime Outline",    "Glow", 1865, 1866, 1.10f,  0.f,  0.f,   0.f, { 140, 255,  50 }, 190 },
            { 4,  "Solar Amber Halo",     "Glow", 1865, 1866, 1.35f,  0.f,  4.f,   0.f, { 255, 180,  30 }, 170 },
            { 5,  "Electric Violet",      "Glow", 1865, 1866, 1.20f,  0.f,  0.f,   0.f, { 160,  60, 255 }, 200 },
            { 6,  "Bloodbath Crimson",    "Glow", 1865, 1866, 1.30f,  0.f,  0.f,   0.f, { 255,  30,  30 }, 210 },
            { 7,  "Ice Blue Aura",        "Glow", 1865, 1866, 1.25f,  0.f,  3.f,   0.f, { 120, 210, 255 }, 160 },
            { 8,  "Sunset Coral",         "Glow", 1865, 1866, 1.15f,  0.f,  2.f,   0.f, { 255, 110,  85 }, 185 },
            { 9,  "Emerald Pulse",        "Glow", 1865, 1866, 1.20f,  0.f,  0.f,   0.f, {  20, 220, 130 }, 195 },
            { 10, "Ghost White Bloom",    "Glow", 1865, 1866, 1.40f,  0.f,  0.f,   0.f, { 255, 255, 255 }, 140 },

            // Modern & Clean (11-20)
            { 11, "Flat Minimal Edge",    "Modern", 1865, 1865, 0.90f,  0.f,  0.f,   0.f, { 240, 240, 245 }, 255 },
            { 12, "Pastel Mint Trim",     "Modern", 1865, 1865, 0.95f,  0.f,  2.f,   0.f, { 170, 255, 215 }, 230 },
            { 13, "Pastel Peach Block",   "Modern", 1865, 1865, 0.95f,  0.f,  0.f,   0.f, { 255, 200, 170 }, 230 },
            { 14, "Monochrome Slate",     "Modern", 1865, 1865, 1.00f,  0.f, -2.f,   0.f, { 110, 120, 135 }, 240 },
            { 15, "Clean Drop Shadow",    "Modern", 1865, 1865, 1.05f,  4.f, -4.f,   0.f, {  15,  15,  20 }, 150 },
            { 16, "Material Teal",        "Modern", 1865, 1865, 1.00f,  0.f,  0.f,   0.f, {   0, 185, 175 }, 240 },
            { 17, "Bauhaus Gold",         "Modern", 1865, 1865, 0.95f,  2.f,  2.f,   0.f, { 245, 200,  45 }, 250 },
            { 18, "Soft Lavender Matte",  "Modern", 1865, 1865, 1.00f,  0.f,  0.f,   0.f, { 200, 175, 255 }, 220 },
            { 19, "Paper Cutout",         "Modern", 1865, 1865, 1.02f,  3.f, -3.f,   0.f, { 250, 245, 235 }, 245 },
            { 20, "Swiss Grid Red",       "Modern", 1865, 1865, 0.92f,  0.f,  0.f,   0.f, { 230,  50,  50 }, 255 },

            // Tech & Core (21-30)
            { 21, "Circuit Cyan",         "Tech", 1865, 1866, 0.85f,  0.f,  0.f,   0.f, {   0, 220, 220 }, 240 },
            { 22, "Matrix Code Green",    "Tech", 1865, 1866, 0.80f,  0.f,  0.f,   0.f, {  30, 255,  70 }, 230 },
            { 23, "Brushed Steel",        "Tech", 1865, 1866, 1.00f,  0.f,  0.f,   0.f, { 150, 160, 170 }, 255 },
            { 24, "Copper Core",          "Tech", 1865, 1866, 0.95f,  0.f,  0.f,   0.f, { 210, 125,  60 }, 245 },
            { 25, "Hazard Yellow",        "Tech", 1865, 1866, 1.00f,  0.f,  0.f,  45.f, { 255, 220,   0 }, 255 },
            { 26, "Hologram Blue",        "Tech", 1865, 1866, 1.15f,  0.f,  3.f,   0.f, {  80, 180, 255 }, 145 },
            { 27, "Laser Wireframe",      "Tech", 1865, 1866, 0.90f,  0.f,  0.f,   0.f, { 255,  50, 100 }, 215 },
            { 28, "Dark Carbon",          "Tech", 1865, 1866, 1.00f,  0.f,  0.f,   0.f, {  35,  38,  45 }, 255 },
            { 29, "Titanium Edge",        "Tech", 1865, 1866, 0.98f,  1.f,  1.f,   0.f, { 195, 205, 215 }, 240 },
            { 30, "Plasma Reactor",       "Tech", 1865, 1866, 1.25f,  0.f,  0.f,   0.f, { 255,  80, 220 }, 205 },

            // Hell & Dark (31-40)
            { 31, "Obsidian Hell",        "Hell", 1865, 1866, 1.15f,  0.f,  0.f,   0.f, { 180,  15,  15 }, 240 },
            { 32, "Magma Vein",           "Hell", 1865, 1866, 1.10f,  0.f, -2.f,   0.f, { 255,  90,  10 }, 230 },
            { 33, "Void Abyss",           "Hell", 1865, 1866, 1.30f,  0.f,  0.f,   0.f, {  60,  10,  90 }, 220 },
            { 34, "Ash & Ember",          "Hell", 1865, 1866, 1.05f,  0.f,  4.f,   0.f, { 220,  95,  45 }, 185 },
            { 35, "Crimson Spike Glow",   "Hell", 1865, 1866, 1.20f,  0.f,  0.f,  45.f, { 255,  20,  40 }, 200 },
            { 36, "Shadow Eclipse",       "Hell", 1865, 1866, 1.35f,  0.f,  0.f,   0.f, {  10,  10,  15 }, 210 },
            { 37, "Brimstone Rust",       "Hell", 1865, 1866, 1.00f,  0.f,  0.f,   0.f, { 165,  55,  25 }, 245 },
            { 38, "Cursed Emerald",       "Hell", 1865, 1866, 1.18f,  0.f,  0.f,   0.f, {  15, 175,  70 }, 195 },
            { 39, "Phantom Grey",         "Hell", 1865, 1866, 1.22f,  0.f,  2.f,   0.f, { 100, 100, 110 }, 165 },
            { 40, "Grief Maroon",         "Hell", 1865, 1866, 1.25f,  0.f,  0.f,   0.f, { 130,   5,  25 }, 235 },

            // Art, Retro & FX (41-50)
            { 41, "Synthwave Horizon",    "Art", 1865, 1866, 1.20f,  0.f,  2.f,   0.f, { 255,  85, 180 }, 210 },
            { 42, "Vaporwave Mint",       "Art", 1865, 1866, 1.15f, -2.f,  2.f,   0.f, { 100, 255, 220 }, 190 },
            { 43, "8-Bit Arcade Gold",    "Art", 1865, 1866, 0.90f,  0.f,  0.f,   0.f, { 255, 210,  40 }, 255 },
            { 44, "Sakura Blossom",       "Art", 1865, 1866, 1.10f,  0.f,  3.f,  15.f, { 255, 175, 205 }, 185 },
            { 45, "Oceanic Depth",        "Art", 1865, 1866, 1.25f,  0.f, -2.f,   0.f, {  15, 110, 185 }, 205 },
            { 46, "Golden Temple",        "Art", 1865, 1866, 1.12f,  0.f,  0.f,   0.f, { 235, 185,  70 }, 235 },
            { 47, "Cosmic Nebula",        "Art", 1865, 1866, 1.35f,  0.f,  2.f,  30.f, { 120,  65, 235 }, 170 },
            { 48, "Autumn Maple",         "Art", 1865, 1866, 1.05f,  0.f,  0.f,   0.f, { 225, 105,  35 }, 225 },
            { 49, "Aurora Borealis",      "Art", 1865, 1866, 1.30f,  0.f,  4.f,   0.f, {  60, 240, 185 }, 175 },
            { 50, "Rainbow Overdrive",    "Art", 1865, 1866, 1.25f,  0.f,  0.f,  90.f, { 255, 120, 255 }, 200 }
        };
        return styles;
    }
}

// ============================================================================
// GB Installers Popup (FB Installer style mod list)
// ============================================================================

class GBInstallersPopup : public FLAlertLayer {
protected:
    bool init() {
        if (!FLAlertLayer::init(nullptr, "GB Installers", "", "Close", nullptr, 400.f, false, 290.f, 1.f)) {
            return false;
        }

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        auto list = getGBInstallerList();
        auto menu = CCMenu::create();
        menu->setPosition({0.f, 0.f});

        float startY = winSize.height / 2.f + 55.f;
        for (size_t i = 0; i < list.size(); ++i) {
            const auto& entry = list[i];
            auto label = CCLabelBMFont::create(
                fmt::format("{} ({}) - Install", entry.name, entry.version).c_str(),
                "bigFont.fnt"
            );
            label->setScale(0.42f);

            auto btn = CCMenuItemSpriteExtra::create(
                label,
                this,
                menu_selector(GBInstallersPopup::onInstallMod)
            );
            btn->setTag(static_cast<int>(i));
            btn->setPosition({winSize.width / 2.f, startY - i * 28.f});
            menu->addChild(btn);
        }

        m_mainLayer->addChild(menu);
        return true;
    }

    void onInstallMod(CCObject* sender) {
        auto tag = static_cast<size_t>(sender->getTag());
        auto list = getGBInstallerList();
        if (tag >= list.size()) return;

        const auto& mod = list[tag];
        auto targetPath = Mod::get()->getSaveDir() / (mod.id + ".geode");

        web::AsyncWebRequest()
            .fetch(mod.downloadUrl)
            .intoFile(targetPath)
            .listen([mod, targetPath](web::WebResponse* res) {
                if (!res || !res->ok()) {
                    FLAlertLayer::create("GB Installers", "Download failed.", "OK")->show();
                    return;
                }
                FLAlertLayer::create(
                    "GB Installers",
                    fmt::format("Saved {} to:\n{}", mod.name, targetPath.string()).c_str(),
                    "OK"
                )->show();
            });
    }

public:
    static GBInstallersPopup* create() {
        auto ret = new GBInstallersPopup();
        if (ret && ret->init()) {
            ret->autorelease();
            return ret;
        }
        CC_SAFE_DELETE(ret);
        return nullptr;
    }
};

// ============================================================================
// Main Menu Hook
// ============================================================================

class $modify(GBMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        auto spr = CCSprite::createWithSpriteFrameName("GJ_downloadsIcon_001.png");
        if (!spr) spr = CCSprite::create();

        auto btn = CCMenuItemSpriteExtra::create(
            spr, this, menu_selector(GBMenuLayer::onOpenGBInstallers)
        );

        if (auto menu = getChildByID("bottom-menu")) {
            menu->addChild(btn);
            menu->updateLayout();
        }
        return true;
    }

    void onOpenGBInstallers(CCObject*) {
        if (auto popup = GBInstallersPopup::create()) {
            popup->show();
        }
    }
};

// ============================================================================
// Editor Hook: 50-Style Auto-Decorator
// ============================================================================

class $modify(GBEditorUI, EditorUI) {
    void onCycleStyle(CCObject*) {
        const auto& styles = getDecoStyles();
        g_selectedStyleIndex = (g_selectedStyleIndex + 1) % static_cast<int>(styles.size());
        const auto& st = styles[g_selectedStyleIndex];

        FLAlertLayer::create(
            "GB Auto-Decorate Style",
            fmt::format("[{}/50] {} ({})", st.id, st.name, st.category).c_str(),
            "OK"
        )->show();
    }

    void onAutoDecorate(CCObject*) {
        auto selected = this->getSelectedObjects();
        if (!selected || selected->count() == 0) {
            FLAlertLayer::create("GB Auto-Decorate", "Select blocks first.", "OK")->show();
            return;
        }

        const auto& styles = getDecoStyles();
        const auto& st = styles[g_selectedStyleIndex];

        int added = 0;
        CCObject* obj;
        CCARRAY_FOREACH(selected, obj) {
            auto gameObj = static_cast<GameObject*>(obj);
            if (!gameObj) continue;

            auto basePos = gameObj->getPosition();
            CCPoint targetPos = { basePos.x + st.offsetX, basePos.y + st.offsetY };

            if (auto deco = m_editorLayer->createObject(st.baseObjectId, targetPos, false)) {
                deco->setPosition(targetPos);
                deco->setScale(st.scale);
                deco->setRotation(st.rotation);
                deco->setOpacity(st.opacity);
                ++added;
            }
        }

        this->updateButtons();
        FLAlertLayer::create(
            "GB Auto-Decorate",
            fmt::format("Applied style [{}/50] {}\nPlaced {} objects.", st.id, st.name, added).c_str(),
            "OK"
        )->show();
    }
};
