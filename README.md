# You Are Empty — External Trainer

A standalone Win32 control panel for **You Are Empty (Absolute Edition)** (DS2
engine, 2006, 32-bit). No injection, no DLL hooking: the panel attaches to the
game process and flips cheats through the engine's own **cvar bus** with
`ReadProcessMemory` / `WriteProcessMemory`, so cheats work mid-level without the
game ever bouncing to the main menu.

```
[ trainer_external.exe ]  --RPM/WPM-->  [ you_are_empty.exe :: CVarManager ]
        Win32 panel                        ds2kernel.dll + 0x1271C8
                                          199 cvars, alphabetical list
[ trainer.lua ]  --same cvars-->  SV wrappers (god/ammo/easykill/speed/
                                  giveall/killall) + CL in-game menu (F1)
```

- **Panel**: 8 toggles (God mode, Infinite ammo, Easy kills, Speed x2, Sprint,
  Freeze AI, Wide FOV, Low gravity) + Give all / Kill all buttons + health
  readout. Topmost, docks at the game's top-left, re-syncs from live cvar
  values every 250 ms.
- **Game side**: `trainer.lua` (LuaPlus 5.0.1) wraps actor classes for the
  cheats and publishes health into two cvars the panel reads.

---

## Installation

One file, no install ritual: **`YouAreEmptyTrainerSetup.exe`** (3.3 MB,
self-contained — the panel exe, `trainer.lua`, docs and all native sources are
packed inside it as resources).

1. Run the setup exe (anywhere; it needs no game running).
2. Point it at the game folder (`Browse...` if the pre-filled path is wrong —
   the folder that contains `you_are_empty.exe`).
3. Press **Install**. It unpacks, into the game folder:
   - `trainer_external.exe` — the panel / launcher;
   - `gameres\scripts\you_are_empty\trainer\…` — `trainer.lua`, docs
     (README/SHIP/REFERENCE/LUA/INDEX) and the native sources + build scripts;
   - a desktop shortcut **"You Are Empty Trainer"** (checkbox; a `Trainer.lnk`
     is also dropped in the game root);
   - optionally launches the trainer right away (checkbox).
4. Done. Silent install: `YouAreEmptyTrainerSetup.exe -silent`.

Rebuild the setup itself with `installer\build_installer.cmd`
(windres + gcc, LLVM-MinGW or any gcc; re-packs whatever is in the tree).

## Startup

- **Double-click `trainer_external.exe`** (or your shortcut), or start the game
  first and open the trainer afterwards — both orders work:
  - game not running → the trainer launches it and attaches in ~1 s;
  - game running → the trainer attaches to it;
  - game closed while the trainer is open → the trainer relaunches it.
- Arguments are forwarded to the game (`trainer_external.exe -startmap med1`
  jumps straight into a level for testing).
- The panel appears docked over the game's top-left corner and stays on top.
- **In-game keys also work**: F1 menu, F2 god, F3 ammo, F4 easykill, F5 speed,
  F7 killall, F8 giveall — same cvars, same state, both ways.
- Closing the trainer leaves the game running with the cheats still set;
  closing the game keeps everything for the next session (the engine saves all
  cvars on exit, so last session's cheats come back — intended).

## Build

```
native\build.cmd        # LLVM-MinGW (clang -m32) or any gcc; 32-bit x86
```

Kills nothing for you: stop a running `trainer_external.exe` first, or the
`copy` step fails silently on the locked exe. Outputs `trainer_external.exe`
(plain Win32), plus the older ImGui overlay experiment
(`trainer_overlay.dll` + `trainer_loader.exe`).

## Docs

| File | Content |
|---|---|
| `SHIP.md` | one-click run guide + cheat → cvar table |
| `REFERENCE.md` | full reverse-engineering reference: module map, boot/per-frame flow, cvar node layout, kick rule, quirks |
| `LUA.md` | generated inventory of the whole lua script tree |
| `INDEX.md` | generated index of named native symbols per binary |

## Quirks worth knowing

- The SV main-menu kick rule reads the **int mirror** of `dbg_save_test`; the
  god cheat therefore writes only the float (+ valstr), which is why god never
  bounces you to the menu.
- The game raises itself above sibling windows on level load — the panel is
  `WS_EX_TOPMOST` so your clicks keep landing on it.
- psapi's module enumeration fails with `ERROR_PARTIAL_COPY` in some
  environments; discovery uses Toolhelp32 snapshots instead.
- Lua dialect is LuaPlus 5.0.1: CRLF files, no `#`, no `%` modulo,
  `table.getn` — keep it that way when editing `trainer.lua`.