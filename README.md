![WifeRadiant](.github/splash.png)

The open-source, cross-platform level editor for idTech, Source Engine, and GoldSrc based games.

Nightly, weekly, and monthly builds can be found [on my Patreon](https://www.patreon.com/c/erysdren).

# NO AI CODE OR CODE CONTRIBUTIONS WILL BE USED, ACCEPTED OR CONSIDERED FOR THIS PROJECT.

## THIS PROJECT IS STILL IN AN EARLY ALPHA STATE!<br/>DO NOT OVERWRITE HAMMER-MADE VMFS WITH THIS!<br/>MAKE BACKUPS!

| ![d1_trainstation_02.vmf](.github/d1_trainstation_02.png) | ![q3dm1sample.map](.github/q3dm1sample.png) |
|---|---|
| ![demo_mars_city1.map](.github/demo_mars_city1.png) | ![testchmb_a_00.vmf](.github/testchmb_a_00.png) |

## FAQ

- Q: How do I load an FGD in the editor?
	- A: FGDs must be placed inside the WifeRadiant gamepack directory, like so: `WifeRadiant/gamepacks/hl2.game/hl2/halflife2.fgd`
- Q: How do I load WADs for GoldSrc/Quake games?
	- A: Unfortunately there is currently no way to manage WADs, WifeRadiant will automatically load any WADs it finds in the game directory, i.e. `Half-Life/valve/halflife.wad`
- Q: How do I make WifeRadiant a "local" installation?
	- A: Create an empty folder called "settings" in the WifeRadiant directory and the editor will save settings into there instead.

## Compiling

On Linux, building requires the `libxml2-devel`, `qt6-qtbase-devel` and `qt6-svg-dev` packages
(note that package names vary by distro). The following steps also work for Windows
when using [MSYS2](https://www.msys2.org/) and GCC. Visual Studio/MSVC builds
have linker issues that have not yet been resolved. Your mileage may vary.

```bash
cmake -Bbuild -S.
cmake --build build
```

A fully prepared copy of the editor will be placed under the `install`
directory.

## Credits

- [sourcepp](https://github.com/craftablescience/sourcepp)
- [NetRadiant](https://netradiant.gitlab.io/)
- [NetRadiant-custom](https://github.com/Garux/netradiant-custom)
- [MRVN-Radiant](https://github.com/MRVN-Radiant/MRVN-Radiant)
- [GtkRadiant](https://icculus.org/gtkradiant/)
- [FTEQW](https://github.com/fte-team/fteqw)
- [Sean Barrett](https://github.com/nothings/stb)
- [Hammer-Hotspots](https://github.com/koerismo/Hammer-Hotspots)
- [vmap](https://code.idtech.space/vera/vmap)
- [midna w.](https://superhell.org)
- [pandoc-ext/include-files](https://github.com/pandoc-ext/include-files)
- [Paril](https://github.com/Paril/)

## Supported games

| Game | Overall Support | Notes |
|---|---|---|
| Quake | Good | WAD support needs work. |
| Quake II | Great | |
| Quake III Arena | Excellent | |
| DOOM 3 | Good | Occasional crashes when using patch meshes. |
| Half-Life | Good | WAD and MDL support both need work. |
| Half-Life 2 | Okay | No displacements, visgroups, and many other limitations. See below. |
| Vampire: The Masquerade - Bloodlines | Bad | No MDL support. |
| Portal 2 | Bad | No instances. |

## Features

### Can Do

- Load VMF maps
	- FIXME: Discards Displacements.
	- ~~FIXME: Discards Visgroups.~~
	- FIXME: Discards some metadata, like `viewsettings` and `mapversion`.
	- FIXME: Discards Cordons.
	- FIXME: Discards Cameras.
	- FIXME: Discards VMF object IDs
- Save VMF maps
	- ~~FIXME: Sometimes solids are saved incorrectly and then the map won't compile.~~
- Load VMT materials
	- ~~FIXME: Doesn't prioritize loading the `%tooltexture` VTF before `$basetexture`.~~
- Load VTF textures
	- ~~FIXME: something's wrong with the code somewhere and it can't load **loose** VTFs. need to fix.~~
- Load files from VPKs, GMAs and GCFs
	- FIXME: Doesn't support "old style" VPK layouts, like from Source SDK 2006.
	- ~~TODO: Support VTMB VPKs. They can already be loaded by sourcepp, but my code assumes that the filenames end with `_dir.vpk`, which the VTMB ones don't.~~
	- ~~TODO: Support Garry's Mod GMAs. They can already be loaded by sourcepp, but my code needs some adjustments for it to work right.~~
- Load MDL models
	- ~~FIXME: Only loads the first MDL surface, so some models are missing chunks.~~
- Compile Maps
- Load FGDs
	- FIXME: Only loads them from gamepacks directory.
	- ~~FIXME: Doesn't load choice/list keyvalues.~~
	- ~~FIXME: Doesn't write default keyvalues to the saved map, like Hammer does.~~
	- ~~FIXME: Discards Source Entity I/O keys.~~
	- FIXME: Duplicates keys and choices in some cases.
- Hotspot Texturing (like Hammer++ and Source 2 Hammer)
- Optionally parse Source Engine format `gameinfo.txt`
	- Any gamepack type can use it for mounting directories into the editor, not just Source
	- Supports `custom/*` recursive directory mounting, like Source does

### Can't Do (yet):

- Displacements
	- Might be a tough challenge to modify Patch support into Displacement support. I was told that [FTEQW](https://github.com/fte-team/fteqw) has code for converting Displacements into Q3-style bezier curves.
- Source Entity I/O
	- Mostly a UI issue. In the short term it will be better to just document the plaintext format of I/O strings, and make sure they don't get merged in the saved VMF.
	- **NOTE**: All Source Entity I/O strings have the following format: `target,inputName,dataString,delayinSeconds,numUses`, so you could enter them manually as entity keys.
- Decals
	- Probably should look at [TrenchBroom](https://github.com/TrenchBroom/TrenchBroom/)'s implementation for reference.
- Instances
	- Could be done similarly to TrenchBroom's linked groups, but allowing them to be loaded from external files.
	- For non-Source gamepacks, will require a "map export" feature to merge all the groups/instances.

### To Do:

- Improve WAD handling for GoldSrc gamepacks
	- Allow you to choose which WADs get mounted instead of mounting all the ones it can find
	- Write `wad` keyvalue in the `worldspawn` entity so GoldSrc compile tools can work properly
- Allow you to pick which texture directories to load (like TrenchBroom)
- Add read/write support of [J.A.C.K.](https://store.steampowered.com/app/496450/JACK/) map files for better GoldSrc developer interop
- Add read-only support of Worldcraft map files for loading legacy GoldSrc maps
- Simple prefab system
	- Support Worldcraft `.ol` prefab libraries
	- Support general prefabs loaded from a folder
- Parse TrenchBroom-specific map keys
	- Convert TrenchBroom map layers into Radiant map layers
- ~~Replace the external PNG and JPG loaders with `stb_image` for less dependencies~~
- Replace `libxml2` with [`pugixml`](https://pugixml.org/)
- See if a web-based version (with Emscripten and WASM) is possible
- Use Qt resource system to pack essential files into the executable so they arent sitting around loose
- Add system-wide search paths for additional gamepacks on all platforms
- Remove the version checking stuff with the `RADIANT_MAJOR`/ `RADIANT_MINOR` files
- Move asset loading to a thread so it doesn't lock up the whole program when loading a big map
- Project manager window
- Gamepack editor window
- Embed Surface Dialog window in Textures group panel
- Quake 4 support / improved idTech 4 support
	- ~~Fix entity definitions not loading~~
	- ~~Add realtime lighting preview~~
	- Fix crash when entering vertex editing mode on patches in idTech4 maps
- Nuclide support
	- Support patchDef2WS and patchDef3/patchDef3WS in q3map2
- ~~Support Ghoul 2 models (GLA/GLM)~~
- Add physics sim bakes with [Box3D](https://github.com/erincatto/box3d)
- ~~Add `func_breakable_surf` hack (also, investigate other entity-specific Hammer hacks)~~
- Add filter/search to model browser
- Show model skins
- Import tb2pov.py tool I made and add a POV-Ray gamepack (why not?)
- Investigate inverted angles for stuff like `light_spot` and `light_environment`
- Investigate inverted angles for certain types of Source MDLs (sourcepp issue?)
- Support `pitch` keyvalue seperate from `angle` and `angles`
- Support rendering images and `.spr` files as sprites in-editor
- ~~Add shader directory exclusion stuff to hide `models` directory~~
	- ~~Respect `@MaterialExclusion` in FGDs~~
- ~~Hotspot texturing~~
	- ~~[https://developer.valvesoftware.com/wiki/Hotspot_texturing](https://developer.valvesoftware.com/wiki/Hotspot_texturing)~~
	- ~~[https://github.com/koerismo/Hammer-Hotspots](https://github.com/koerismo/Hammer-Hotspots)~~
	- ~~[https://wiki.stratasource.org/modding/formats/vtf-hotspot-resource](https://wiki.stratasource.org/modding/formats/vtf-hotspot-resource)~~
	- ~~[https://wiki.stratasource.org/modding/formats/vtf-hotspot-text-format](https://wiki.stratasource.org/modding/formats/vtf-hotspot-text-format)~~
	- ~~sourcepp supports `.hot` files and VTF hotspot resources~~
- ~~Optionally parse Source Engine `gameinfo.txt`~~
- make `q3map2`/`wrmap` a library with a thin CLI wrapper for easier embedding into other applications
- Drop `assimp` dependency (it uses AI code)

### Random feature highlights

(Note that this feature list is copied entirely from [NetRadiant-custom](https://github.com/Garux/netradiant-custom))

* WASD camera binds
* Fully supported editing in 3D view (brush and entity creation, all manipulating tools)
* Uniform merge algorithm, merging selected brushes, components and clipper points
* Free and robust vertex editing, also providing abilities to remove and insert vertices
* UV Tool (edits texture alignment of selected face or patch)
* Autocaulk
* Model browser
* Brush faces extrusion
* Left mouse button click tunnel selector, paint selector
* Numerous mouse shortcuts (see help->General->Mouse Shortcuts)
* Focus camera on selected (Tab)
* Snapped modes of manipulators
* Draggable renderable transform origin for manipulators
* Quick vertices drag / brush faces shear shortcut
* Simple shader editor
* Texture painting by drag
* Seamless brush face<->face, patch<->face texture paste
* Customizable keyboard shortcuts
* Customizable GUI themes, fonts
* MeshTex plugin
* Patch thicken
* All patch prefabs are created aligned to active projection
* Filters toolbar with extra functions on right mouse button click
* Viewports zoom in to mouse pointer
* \'all Supported formats\' default option in open dialogs
* Opening *.map, sent via cmd line (can assign *.map files in OS to be opened with radiant)
* Texture browser: show alpha transparency option
* Texture browser: search in directories and tags trees
* Texture browser: search in currently shown textures
* CSG Tool (aka shell modifier)
* Working region compilations (build a map with region enabled = compile regioned part only)
* QE tool in a component mode: perform drag w/o hitting any handle too
* Map info dialog: + Total patches, Ingame entities, Group entities, Ingame group entities counts
* Connected entities selector/walker
* Build->customize: list available build variables
* 50x faster light radius rendering
* Light power is adjustable by mouse drag
* Anisotropic textures filtering
* Optional MSAA in viewports
* New very fast entity names rendering system
* Support \'stupid quake bug\'
* Arbitrary texture projections for brushes and curves
* Fully working texture lock, supporting any affine transformation
* Texture locking during vertex and edge manipulations
* Brush resize (QE tool): reduce selected faces amount to most wanted ones
* Support brush formats, as toggleable preference: Axial projection, Brush primitives, Valve 220
* Autodetect brush type on map opening
* Automatic AP, BP and Valve220 brush types conversion on map Import and Paste
* New bbox styled manipulator, allowing any affine transform (move, rotate, scale, skew)
* rendering of Q3 shader based skyboxes
* Incredible number of fixes and options
