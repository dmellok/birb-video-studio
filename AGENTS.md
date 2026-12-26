# Making videos with birb.chat Video Studio

When someone asks for a video, render it and hand back the finished film and editable project. Use the CLI from the repo root. This checkout includes both Sticky simulators, artwork and sounds. No physical devices, cloud login, firmware checkout or running browser is needed.

## Pick a starting cut

| Project | Best for | Starting length |
| --- | --- | --- |
| `examples/quick.json` | A short exchange and Noughts & Crosses | 15.08 s |
| `examples/night-owls.json` | A vertical story with a sketch, tune and chess | 38.72 s |
| `examples/facebook.json` | The Sticky Facebook showcase with Four in a Row and a Discord card | 46 s |

Follow the user's brief. If they leave the direction open, start with Pip and Dot, a short question and a reply that shows the feature in action. For example, Pip asks “still awake?” and Dot draws a moon. Let the screens tell the story. Keep captions short enough to read on a phone.

Keep the sunflower yellow, pixel artwork, original device UI and courier animation. Leave touch rings and device sounds on for demonstrations. The bundled backing track quiets during tune scenes. Use fictional chats. Describe these as simulated Stickies and avoid claims about real radio speed or e-ink refresh.

## Prepare a take

On macOS check for a C compiler, uv, CMake, Ninja and FFmpeg with libx264 and ffprobe. See [README.md](README.md) for installation. The first run uses the lockfile to install dependencies and builds the simulator. Allow a few GB for temporary capture files.

Work in a fresh folder under the ignored `exports/` directory. Keep the printed path if your shell resets between commands. Leave the starter projects, bundled sample and simulator source intact for normal film requests.

```sh
mkdir -p exports
take=$(mktemp -d exports/take.XXXXXX)
echo "$take"
cp examples/quick.json "$take/script.json"
```

Choose the appropriate example above and edit the copy before rendering. [director.py](director.py) defines the accepted fields and game sequences.

- Use `feed` for 1080 × 1350 or `story` for 1080 × 1920. Set `music`, `sound` and `touch` to JSON booleans.
- Give `names` two distinct names of 1–10 ASCII letters or digits, starting with a letter. The left sender is `side` 0 and the right sender is 1.
- Include 1–10 scenes. Each needs `kind`, `side`, a string `value`, a `title` up to 40 characters and a `sub` up to 62. Both caption fields must be nonblank. Use `{left}` and `{right}` in captions. Chat text is literal.
- Set `outro` to `null` for a clean ending. A closing card takes 4.8 seconds and needs `title`, `sub`, `label` (up to 34 characters) and `url` (HTTPS, up to 70 ASCII characters). Only include the example Discord invitation if it suits the brief. Check the intended destination before delivery.

| Kind | Value |
| --- | --- |
| `chat` | 1–48 printable ASCII characters. Lowercase suits the visible keyboard. |
| `reaction` | An exact name from `REACTIONS` in director.py, such as `starry`, `hmmm` or `party` |
| `draw` | `cat` or `moon` |
| `tune` | A string of 2–16 digits from 1 through 8. The recipient plays the tune. |
| `game` | `four`, `three`, `chess` or `duet`. One scripted game at most, always last. The sender invites. |

## Preview, refine and export

```sh
./studio render "$take/script.json" --preview --out "$take/draft"
.venv/bin/python -m json.tool "$take/draft/timeline.json"
```

Open the draft MP4. Read the timeline checks for delivery, tune playback and game completion where applicable. Duration in seconds is `total / fps`. Chapter boundaries are frame numbers. Timing follows the actions. For a shorter film, trim dialogue, simplify the sequence or drop the closing card. Preserve the receiver's reply and the game result. Use fresh output names like `draft-2` for revisions.

```sh
./studio render "$take/script.json" --out "$take/final"
ffprobe -v error -show_entries stream=codec_name,width,height,avg_frame_rate:format=duration "$take/final/film.mp4"
ffmpeg -v error -xerror -i "$take/final/film.mp4" -f null -
```

Inspect the full-resolution film and cover. Check readable captions, touch placement, both screens at delivery, the final move and any QR card. Listen for chirps and tune playback when audio is requested. Confirm 25 fps, the requested dimensions, H.264 video and AAC audio. Report any checks you couldn't perform.

Hand back `final/film.mp4`, `final/cover.png` and `final/project.json` with the actual runtime and dimensions. Keep `timeline.json` alongside them. Copy to the requested destination without overwriting existing work. This repository is public. Keep personal projects and exports out of Git and leave publishing to the user unless explicitly requested.

For code changes, run `.venv/bin/python -m unittest discover -s tests -v` after building and render an affected example end to end.
