<p align="center"><img src="assets/banner.svg" alt="OpenScreenDraw: draw and point on any monitor" width="100%"></p>

<p align="center">
<a href="LICENSE"><img alt="License: MIT" src="https://img.shields.io/badge/license-MIT-blue.svg"></a>
<a href="https://github.com/GameOwerMedia/OpenScreenDraw/actions/workflows/ci.yml"><img alt="CI" src="https://github.com/GameOwerMedia/OpenScreenDraw/actions/workflows/ci.yml/badge.svg"></a>
<img alt="Platform: Windows x64" src="https://img.shields.io/badge/platform-Windows%2010%2F11%20x64-lightgrey.svg">
<img alt="Size: 49 KB" src="https://img.shields.io/badge/binary-49%20KB-brightgreen.svg">
</p>

**OpenScreenDraw** lets you draw on any monitor and point with a fading laser, for example while you share your screen. It is one 49 KB native Windows program with no runtime, no installer and no network access, and it uses no CPU while idle.

## Abstract

Screen-annotation tools usually keep a full-screen overlay and its pixel buffers alive all the time, or run on a managed runtime. That costs memory and sometimes CPU even when nobody is drawing. OpenScreenDraw is written in plain C against the Win32 API with no C runtime. It creates windows and buffers only when they are needed and frees them afterwards.

- **Input.** While you draw, each monitor is covered by a layered window at alpha 1. It receives clicks but owns no pixel buffer in the process.
- **Drawing buffers.** A monitor gets a buffer only when you draw on it, and the screen is updated only inside the changed rectangle.
- **Laser.** The laser listens to raw mouse input instead of a hook or polling. It draws into a window the size of the trail, and its fade timer stops as soon as nothing is fading.

On the development machine (Windows 11, four 1080p monitors) the idle process used a 228 KB working set, 1.5 MB of private memory and 0 ms of CPU time over a 10 s window. A built-in self-test checks 19 behaviours: 12 by reading pixels back from the screen, 7 by checking program state.

## Usage

### Get it
- **Build** (Windows 10 1703 or later, x64; Visual Studio 2022+ or the Build Tools with *Desktop development with C++*):
  ```bat
  git clone https://github.com/GameOwerMedia/OpenScreenDraw
  cd OpenScreenDraw
  build.cmd
  ```
  `build.cmd` locates the MSVC toolset with `vswhere` and produces `OpenScreenDraw.exe`. No Windows SDK headers are needed: the source declares the API it uses, and the import libraries are generated from the `.def` files in `src/`.
