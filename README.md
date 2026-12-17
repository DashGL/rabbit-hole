# DashGL · Down the Rabbit Hole

Follow Kion and Dashie through a C11 and SDL2 course. Start with a moving
triangle, then build six arcade games. The Astro site includes a development
blog, concept art and playable WebAssembly previews for all 27 steps.

## Play or type along

Start at [the setup lesson](https://dashgl.com/story/forward/#setup).
Use the arrow keys and Space or the D-pad and bottom face button. Press
Space to begin or retry. Escape or controller Start exits. For the web
preview, choose **Run step**, then press Space. Use **Stop preview** to
release the game and its keyboard controls.

| Chapter | Source in public/learn | Practice |
| --- | --- | --- |
| Forward | triangle.c | Coordinates, input and drawing |
| Brickout | brickout.c | Rebounds, power-ups, lives and audio |
| Snake | snake.c | Arrays, growth and turns |
| Tetris | blocks.c | Rotation, collision and row removal |
| Invaders | fleet.c | Formation movement and projectiles |
| Asteroids | orbit.c | Velocity, thrust and splitting rocks |
| Flappy Bird | glide.c | Gravity, scrolling and crossing detection |

## Native builds

Install CMake 3.16+, a C compiler and SDL2 development files. The setup
lesson covers macOS, Windows with MSYS2, Linux and Raspberry Pi OS.
No Node.js installation is needed to build the games.

```sh
cmake -S public/learn -B build
cmake --build build
./build/triangle
```

On macOS or Linux run `sh tests/check.sh` with sdl2-config on PATH to
exercise each game using SDL's dummy video and audio drivers.

### Vita

The games use a 480 × 272 logical canvas, a 60 Hz simulation, fixed-size
arrays and SDL2's 2D renderer. With VitaSDK active and its bin on PATH:

```sh
vdpm install sdl2
cmake -S public/learn -B build/vita -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_TOOLCHAIN_FILE="$VITASDK/share/vita.toolchain.cmake"
cmake --build build/vita
```

Each VPK in build/vita has a unique title ID in DGLRH0000–DGLRH0006.
Cross-compilation checks packaging. Test input, sound and pacing on a Vita
before distributing binaries. The Android CMake branch is experimental.
Use SDL2's Android project with a controller and the LESSON cache variable.

## Build the website

Use Node.js 22, npm and an activated [Emscripten SDK](https://emscripten.org/docs/getting_started/downloads.html)
with emcc on PATH. CI uses 7.0.2. The first build downloads SDL2 and
compiles every checkpoint.

```sh
npm ci
npm run dev
```

Open the local URL Astro prints. Use `npm run build` for a production build,
`npm run preview` to inspect dist, and `npx knip` for unused files.

## Editing a lesson

1. Edit the C file in public/learn. Each `// Lesson: ` heading starts a step.
   The next comment is the explanation. The remaining code appears verbatim.
2. In scripts/lessons.mjs add an expected result and any temporary functions
   required to compile that prefix. The last step uses the full file unchanged.
3. Run `npm run wasm` after edits. It emits a complete C file, JavaScript
   loader and WASM module per step into ignored public/previews. The web
   component shows the same source and loads one preview at a time.
4. Check the lesson on its story page. Keep temporary tests out of later
   steps. Edit the shared window, controller and rendering code in arcade.h.

## Editing the site

- The timeline lives in `src/pages/index.astro`. Each chapter has a page
  under `src/pages/story/`. Keep the `#ending` targets in sync with the
  timeline. The public Asteroids route retains the spelling `/story/astroids`.
- Edit chapter order in `src/layouts/Story.astro` and the menus in
  `src/components/Navbar.astro`. Use `<Kion>` and `<Dashie>` for dialogue.
- Import scene and concept art from `src/assets/`. Numbered storyboard
  images are served directly from `public/storyboard/`. Filename case matters.
- Run `npm run post` to scaffold an MDX post in `src/content/blog/`.
  Use a unique title and replace the placeholder thumbnail. The required
  frontmatter is defined in `src/content/config.ts`. Related posts are
  selected by category and sorted by publication date.
- The separate visual novel prototype lives under `src/pages/novel/`.
