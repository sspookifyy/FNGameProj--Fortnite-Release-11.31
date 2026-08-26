# FNGameProj-12.41
> This is an Unreal Project for modding an old Version(s) of Fortnite (12.41) which has some c++ class recreated

## How To use

#### Installation

All desktop editions of [Visual Studio 2019+]((https://aka.ms/vs/16/release/vs_community.exe)) can build this Project

To install the correct components for this Project , make sure the Game Development with C++ workload is checked. Under the Installation Details section on the right, also choose the following components:
-   **C++ profiling tools**
-   **Windows 10 SDK** (10.0.18362 or newer)
-   **Unreal Engine Installer**
Right click the *FortniteGame.uproject* and Switch Unreal Engine version... to the coressponding unreal version for this Project which can be found here - not yet

Right click the *FortniteGame.uproject* and Generate Visual Studio Project Files then open the *FortniteGame.sln* and build the Project with Visual Studio

Now launch the Project by launching the *FortniteGame.uproject*

---
## Additions

- Added Physics Importer with [JAA](https://github.com/JsonAsAsset/JsonAsAsset) with 4.23 fixes from [DanIIII64](https://github.com/DanIIII64/Fixed-JsonAsAsset)
- Added missing GameplayAbility Montage Info settings
- Added missing AnimNotifies required for reconstructing pickaxe animations
- Added missing AnimSet data asset class as well as the setting for it in FortWeapon bluprint
- Added a few referenced materials such as the hair shader and glass with diffuse
- Added level fixes (credits to tezzy)
- Added Base Head for lazy ppl

#### Notes

Still a lot of classes missing or unfinished but I cba to do or finish all of them, so I just uploaded the ones I needed to fix. Hope this helps other modders modding these versions <3

**If you're using EGL 4.24.3, continue using the [11.31/11.50 UProject](https://github.com/sspookifyy/FNGameProj--Fortnite-Release-11.31) or else you'll have errors. If you're using source code 4.25, this UProject will work.**

---
## Credit

- [Zylox](https://github.com/zyloxmods) - Original UProj
- Sizzy - Original UProj
- [FuckRio](https://github.com/vexxwyd/FNGameProj4.24-FuckRio) - Original UProj
- [Clixxzydev](https://github.com/Clixxzydev/FN-GameProj-11.31) - Additions
- [sspookifyy](https://github.com/sspookifyy) - Code fixes and additions
- [tezzybtw](https://github.com/tezzybtw) - Code fixes and additions
- [deniz](https://github.com/Deniz5020) - PropertyUtilities.cpp fix for 12.41
- [AmbientFN Devs](https://discord.gg/YGEgGPbGNw) - Moral Support :3
