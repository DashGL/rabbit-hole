// Lesson: Give every game the same small contract
// Each .c file includes this header once. A declaration tells C which functions will appear later. The loop calls reset once, update 60 times per simulated second and draw once per frame.
#include <SDL.h>
#include <math.h>
#include <stdlib.h>

enum { W = 480, H = 272 };
enum { READY, PLAY, WON, LOST };
enum { WHITE = 0xf4f1de, MINT = 0x48e5b4, GOLD = 0xffca58,
       PINK = 0xff647c, BLUE = 0x609aff, INK = 0x10162a };

static SDL_Renderer *screen;
static int state, score;
static int left, right, up, down, fire, tap;

static void reset(void);
static void update(void);
static void draw(void);

// Lesson: Draw with rectangles
// Coordinates grow right and down. A color stores red, green and blue in three bytes. Shift each byte into the low position before converting it to Uint8. Strict comparisons let two edges touch without overlapping.
static void box(int x, int y, int w, int h, int color)
{
    SDL_Rect r = { x, y, w, h };
    SDL_SetRenderDrawColor(screen, (Uint8)(color >> 16),
                           (Uint8)(color >> 8), (Uint8)color, 255);
    SDL_RenderFillRect(screen, &r);
}

static inline int hit(int x, int y, int w, int h,
                      int a, int b, int c, int d)
{
    return x < a+c && a < x+w && y < b+d && b < y+h;
}

// Lesson: Print a score without a font file
// A digit is five rows of three bits. For example, 5 is binary 101, so the outside squares light up. Read the rightmost decimal digit with % 10, then remove it with integer division.
static void number(int n)
{
    static const int digits[10][5] = {
        {7,5,5,5,7}, {2,6,2,2,7}, {7,1,7,4,7}, {7,1,7,1,7},
        {5,5,7,1,1}, {7,4,7,1,7}, {7,4,7,5,7}, {7,1,1,1,1},
        {7,5,7,5,7}, {7,5,7,1,7}
    };
    int x = W-12;
    do {
        for (int y = 0; y < 5; y++)
            for (int i = 0; i < 3; i++)
                if (digits[n%10][y] & (4 >> i))
                    box(x+i*2, 4+y*2, 2, 2, WHITE);
        x -= 8;
        n /= 10;
    } while (n);
}

// Lesson: Read a direction and a single press
// A held button stays true for many ticks. Save its old value so a jump or rotation only happens on the first tick. A controller can be connected before launch or during play.
static SDL_GameController *pad;
static int pressed;

static int button(SDL_GameControllerButton id)
{
    return pad && SDL_GameControllerGetButton(pad, id);
}

static void input(void)
{
    const Uint8 *key = SDL_GetKeyboardState(NULL);
    left  = key[SDL_SCANCODE_LEFT]  || button(SDL_CONTROLLER_BUTTON_DPAD_LEFT);
    right = key[SDL_SCANCODE_RIGHT] || button(SDL_CONTROLLER_BUTTON_DPAD_RIGHT);
    up    = key[SDL_SCANCODE_UP]    || button(SDL_CONTROLLER_BUTTON_DPAD_UP);
    down  = key[SDL_SCANCODE_DOWN]  || button(SDL_CONTROLLER_BUTTON_DPAD_DOWN);
    int held = key[SDL_SCANCODE_SPACE] || button(SDL_CONTROLLER_BUTTON_A);
    tap = pressed || (held && !fire);
    pressed = 0;
    fire = held;
}

// Lesson: Separate a fresh round from a finished one
// The triangle means start, a green check means success and a red cross means retry. Keep drawing the frozen game underneath. Pressing the action button starts a new round without also taking a turn.
static void tick(void)
{
    if (state == PLAY) {
        update();
    } else if (tap) {
        score = 0;
        reset();
        state = PLAY;
    }
}

static void frame(void)
{
    SDL_SetRenderDrawColor(screen, 16, 22, 42, 255);
    SDL_RenderClear(screen);
    draw();
    number(score);
    if (state != PLAY) {
        box(212, 108, 56, 56, INK);
        for (int i = 0; i < 24; i++) {
            if (state == READY)
                box(228+i, 124+i/2, 1, 25-i, GOLD);
            if (state == LOST) {
                box(226+i, 122+i, 4, 4, PINK);
                box(249-i, 122+i, 4, 4, PINK);
            }
            if (state == WON)
                box(226+i, 144-abs(i-7), 4, 4, MINT);
        }
    }
    SDL_RenderPresent(screen);
}

// Lesson: Open the window and run the clock
// SDL ticks count milliseconds. Add 60 units per millisecond and spend 1000 per update. This avoids rounding a tick down to 16 ms. Cap long pauses so returning to the game never triggers minutes of catch-up.
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

static Uint32 last, budget;
static int running = 1;

static void pump(void)
{
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        // Remember short taps that begin and end between two ticks.
        if (e.type == SDL_KEYDOWN && !e.key.repeat &&
            e.key.keysym.scancode == SDL_SCANCODE_SPACE)
            pressed = 1;
        if (e.type == SDL_CONTROLLERBUTTONDOWN &&
            e.cbutton.button == SDL_CONTROLLER_BUTTON_A)
            pressed = 1;
        if (e.type == SDL_QUIT)
            running = 0;
        if (e.type == SDL_CONTROLLERDEVICEADDED && !pad)
            pad = SDL_GameControllerOpen(e.cdevice.which);
        if (e.type == SDL_CONTROLLERDEVICEREMOVED && pad &&
            !SDL_GameControllerGetAttached(pad)) {
            SDL_GameControllerClose(pad);
            pad = NULL;
        }
    }
    Uint32 now = SDL_GetTicks();
    budget += SDL_min(now-last, 100u) * 60;
    last = now;
    if (budget < 1000) {
#ifndef __EMSCRIPTEN__
        SDL_Delay(1);
#endif
        return;
    }
    while (budget >= 1000) {
        input();
        if (SDL_GetKeyboardState(NULL)[SDL_SCANCODE_ESCAPE] ||
            button(SDL_CONTROLLER_BUTTON_START))
            running = 0;
        tick();
        budget -= 1000;
    }
    frame();
#ifdef __EMSCRIPTEN__
    if (!running) emscripten_cancel_main_loop();
#endif
}

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER) < 0) {
        SDL_Log("%s", SDL_GetError());
        return 1;
    }
    SDL_Window *window = SDL_CreateWindow("Down the Rabbit Hole",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        W*2, H*2, SDL_WINDOW_SHOWN);
    if (window)
        screen = SDL_CreateRenderer(window, -1, 0);
    if (!screen || SDL_RenderSetLogicalSize(screen, W, H) < 0) {
        SDL_Log("%s", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    reset();
    last = SDL_GetTicks();
#ifdef __EMSCRIPTEN__
    // Yield to the browser so it can deliver input and repaint.
    emscripten_set_main_loop(pump, 0, 1);
#else
    while (running) pump();
#endif
    if (pad) SDL_GameControllerClose(pad);
    SDL_DestroyRenderer(screen);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
