# You Are Empty Absolute Edition — Full Reverse-Engineering Reference

Generated 2026-12-24 from a complete Ghidra decompilation of all 7 game binaries
(22,554 functions, ~175 MB pseudocode) plus a full scan of the Lua script tree.

Artifact map:

| Artifact | Location | Content |
|---|---|---|
| Full pseudocode | `decomp\<binary>\functions\0xADDR.c` | every function, per binary |
| Machine index | `decomp\<binary>\decompile-index.json` | address/name/path/hash per function |
| Named-function index | `gameres\scripts\you_are_empty\trainer\INDEX.md` | named symbols per binary |
| Lua inventory | `gameres\scripts\you_are_empty\trainer\LUA.md` | every lua file: classes, functions, properties, globals |
| This document | `...\trainer\REFERENCE.md` | architecture, flows, bridges |

Binaries (game root): `you_are_empty.exe`, `ds2kernel.dll`, `ds2scriptsystem.dll`,
`ds2GameUI_YAE.dll`, `ds2ui.dll`, `ds2render.dll`, `ds2base.dll` (+ avcodec/ffmpeg,
SDL3, OpenGL3, steam_api, FreeImage). 32-bit x86, MSVC 2003-era ABIs (vtable/thiscall,
`ds2_vector`/`ds2_map` containers, Loki typelists).

---

## 1. Module map

| Module | Role | Key classes / exports |
|---|---|---|
| `you_are_empty.exe` | WinMain, SDL3 window, OpenGL context, AV playback, module bootstrap | imports SDL3/OPENGL32/av*; `CDS2Engine` client glue; `NewGame` |
| `ds2kernel.dll` | Engine core: frame loop, server/client, entities, properties, cvars, input, events, console dispatcher | `DS2Kernel_Init/BeginFrame/Shutdown`, `GetDS2Engine`, `GetInterfaceServer`, `IEntityBase{,Client,Server}`, `CServerDS2`, `CEventManager`, `CInputLayout(sManager)`, `CVarManager`, `CInputSystem` |
| `ds2scriptsystem.dll` | LuaPlus VM + raw Lua C API + the `engine` script-API class | `LuaPlus::LuaState::{DoFile,DoString}`, `LuaObject`, `lua_*` C exports, `SH_ScriptsEngineAPI` (get_var/set_var/process_command/…) |
| `ds2ui.dll` | VGUI-style window system: desktop, windows, canvas, fonts, materials, console, profiler | `CWindowVisual > CWindow > {CStaticText, CEditBox, CButton, CCheckBox, CListBox, CEditBox, CDropDownList, CScrollBar, CProgressBar, CValueBar, CPageControl, CDialog}`, `CDesktop`, `CCanvas::{draw_rect,text_out}`, `CMaterial`, `CFont`, `CConsole::process_command`, `lua_machine()` |
| `ds2GameUI_YAE.dll` | Game menus + HUD: main/options/save/load/death menus, video/comics players, HUD manager + HUD elements | `CMainMenu`, `CGameMenu`, `COptionsMenu`, `CLoading`, `CGameWindow`, `CHudManager`, `CHudPageWindow`, `CHudElement`, `CHudGroup`, `CHudImages`, `CHudNumberIndicator`, `CHudText : CEditBox` |
| `ds2render.dll` | 3D renderer over OpenGL: shaders, materials, cameras, sprites | `IRenderDS2`, `CRenderDS2`, `IRenderCamera` |
| `ds2base.dll` | Filesystem + registry + small helpers | `GetFileSystem`, `GetGDFRegistry` |

Script states: **SV** (`sv_game`) and **CL** (`cl_game`) — two separate LuaPlus
`LuaState`s in the same process; plus the UI machine reachable via
`ds2ui.dll :: lua_machine()`. Both game states `include()` the same
`scripts_you_are_empty.lua` tree; each sees only its own API half (see §5).

---

## 2. Boot sequence

1. `exe` WinMain → SDL3 window ("DS2 Engine", borderless fullscreen), OpenGL32 context,
   raw input devices registered (`RegisterRawInputDevices`).
2. Kernel loads: `DS2Kernel_Init` → filesystem/registry (ds2base), input layouts
   (`CInputLayoutsManager`), cvar manager, event manager.
3. Script system creates the **SV** and **CL** Lua states; each runs
   `scripts_you_are_empty.lua` (→ `prototypes_you_are_empty.lua`, spawn props, etc.).
   Natively pre-loaded Lua (preprocessor applies): `hud.lua`, `coroutines.lua`.
