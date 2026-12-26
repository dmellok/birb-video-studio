# birb.chat Video Studio

Make a short film with two simulated Stickies. Pick who sends the first message, draw a reply, play the tune on the receiving screen and finish with a game. Everything runs locally. No hardware, account or second checkout is needed.

[Watch the 46-second Facebook cut](web/sample.mp4) · [Open its project](examples/facebook.json)

![Studio with Pip and Dot showing the same drawing on two Sticky screens](docs/studio.png)

## Start on a Mac

Install the Xcode Command Line Tools if you don't have a C compiler. With Homebrew installed, run these commands from the repository folder.

```sh
brew install uv cmake ninja ffmpeg
./studio
```

You can also double-click **Open Studio.command** in Finder. The first launch downloads the locked Python dependencies, builds the simulator and opens [the editor](http://127.0.0.1:8789). Leave Terminal open while editing. Press Control-C in Terminal to stop the server. Use `./studio serve --port 8790 --no-browser` to choose a different port.

## Make a film

1. Start with **Sticky showcase** for the Facebook cut, **Night owls** for a vertical chess story or **Best of three** for a short game of Noughts & Crosses.
2. Rename the two cast members. Select a shot to edit its sender, content, headline and caption. Use `{left}` and `{right}` in captions to follow cast changes.
3. Add, remove or reorder scenes. The optional game always plays last. The closing card can show a QR code for any short HTTPS URL. The showcase includes the original Discord invite. Check it before sharing a new film.
4. Select **Update preview** to play a fresh half-width render. Until then the viewer shows the previous cut. Click a shot in a rendered project to seek into it. **Save project** downloads JSON that you can reopen later. Save edits before switching templates or leaving the page.
5. Choose the feed or vertical format, turn touch rings, device audio and the Coo Club backing track on or off, then select **Export MP4**. A full export always renders from the project.

Each export creates its own folder under `exports/` with **film.mp4**, **cover.png**, **project.json** and **timeline.json**. Video uses H.264 at 25 fps and AAC stereo. Feed is 1080 × 1350 and vertical is 1080 × 1920. Keep a few GB of disk space free for temporary frames. The editor remembers only the last three preview folders and leaves exports alone. Posting is manual.

## What you can script

The [example files](examples) are editable JSON. Each film has 1–10 scenes, plus an optional closing card. Side 0 is the left Sticky and side 1 is the right.

| Scene | Supported values |
|---|---|
| chat | 1–48 printable ASCII characters. The director taps the English keyboard and uses text input for characters on other keyboard layers. |
| reaction | 24 animated pigeons from the simulator sheets |
| draw | Cat or moon, drawn stroke by stroke from [the path library](media/drawings.json) |
| tune | 2–16 notes, each a digit from 1 through 8. The receiving Sticky plays the card. |
| game | One scripted sequence of Four in a Row, Chess, Noughts & Crosses or Duet. Moves are defined in [director.py](director.py). |

Use the CLI for a repeatable export. Run it from the repository root and choose a fresh output directory each time.

```sh
./studio render examples/facebook.json --out exports/showcase
./studio render examples/night-owls.json --preview --out exports/chess-draft
.venv/bin/python -m unittest discover -s tests -v
```

## How it works

- [studio.py](studio.py) serves the editor on loopback, validates input and runs one render at a time. It uses FFmpeg with libx264 and builds the QR locally.
- [director.py](director.py) starts two independent [Sticky processes](simulator/sim/sticky.c), injects touches, forwards encoded cards and moves, and checks the receiver and both boards. The panel, gestures and sounds use a 40 ms clock.
- [render.py](render.py) composites the 480 × 800 panels, courier, captions and closing card. It mixes the original device sounds and ducks the backing track during tune scenes.
- The simulator uses birb.chat 0.3.28 UI, game code, fonts and art from private birb-chat commit `1677dcabd4976a8d99f197aaa343db139a6f8ebe`. Its headless adapter, CMake target and standalone room-name helper are specific to this repo. LVGL 9.6.1 source is bundled as a compressed subset from `a57f5f6880774798fed780267f0c7f7ed28e4973`. See [NOTICE](NOTICE) and [LICENSE](LICENSE).

The two screens exchange packets through local pipes with staged delivery timing. Use real devices to evaluate radio latency, panel refresh or battery life. No messages go to a Nest, a real chat or a social network. The studio is public. See [LICENSE](LICENSE) and [NOTICE](NOTICE) for reuse terms.
