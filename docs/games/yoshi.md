# Yoshi's Woolly World (EU v16) on NativeU

Work in progress on the `game/yoshi` branch. Numbers below were measured on an Apple silicon Mac
(Metal, 2026-12-20); nothing here is a release claim. No game data, saves or frames are in the repository.

## Status

- Boots through the controller screen, title, file and mode select, the intro cutscene and Craft Island, then into
  World 1-1 (level card, START) with the scripted pad route `tools/yoshi-pad-11.txt`.
- Cutscene 3D renders correctly. Root causes fixed (checked draw by draw against Cemu): copied display lists
  (`NWIIU_DL_COPY_REPLAY=1`), MRT slot restore on context switch (`NWIIU_CONTEXT_REGS=2`), multi-block uniform
  fetches, and stream-out execution.
- Frame dumps are written as RGB. The game's final composite has alpha near 0 over the 3D area, which made raw dumps
  look blank in viewers that honour alpha (`NWIIU_FRAME_DUMP_ALPHA=1` keeps raw alpha).

## Measured

| Item | Result |
|---|---|
| Intro cutscene, profile `yoshi` alone | 7.5-9.5 fps, about 650-865 Metal command buffers per frame |
| Intro cutscene, `yoshi-fast` (`nativeu-fast` + `nativeu-threaded`) | 29.4-29.8 fps (the game's own 30 fps target), 18 command buffers per frame, about 8 ms guest main thread, about 9 ms GPU per frame |
| Shader list | 764 pipeline records, 148 vertex signatures, 1 prewarm tier (246 records) |
| Fresh empty cache, route to 1-1 with the list | live compiles: translate 0, pipeline 0, stalls 0; 26 async background builds (about 1,300-1,700 without the list) |
| ctest on the earlier base | 216/216 passed |

## Open issues

- Levels run at swap interval 1 (60 fps target). Level speed has not been measured on the speed set; the first
  seconds after a level load ran about 20 fps while shaders were still compiling (before the list existed).
- The harvested list covers boot, intro, hub and the 1-1 start card only. Other worlds are not harvested.
- The PM/WWHD/TPHD regression gates were run for the HLE changes on Color Splash only (title, movie, route 0 live,
  speed identical). WWHD and TPHD gates have not been run on this branch, so it is not ready for main.
- The chained generator flavour for `yoshi-fast` is config only and has not been built.
- Wonder-wool counter in a synthetic save stays 0 (pattern block meaning unverified).
- Indexed, instanced and texture-sampling stream-out draws are skipped (logged).

## Tools

- `tools/yoshi_save.py`: reads and edits `savedata.dat` (clear-all, collectibles, `--at W6-3` resume point). Round
  trips are covered by `tools/tests/yoshi_save_test.py` on synthetic data.
- `tools/yoshi_carry.sh`: carries live-compiled shaders into the next run's cache.
