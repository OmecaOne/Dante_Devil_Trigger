# Dante's Devil Trigger (SKSE plugin)

Source of `DanteDevilTrigger.dll`, the SKSE plugin of
[Dante's Devil Trigger](https://www.nexusmods.com/skyrimspecialedition/mods/103644) on Nexus Mods (version 2.1.0).
The plugin implements the mod natively (no Papyrus scripts): Devil Trigger / Sin Devil Trigger transformations,
magicka cost, customizable buffs (SKSEmenu entry added), and the shout and its words on game load. 'The Luce' 
scripts in the original were needed for YRM's Devil Sword Dante moveset and have also been ported.

The DLL alone does nothing: it looks up forms in `OmecaOneDanteSDT.esp`, which ships with the Nexus release
together with the meshes, textures, sounds, Open Animation Replacer sections and `OmecaOneDanteSDT.ini`.

## Runtime requirements
- Skyrim SE 1.5.97 or AE 1.6.640+/1.7.x: one DLL for all of them, addresses and struct layouts are chosen at launch.
  Tested on 1.7.104; other versions are untested. The plugin's log (`DanteDevilTrigger.log`) names the game version it runs on.
- [SKSE64](https://skse.silverlock.org/)
- [Address Library for SKSE Plugins](https://www.nexusmods.com/skyrimspecialedition/mods/32444)
- Optional: [SKSE Menu Framework](https://www.nexusmods.com/skyrimspecialedition/mods/120352) (in-game settings page),
  [True Directional Movement](https://www.nexusmods.com/skyrimspecialedition/mods/51614) (lock-on target for the Luce).

The mod's other requirements (animations, effects, physics) are listed on the Nexus page.

## Building
Requirements:
- MSVC with C++23 support (Visual Studio 2022 17.x or newer), CMake 3.21+, Ninja
- [vcpkg](https://github.com/microsoft/vcpkg) with the environment variable `VCPKG_ROOT` set

```bat
git clone --recurse-submodules <this repository's URL>
cd <repository folder>
cmake --preset relwithdebinfo
cmake --build build/relwithdebinfo
```

Run this in a Visual Studio x64 developer prompt. The DLL and PDB end up in `build\relwithdebinfo\`.
If the environment variable `SKYRIM_MODS_FOLDER` points to a mod manager's `mods` folder, each build is copied into the mod
folder `Dante's Devil Trigger` there (another name: `-DMO2_MOD_NAME="<name>"`, none: `-DDEPLOY_TO_MO2=OFF`).
`-DDANTE_RUNTIME=SE` or `AE` builds for one runtime only (for debugging); the default `ALL` covers both.
`COMMONLIB_SSE_FOLDER` overrides the CommonLibSSE-NG submodule.

## Layout
| File | Contents |
|---|---|
| `src/main.cpp` | SKSE entry point, messaging, per-frame update of transformed actors |
| `src/settings.cpp` | reads/writes `OmecaOneDanteSDT.ini`, applies values to perks, effects and globals |
| `src/menu.cpp` | SKSE Menu Framework settings page |
| `src/transform.cpp` | transformation stages (DT / SDT / off), end conditions, untransform animation, triggers from animation clips, shout setup on game load |
| `src/visual.cpp` | visual-only costume drawn over the worn gear |
| `src/cost.cpp` | magicka drain and activation cost |
| `src/luce.cpp` | the Luce (thrown sword) |
| `src/TrueDirectionalMovementAPI.h` | True Directional Movement API header |
| `include/SKSEMCP/` | SKSE Menu Framework header ([SKSE-MCP](https://github.com/QTR-Modding/SKSE-MCP), MIT) |
| `lib/CommonLibSSE-NG` | [CommonLibSSE-NG](https://github.com/alandtse/CommonLibSSE-NG) (submodule, branch `ng`) |

## License
GPL-3.0 with the modding exceptions in [`EXCEPTIONS`](EXCEPTIONS) (from the libxse plugin template, as in CommonLibSSE-NG).
The third-party headers (`include/SKSEMCP/`, `src/TrueDirectionalMovementAPI.h`) belong to their authors and are under their own terms.
