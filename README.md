# GB Installers (Geode 6.10 / GD 2.2091)

Auto-decoration starter mod with **50 styles** and the **GB Installers** in-game mod list popup.

## Style Categories (50 Total)
1. **Glow & Neon (1-10):** Soft Neon Glow, Cyber Magenta, Acid Lime Outline, Solar Amber Halo, Electric Violet, Bloodbath Crimson, Ice Blue Aura, Sunset Coral, Emerald Pulse, Ghost White Bloom.
2. **Modern & Clean (11-20):** Flat Minimal Edge, Pastel Mint Trim, Pastel Peach Block, Monochrome Slate, Clean Drop Shadow, Material Teal, Bauhaus Gold, Soft Lavender Matte, Paper Cutout, Swiss Grid Red.
3. **Tech & Core (21-30):** Circuit Cyan, Matrix Code Green, Brushed Steel, Copper Core, Hazard Yellow, Hologram Blue, Laser Wireframe, Dark Carbon, Titanium Edge, Plasma Reactor.
4. **Hell & Dark (31-40):** Obsidian Hell, Magma Vein, Void Abyss, Ash & Ember, Crimson Spike Glow, Shadow Eclipse, Brimstone Rust, Cursed Emerald, Phantom Grey, Grief Maroon.
5. **Art, Retro & FX (41-50):** Synthwave Horizon, Vaporwave Mint, 8-Bit Arcade Gold, Sakura Blossom, Oceanic Depth, Golden Temple, Cosmic Nebula, Autumn Maple, Aurora Borealis, Rainbow Overdrive.

## Files Included
- `mod.json` - Geode 6.10.0 / GD 2.2091 manifest
- `CMakeLists.txt` - CMake build configuration
- `src/main.cpp` - GB Installers popup + 50-style auto-decorator hooks
- `README.md` - This guide

## Next Steps
- Attach `GBEditorUI::onAutoDecorate` and `GBEditorUI::onCycleStyle` to buttons in your `EditorUI` menu bar.
- Replace placeholder `1865`/`1866` object IDs and download URLs with your preferred IDs and GitHub Releases links.
- Build with `GEODE_SDK` pointing to Geode 6.10.x (or via your GitHub Actions `build.yml` for Android).