- **Download:** the [v0.1.0 release](https://github.com/GameOwerMedia/OpenScreenDraw/releases) has the exe and its SHA-256; every CI run also uploads the built `OpenScreenDraw.exe` as an artifact (kept 90 days).

### Quick start
1. Run `OpenScreenDraw.exe`. A red dot appears in the tray.
2. Press **Ctrl+Shift+D** and draw. Press **Esc** to clear everything and close.
3. Press **Ctrl+Shift+L** to switch the laser pointer on or off. You keep using the PC normally while it is on.

Running the exe again while it is already running toggles drawing in the running copy. That makes a desktop shortcut or a pinned icon act as a "draw" button. The command-line options are:

| Option | Effect |
|---|---|
| `--draw` | start drawing (or toggle it in the running copy) |
| `--laser` | toggle the laser pointer |
| `--quit` | quit the running copy |
| `--selftest` | run the end-to-end self-test and write `selftest.log` |

### Keys

| Key | Action |
|---|---|
| `Ctrl+Shift+D` | start / stop drawing; when stopped, the drawing stays and clicks go through |
| `Ctrl+Shift+L` | laser pointer on / off |
| `Esc` or `Ctrl+C` | clear everything and close |
| `Ctrl+Shift+X` | clear, close and switch the laser off, from any app |
| `Ctrl+Z` / `Ctrl+Y` | undo / redo |
| `Delete` | clear all, keep drawing |
| `P` `H` `L` `A` `R` `O` | pen, highlighter, line, arrow, rectangle, ellipse |
| `1`–`6` | red, yellow, green, blue, white, black |
| mouse wheel, `+` / `-` | thicker / thinner |
| hold `Shift` | straight line, 45° snap, square, circle |
| right-click | stop drawing, keep it on screen |
| `F1` | show / hide the key list on screen |

Tray icon: a left click toggles drawing. The right-click menu has the laser, the key list, *Start with Windows*, the settings file and Exit.

### Configuration
`OpenScreenDraw.ini` is created next to the exe on first start:

```ini
[OpenScreenDraw]
DrawHotkey=Ctrl+Shift+D
LaserHotkey=Ctrl+Shift+L
ClearHotkey=Ctrl+Shift+X
```

Modifiers are `Ctrl`, `Shift`, `Alt` and `Win`; keys are `A`–`Z`, `0`–`9` and `F1`–`F24`. Restart the program after editing. If one of your hotkeys cannot be registered (taken by another program, or not valid), a tray notification names it. The program also stores `Welcomed=1` there after the first-start notification, and writes `OpenScreenDraw.ico` next to the exe so desktop shortcuts can use the icon. Keep the exe in a folder you can write to; in a read-only folder the defaults are used and the first-start notification repeats.

Extra keys not in the table: `Backspace` (same as Delete), `E` (ellipse), `[` / `]` (thinner / thicker), `?` (key list), numpad `1`–`6` (colours), `Ctrl+Shift+Z` (redo).

## Method

<p align="center"><img src="assets/architecture.svg" alt="Architecture: hotkeys and tray drive a controller; input windows feed the stroke engine, which draws into per-monitor surfaces; raw mouse input feeds the laser window" width="100%"></p>
<p align="center"><em>Figure 1. Components and when each one exists. Dashed boxes exist only while they are in use.</em></p>

**Process at rest.** One hidden top-level window receives the global hotkeys (`RegisterHotKey`), tray messages and display changes. Besides that window and the tray icon there are no timers, no pixel buffers and no threads started by the program; the few threads Task Manager shows (four on the development machine) are created by Windows, not by the program, for example the loader's worker threads. After it goes idle the program calls `SetProcessWorkingSetSize(-1, -1)`.

**Input while drawing.** Each monitor gets a borderless topmost window with `WS_EX_LAYERED` and `SetLayeredWindowAttributes(alpha = 1)`. At alpha 1/255 the window is invisible (the self-test checks that the screen is unchanged), but it is hit-testable. This avoids a full-screen alpha-1 bitmap per monitor. The window under the pointer takes keyboard focus. The windows are destroyed when drawing stops.

**Drawing surfaces.** Shapes are stored as point lists in monitor coordinates, so undo and redo re-render from the list. A monitor's surface is created on the first stroke on that monitor:
- a 32-bit premultiplied DIB section;
- a click-through layered window (`WS_EX_LAYERED | WS_EX_TRANSPARENT`).

Updates go through `UpdateLayeredWindowIndirect` with `prcDirty` set to the changed rectangle. A monitor whose last shape is undone or cleared loses its surface and buffer.

**Rasteriser.** All strokes are anti-aliased capsules (thick segments with round ends). Coverage comes from the distance between a pixel centre and the segment, and the square root is only taken in the anti-aliased band.
- Rectangles are four capsules, ellipses a polyline whose step follows the perimeter, and arrows a shaft plus a filled triangle with edge-distance coverage.
- Pen strokes are drawn incrementally, one segment per mouse move.
- Shape previews (line, arrow, rectangle, ellipse) restore the previous dirty rectangle from a snapshot taken at mouse-down, then draw again.
- The highlighter accumulates per-pixel coverage with `max` in an 8-bit mask and composites the mask over the snapshot. A stroke that crosses itself therefore stays one even layer instead of getting darker where it overlaps.

**Laser.** While the laser is on, the program registers for raw mouse input (`RIDEV_INPUTSINK`). Each move event appends the cursor position with a timestamp.
- A 15 ms timer renders the trail into a small DIB the size of the trail's bounding box. Segment width and alpha fall with age (650 ms), and the trail blends with `max` alpha so joints do not double up.
- Expired points are dropped. When only the dot is left, the timer stops. A still pointer therefore costs nothing.
- Switching the laser off unregisters raw input and frees the window and buffer.

**No C runtime.** The program links with `/NODEFAULTLIB` and a custom entry point. `memset` and `memcpy` are `rep stosb` / `rep movsb` intrinsics, the square root is a bit-level estimate refined by two Newton steps, and formatting uses `wsprintf` from user32. The import list is `kernel32`, `user32`, `gdi32`, `shell32` and `advapi32` only; CI checks this.

## Evaluation

| What | How to reproduce | Result (dev machine) |
|---|---|---|
| End-to-end behaviour, 19 checks | `powershell -File tests\selftest.ps1` | 19 / 19 pass |
| Idle footprint | `powershell -File tests\measure-idle.ps1` | 228 KB working set, 1 496 KB private, 4 threads, 0 ms CPU in 10 s |
| Binary and dependencies | CI step *Check the binary has no C runtime dependency* | 49 664 bytes with MSVC 14.50 (other toolsets give a slightly different size); only the five system DLLs above |

The self-test drives the real windows with posted mouse messages, so the physical pointer never moves. It reads pixels back from the screen with `BitBlt(CAPTUREBLT)`, which includes layered windows the way desktop capture does. It checks:
- the pen colour on monitor 1 and an arrow on monitor 2;
- that the input windows leave the screen unchanged;
- that undo removes the arrow and frees the empty monitor's buffer;
- that after stopping, the drawing stays and the window is click-through;
- that Esc clears everything;
- the highlighter colour against the exact compositing formula, including a back-and-forth stroke (no double layer);
- the laser trail, its fade, the dot that stays, the timer that stops, and the release of its buffer.

On a machine with one monitor (such as a CI runner) the "second monitor" checks run on the same monitor, so multi-monitor behaviour is only covered on multi-monitor machines.

Not measured:
- real hit-testing and click-through with a physical mouse: the self-test posts mouse messages straight to the windows and checks the click-through window style, it does not click;
- the raw-input path of the laser: the self-test feeds trail points directly, so registration and `WM_INPUT` handling are exercised only in normal use;
- latency from mouse to pixel;
- behaviour on mixed-DPI multi-monitor setups, beyond the code being per-monitor DPI aware;
- GPU memory used by the desktop compositor for the layered windows;
- capture by specific conferencing applications.

Peak memory while drawing is higher than idle. The self-test peaked at about 50 MB working set with two 1080p surfaces, a snapshot and a highlighter mask, and dropped back to under 0.2 MB after clearing.

## Limitations and threat model

- **Windows 10 1703 or later, x64 only.** The program imports `SetProcessDpiAwarenessContext` directly.
- **Window-only sharing does not show the drawing.** Sharing your whole screen shows it. Sharing a single application window shows only that window, and the overlay is a separate window.
- Exclusive-fullscreen programs (some games) can draw above topmost windows.
- A shape belongs to the monitor it starts on and is clipped at that monitor's edge.
- The global hotkeys are unavailable to other programs while OpenScreenDraw runs. `Ctrl+Shift+L` is used by some editors and spreadsheets; change it in the ini if you need it there.
- The on-screen hint (2 s after a tool change) and the F1 list are visible to viewers of a shared screen.
- Changing the display setup (plugging in a projector, changing resolution or scaling) clears all drawings, because monitor geometry changes.
- No pen pressure, no text tool, no saving drawings to a file.
- The exe is not code-signed. SmartScreen warns about downloaded unsigned programs, and some antivirus heuristics react to global hotkeys, raw input and a Run-key option. Build from source, or compare the SHA-256 printed by CI with your download.
- Other programs running as the same user can send the program's own toggle and quit messages (as the `--draw`, `--laser` and `--quit` options do).
- **Security surface:**
  - no network access;
  - files written only next to the exe (`OpenScreenDraw.ini`, `OpenScreenDraw.ico`, and `selftest.log` in test mode);
  - the registry key `HKCU\...\Run` is read when the tray menu opens (to show the *Start with Windows* tick) and written only when you click that item;
  - raw mouse input is registered only while the laser is on, and only the cursor position is read. Keyboard input is never read outside the program's own focused drawing windows.

## Related work

- [ZoomIt](https://learn.microsoft.com/sysinternals/downloads/zoomit) (Sysinternals): zoom, draw and type on screen for presentations.
- [gInk](https://github.com/geovens/gInk) and its fork [ppInk](https://github.com/pubpub-zz/ppInk): open-source on-screen annotation for Windows, built on .NET.
- [Epic Pen](https://epicpen.com/): a commercial screen-annotation tool.

OpenScreenDraw aims at a small footprint: no runtime, no overlay buffers and no CPU use while idle. We have not measured the tools above, so this is a design difference, not a benchmark.

## Roadmap

- Optional text labels.
- Strokes that continue across monitor edges.
- A per-monitor DPI test on a mixed-scaling setup in CI.

## Citation

If you use OpenScreenDraw in academic work, please cite it using [`CITATION.cff`](CITATION.cff).

## License

[MIT](LICENSE). Copyright (c) 2026 OverJK