4. `startup_autorun.cmd` executes (cvar `set`s + `bind_layout+` binds). The engine
   **rewrites this file on exit** into `%APPDATA%\YaE_Absolute\config_user\` — that
   copy is what actually loads on next boot (two copies exist; patch both).
5. Menu (`CMainMenu` native window) or `-startmap med1` → session host
   (`CServerDS2`) → level load → `--- Game Started ---`.

## 3. Per-frame flow

```
exe frame loop
 ├─ DS2Kernel_BeginFrame()                      [kernel 0x100165f0]
 ├─ CServerDS2::perform_pre_update_step()       [kernel 0x10028a80]  (SV world tick)
 ├─ script SV on_update(dt) for registered actors/entities
 ├─ CEventManager::update()                     [kernel 0x10011220]  (AI/events)
 ├─ client update → script CL on_update(dt)
 ├─ ds2GameUI_YAE: CGameWindow::on_event_update [0x1000f560]
 │    └─ CHudManager::update()                  [0x1000b360]
 │         └─ per-element on_event_draw / set_int / set_text / set_float
 ├─ ds2ui: CDesktop::update()                   [0x100336c0]  (windows, console)
 ├─ ds2render: scene + HUD draw (IRenderDS2)
 └─ SDL/GL swap; window-inactive → game paused (g_app_unactive_game_pause)
```

## 4. Input flow

```
SDL3/Win32 raw input
 └─ CInputSystem::on_keyboard_keydown / on_mouse_keydown   [kernel]
     └─ CInputLayout bind table  (bind_layout+ game <KEY> <command...>)
         └─ command dispatcher:
             * kernel commands: set / toggle / exec / bind / bind_layout /
               unbind / unbindall / varslist / echo …
             * named commands: select <Weapon>, *move_*, look_*, game_pause, …
             * cvar writes: `toggle X` flips an EXISTING cvar only —
               unknown cvar => "variable X not found" (no runtime creation!)
```

Consequences used by the trainer: cvars are the only cross-state bus; key binds
must target existing cvars; `engine.process_command` from Lua takes the WHOLE
string as one command name (single-word commands only, e.g. `varslist`).

## 5. Lua ↔ native bridge

### 5.1 Native → Lua
| Mechanism | Detail |
|---|---|
| Script load | `LuaState::DoFile/DoString` [scriptsystem 0x10014d30/0x10014f00]; `include()` = `engine.load_script` |
| Per-frame hooks | class methods `on_update/on_init/on_damage/...` called by SV/CL entity loops |
| Events | `engine.register_event(name, fmt)` (SV) ↔ `entity:signal(...)`; AI `EVENT_WALK_HERE` style |
| HUD updates | actor `hud_event(element, HUD_EVENT_SET_INT/SET_TEXT/..., value)` → `CHudElement::on_event_set_int/set_text/set_float` [gameui 0x100099f0-0x10009a10]. **HUD elements do NOT re-read the Lua table every frame — they update via these events or via `load_state`.** |
| UI/HUD build | `CHudPageWindow::load_state(name)` / `CHudText::load_state(LuaObject&)` [0x1000c5f0 → `CEditBox::load_state`] build native widgets from the Lua `hud` table **at session start**; nodes appended later are missed until a reload |
| Save/load | `LuaObject::save_state/load_state` per widget + `CVarManager::SaveVars()` → `.ds2gsf` + rewritten `startup_autorun.cmd` |
| UI machine | `ds2ui.dll :: lua_machine()` [0x10003bf0] returns `LuaState@LuaPlus&`; `LuaState::operator()` → raw `lua_State*` (all raw `lua_*` exported by ds2scriptsystem) — the C++ overlay bridge uses these |

### 5.2 Lua → native (`engine` global, per state)
SV (58): add_entity_to_world, bitwise_and/or, broadcast_ai_sound_event,
data_stream_{end_is_empty,end_of_stream,get_float,get_int,get_luaobject,get_matr4,
get_string,get_vec3,load,parse,put_float,put_int,put_luaobject,put_matr4,put_string,
put_vec3}, destroy_entity, error, execute_coroutine, game_start, get_bool,
get_entities_by_classname, get_entities_by_name, get_entity_by_id, get_float,
get_game_time, get_int, get_level_name, get_post_process_id, get_string,
get_system_time, get_var, info_message, load_entity, load_lua_object, load_script,
load_script_from_path, mouse_set_sensetivity_scale, next_level, play_comics,
play_head_sound, play_sound, play_video, process_command, put_bool, put_float,
put_int, put_string, register_event, save_level_start, save_lua_object, set_var,
spawn_entity, warning.

CL (42): bitwise_and/or, create_flare, data_stream_* (16), destroy_flare,
enable_flare, error, get_actor_player, get_bool, get_float, get_game_time,
get_int, get_level_name, get_string, get_var, load_lua_object, load_script,
load_script_from_path, place_flare, process_command, put_bool, put_float,
put_int, put_string, save_lua_object, set_var, warning.

Notes: `get_var` on an unknown cvar opens a modal Warning dialog; `console.print`
truncates ≈200 chars/line; console = `ds2ui::CConsole` window.

## 6. Entity / property / net system (kernel)

- `IEntityBase`: `get_property`, `get_num_properties`; properties are registered per
  class in Lua (`register_properties(prop_registry)`) and read/written by name
  (`get_property_by_name`, `get_property_value`, `set_property_value`,
  `set_property_value_by_name`).
- `IEntityBaseServer` / `IEntityBaseClient`: `update_register/unregister`,
  `instant_properties_synchronize`, `send_net_message`, `get_server_game_api` /
  `get_client_game_api` — the SV/CL property sync channel.
- Lua classes are **flat-merged tables** (`utils.inherit` = recursive copy incl.
  functions) → subclass tables hold copies of base methods at inherit time;
  wrapping a base method later does NOT affect subclasses. Instances copy methods
  from the class table at spawn. (Trainer wraps via `_G` scan for this reason.)
- Entity spawn from Lua: `engine.spawn_entity(name)` + `engine.add_entity_to_world`.

## 7. HUD & menu class tree (native)

```
CWindowVisual (ds2ui)            CRender (ds2ui) : IRender
 └ CWindow (ds2ui)               CCanvas: draw_rect, text_out, get_text_width
    ├ CStaticText                CMaterial / CFont (load_state from Lua)
    │   └ CEditBox               CDesktop (windows root, update, get_active_window)
    │       └ CHudText            CConsole (process_command)
    ├ CListBox / CScrollBar / CCheckBox / CButton / CDropDownList
    ├ CPageControl / CProgressBar / CValueBar / CEditBox / CDialog
    ├ CHudPageWindow : CWindow + IHudPage (get_element, show, is_show)
    └ CGameWindow (IGameWindowHandler + LuaObject state)
