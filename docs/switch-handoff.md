# Switch port: speed stack handoff (2026-12-23)

This note covers the Switch (Horizon, devkitA64 + libnx + deko3d) build of the runtime: what the speed stack contains and how far
each part has been validated. Techniques are described by engine and workload pattern. The per-title rows live in the title
profiles.

Validation levels:
- **HW**: real Switch runs (hbmenu NRO on stock Atmosphere).
- **rig**: Ryujinx, either throttled to roughly A57 speed or at full speed. The rig models guest-side cost well (it predicted a 181 ms
  hub frame where the hardware measured 185 ms). It cannot price render-thread store costs, the A57 memory system or I-cache layout.
- **unit**: host unit tests only.

## Hardware results so far

| configuration | result |
|---|---|
| poll worker moved off the render core + render ring 1024 | hub frame 358 -> 185 ms (1.94x); ring-full events 570/frame -> 0; level 6-7 fps; 0 live shader compiles |
| + gate-free leaf imports | loads faster, hub ~6 fps |
| + render overhaul (sparse/hashed/cached uniforms, resident index buffers, half-ring refill) | menus much more responsive; hub 4-5 fps, title 4 fps, level 5-7 fps |
| second title (NW4F-class menus + H.264 intro) | title 12-18 fps, gameplay 3-4.5 fps, no faults, 0 missing HLE imports, 0 live compiles; skipping the intro movie works |
| controller input | works (pad thread; presses during a load stall are read after the stall) |

The combined stack (everything below in one NRO) has not run on hardware yet.

## What the stack contains

| technique | env word (default) | level |
|---|---|---|
| byte-pair archive decoder HLE decodes all buffered input per call (charges min(instr, quantum)) | `NWIIU_HLE_BPE=1` (off) | rig + unit: first title asset open ~74 s sooner on the throttled rig |
| render thread: half-ring refill, sparse uniform staging (zero hole skipped), 64-bit uniform hash skip, CPU-cached uniform chunks, resident index buffers | `NWIIU_RENDER_THREAD_REFILL`, `NWIIU_NX_UNIFORM_SPARSE`, `NWIIU_NX_UNIFORM_HASH`, `NWIIU_NX_UNIFORM_CACHED`, `NWIIU_RESIDENT_INDEX` (off) | HW + rig + unit |
| per-swap shader-translation memo, bulk uniform reads | `NWIIU_SHADER_DRAW_MEMO`, `NWIIU_UNIFORM_BULK` (off) | unit (no gain on the rig) |
| content pack: one index + < 4 GB parts, opened once, case-insensitive RAM index (FAT32 loose-file opens cost ~16 ms each) | on when `content.cpak` exists, `NWIIU_FS_CPAK=0` off; packer `tools/nx_cpak.py` | rig + unit (byte-identical read-back of a full title) |
| CPU boost only while booting or while a load episode is open (60 s cap, 30 s cooldown) | `NWIIU_NX_LOAD_BOOST=1` (off) | unit |
| blocking task-manager workers (park on the job-list mutex instead of a yield spin) | `NWIIU_REWRITES=taskmgr_wait` (off), `NWIIU_TASK_WAIT=0` kill switch; finder `tools/taskwait_find.py` | unit |
| gate-free leaf imports (imports that never block or touch gate-protected state skip the HLE gate) | `NWIIU_LEAF_IMPORT=1` (off) | HW + rig: throttled map intro 978 -> 721 ms/f, steady map 205 -> 157 ms/f |
| thread placement by name or entry | `NWIIU_THREAD_CORE=name=<t>:<c>` / `entry=<hex>:<c>`, `NWIIU_NX_WORKER_CORE` | HW |
| memory census + governor (trims transfer spares, textures, idle command chunks) | `NWIIU_MEMBUDGET=census|1` (off), `NWIIU_FS_READ_DIRECT=1` (off) | unit |
| audio: audout pump on a libnx thread, underrun concealment (30 ms loop, 50 ms bound, crossfades) | `NWIIU_NX_AUDIO=1`, `NWIIU_NX_AUDIO_CONCEAL=0` off | rig + unit |
| trimmed uniform push zero-fills the whole bound range (fixes stale-ring reads) | always | unit |
| title runs in its own 30 fps frame mode at full game speed (all-or-nothing frame-mode pin rows, swap-interval floor 2) | `NWIIU_NX_TARGET_FPS=30` + `NWIIU_FRAME_PIN_30` row (off) | rig + unit: level game speed 1.86x at equal ms/frame |
| per-entry env overlay (variant NRO folder env.txt on top of the title's) | env.txt | unit |
| frame-based press latch (each press edge queued and held >= n game frames) | `NWIIU_PAD_LATCH_FRAMES=n` (off) | unit |
| event-driven yield park, spin-join park | `NWIIU_YIELD_PARK_EVENT`, `NWIIU_SUSPEND_WAIT` (off) | unit |
| code-memory guest window commit granule | `NWIIU_NX_WINDOW_GRANULE_KB` (64..2048, default 2048) | unit |
| boot splash + stall spinner | `NWIIU_SPLASH=1` (off) | unit |
| NRO NACP name "NativeU - <Game>" | build | unit |

## Open items
1. Run the combined stack on hardware; check that audio plays on hardware.
2. Main-thread guest code runs at ~45 ns/instr at the hub (~100 ms of a 185 ms frame). Profile it on hardware (CP_PROF + PC_SAMPLE).
3. Render thread ~250 us/draw at ~570 draws. Get a per-phase split on hardware.
4. Load stalls (12-42 s with no presents) are a single CPU-bound guest thread. Load boost, taskwait and the BPE change target them but are unproven on hardware.
5. Guest memory window: `svcMapPhysicalMemory` is refused under hbloader (system resource 0). The code-memory window
   (`NWIIU_NX_GUEST_WINDOW=1`) has not run on hardware yet.
6. Hot/cold code layout and pinned-argument codegen: no verdict on the rig, so they need a hardware A/B.

## Reading hardware logs
Use the window-title `FPS ... | x fps | y ms` lines (every 30 swaps). The `nxm2 fps=` line is a cumulative average since boot.
`nxperf` rows are 300-swap blends that include stalls.
