# SHIP — You Are Empty external trainer

## How to run (one click)

Double-click **`Trainer.lnk`** (or `trainer_external.exe`) in the game root.

- Game not running  -> the trainer launches it and attaches (~1 s).
- Game already running -> the trainer attaches to it.
- Game closed while the trainer is open -> the trainer relaunches it.

Arguments are forwarded, so `trainer_external.exe -startmap med1` still works
for testing; plain double-click starts the game normally (main menu).

No install, no injection: the panel pokes the engine's cvar bus with
ReadProcessMemory / WriteProcessMemory. Close the trainer any time — the game
keeps running with whatever cvars were last set.

## Cheats

| Control      | CVar                          | What it does |
|--------------|-------------------------------|--------------|
| God mode     | `dbg_save_test` (float only)   | health topped up; never kicks to menu |
| Infinite ammo| `dt_dist_scale`                | weapon clips refilled every frame |
| Easy kills   | `cm_of_write`                 | damage x4 on every enemy |
| Speed x2     | `g_increased_molotov_distance` | player move props x2 |
| Sprint       | `g_sprinting_enabled`          | engine sprint cvar |
| Freeze AI    | `ai_disable`                  | engine AI cvar |
| Wide FOV     | `ui_fov_multiplier` = 1.3      | camera FOV multiplier |
| Low gravity  | `ph_gravity` = -400           | physics gravity (default -1050) |
| Give all     | `ui_reduced_camera_bob`        | edge cvar: spawns all weapons, resets to 0 |
| Kill all     | `rpl_write`                    | edge cvar: 99999 damage to every enemy, resets to 0 |

Health readout = `msc_change` / `env_change`, published by `trainer.lua`.

The panel is topmost and docks at the game's top-left corner; a 250 ms timer
re-syncs every checkbox from the live cvar value, so state set in-game (F1-F8
binds) shows up in the panel and vice versa.

## Rebuild

`gameres\scripts\you_are_empty\trainer\native\build.cmd`
(kill `trainer_external.exe` first — a running trainer locks the exe in the
game root and the copy step fails silently).

## Notes

- Cheat state persists between sessions: the engine's SaveVars dumps every
  cvar into `startup_autorun.cmd` on exit, so last session's cheats come back.
- Docs: `REFERENCE.md` (architecture / quirks), `LUA.md` (lua inventory),
  `INDEX.md` (named native symbols).