CHudElement (events: set_int/set_float/set_text, draw)
 ├ CHudGroup / CHudImages (on_event_draw/set_int) / CHudNumberIndicator
CHudManager (create_page/get_page/update/reset; get_hud_manager export)
Menus: CMainMenu CGameMenu COptionsMenu CDeathMenu CSaveMenu CLoadMenu
       CLoading CComicsPlayer CVideoPlayer   (all load_state from Lua tables)
```

The Lua `hud` global (hud.lua) is the page definition consumed by
`CHudPageWindow::load_state`; entries: `{class_name, name, text, fade_in/out,
fonts={FNT_NAME_DEFAULT=...}, materials={}, pos={x,y}, size={w,h}, z_order}`
(pos/size in design pixels of a 1024-wide screen; native scales by aspect).

## 8. Save system

- `Save*.ds2gsf`: SV+CL state (`LuaObject::save_state` per widget/actor +
  cvar snapshot). `Save*.tga` = thumbnail. `SMAP: SaveN` / `00000` lines in log.
- `CVarManager::SaveVars()` → `startup_autorun.cmd` rewrite (both copies!).
- Autosave on session start (`Saving game state SaveN.ds2gsf`).

## 9. Lua dialect (LuaPlus 5.0.1, modified)

- NO `#` length operator → `table.getn`; NO `%` modulo (`%`+space eats the rest of
  the line even inside strings); NO varargs expression in bodies; NO `select`,
  `os.*`, `string.gmatch/match/reverse`.
- HAVE: `table.concat/getn/setn/sort/insert/remove`, `unpack`, `string.gsub/format`,
  `pcall(f, args...)`, `coroutine.wrap`, `math.floor/fmod/max/min`,
  `engine.bitwise_and/or`, `debug.getinfo` (utils.traceback).
- Files MUST be CRLF (LF breaks the scanner: phantom line numbers, eaten strings).
- `include()`-loaded files are NOT preprocessed (no `#define`/`#include`); only
  natively loaded files (hud.lua, coroutines.lua) get the preprocessor.
