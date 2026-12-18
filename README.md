# InkDragon · 墨龙

[中文说明](README.zh-CN.md) · [Film downloads](https://github.com/foxnet66/InkDragon/releases)

A drop of ink hits the water. Mountains rise from the wash, a dragon breaks through the mist, and its last turn becomes a circle of ink around the title.

![InkDragon animated preview](docs/preview.webp)

The silent preview runs at 10 fps. The full film runs for 20 seconds at 60 fps, with a 48 kHz stereo score. The 4K master contains 1,200 frames at 3840 × 2160.

## Render the film

Use Linux or WSL with Bash, GCC with OpenMP, ImageMagick and FFmpeg with libx264 and ffprobe. The renderer runs on the CPU. Allow at least 2 GB of free disk space. Run from the repository root. Repeated runs replace the local render and caches.

```bash
bash render.sh
```

To inspect nine frames before a full render, run the following command. The previews are 1280 × 720 PPM images under `frames/`.

```bash
bash render.sh 60 142 247 397 538 690 794 902 1110
```

## Inside the animation

| Time | Scene | Source |
| --- | --- | --- |
| 0–3 s | Ink drop, crown splash and 340,000 tracer particles in a 2D fluid field | fluid.cpp, earth.h |
| 3–4.8 s | Cranes cross the mountain valley | earth.h, sky.h |
| 4.8–9.2 s | A curved spine carries gold-edged scales into the clouds | serpent.h, scales.h |
| 9.2–13.8 s | The dragon roars at frame 690 and the camera sweeps past its eye | face.h |
| 13.8–20 s | The dragon traces a brush circle, then the title and seal appear | serpent.h, seal.h |

The C++ renderer combines procedural geometry with five AI-generated ink paintings in `art/`. The face and claws use articulated textured meshes. Some textures are smaller than the final frame, so close-ups retain soft painted edges.

## Rebuild the score

The render script uses the included stereo mix, `score.wav`. To change the music, install Python 3, NumPy, SciPy, FluidSynth 3 and the TimGM6mb soundfont. Set the soundfont path in `orchestra.py` and back up the mix before running the following commands.

```bash
python3 orchestra.py
python3 score.py
bash mux.sh
```

The last command reuses four existing video segments. Use `bash render.sh` if you have not rendered the film yet.