- Two states (SV/CL) share cvars but not tables; `hud`/`ui_info_messages` exist
  CL-only; `info_message`/`spawn_entity`/`get_entities_by_classname` SV-only.

## 10. Trainer (mod) integration

- `scripts_you_are_empty.lua` → `include("trainer\\trainer.lua")`.
- Cheat state = cvars (F1-F8 binds in both `startup_autorun.cmd` copies);
  SV wrappers (god/ammo/easykill/speed/giveall/killall) installed by `_G` scan
  (§6 flat-merge rule); CL menu = HudText nodes injected at include time +
  `cl_actor_player.on_init` (because native builds the HUD tree at session
  start — §5.1).
- **Shipped UI = external trainer** (`trainer/native/trainer_external.c` →
  `trainer_external.exe`, launch it instead of the game; it forwards argv and
  spawns/attaches `you_are_empty.exe`). Plain Win32 panel, no injection:
  `ReadProcessMemory`/`WriteProcessMemory` against the cvar bus.
  - Discovery: Toolhelp32 snapshots (`Process32First` for `you_are_empty.exe`,
    `Module32First` for `ds2kernel.dll` + `0x1271C8` = CVarManager). psapi's
    `EnumProcessModules`/`GetModuleBaseNameA` fail with ERROR_PARTIAL_COPY (299)
    for every process in this environment — don't go back to them.
  - CVar node: name = **inline char[128] at +0x0** (not a pointer), valstr
    char[128] at +0x80, int mirror +0x100, float +0x104 (what
    `engine.get_var` reads), min/max +0x108/+0x10c, flags +0x110, next +0x114.
    List head = manager+8, alphabetical (`ai_disable` … `var_name`, 199 cvars).
  - Kick rule: sv_game `FUN_1003D2D0` bounces to the main menu when the **int**
    mirror of `dbg_save_test` is > 0 (every 5 s). The god cheat therefore
    writes float + valstr only; every other cvar gets int + float + valstr.
  - Panel is `WS_EX_TOPMOST` docked at the game's client origin +16: the game
    raises itself above sibling windows on level load and would swallow the
    clicks otherwise. A 250 ms timer re-syncs checkbox state from the cvar
    floats (nearest-value match, so value cheats like FOV/gravity show their
    real state); health readout = `msc_change`/`env_change` published by
    trainer.lua's CL update.
  - Options: god (`dbg_save_test`), infinite ammo (`dt_dist_scale`), easy
    kills (`cm_of_write`), speed x2 (`g_increased_molotov_distance`) — the
    four trainer.lua-wrapped cheats — plus native-cvar sprint
    (`g_sprinting_enabled`), freeze AI (`ai_disable`), wide FOV
    (`ui_fov_multiplier` = 1.3) and low gravity (`ph_gravity` = -400);
    Give-all / Kill-all are edge cvars (`ui_reduced_camera_bob` / `rpl_write`)
    that trainer.lua resets to 0 after firing.
  - If the game exits, the trainer relaunches it (the old find-every-tick
    spawn storm came from a missing relaunch path).
- Older experiment kept for reference: ImGui overlay (`trainer/native/
  overlay.cpp` + injector loader) bridging through `lua_machine()` +
  `LuaState::DoString`; superseded by the external trainer.

## 11. Known quirks / gotchas

- Modal dialogs (unknown-cvar warnings, LuaPlus `GetBoolean` assertions) block
  the loop AND the log flush.
- Game pauses while its window is inactive.
- `process_command` = whole-string lookup (no arg splitting).
- Binds to unknown cvars: "variable X not found" per press.
- `dbg_next_levels_test = 1` makes the level flow look for a missing
  `next_levels_test` table and spam every frame (avoid as a cheat bus slot).
- Engine rewrites the AppData `startup_autorun.cmd` on exit; game-root copy is
  a template — patch both or changes appear to vanish. The rewrite also
  **restores cvar state at next boot** (SaveVars dumps every cvar), so a
  session's cheats come back on launch — expected, not a bug.
- The game window raises itself above sibling top-level windows when a level
  loads; any helper panel (trainer, overlay) must be `WS_EX_TOPMOST` or the
  game silently eats its mouse clicks.
- psapi `EnumProcessModules`/`GetModuleBaseNameA` return ERROR_PARTIAL_COPY
  (299) for every process here; use Toolhelp32 snapshots instead.
- In-level the game captures the cursor (FPS-style): only relative SendInput
  deltas move it, absolute clicks miss menu buttons. Normal Win32 windows
  (the trainer panel) accept absolute clicks normally.