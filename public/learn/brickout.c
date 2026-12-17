// Lesson: Lay out a wall
// Use one array for four rows of ten bricks. Index 23 belongs to column 3 and row 2. A live brick stores 1. Start with three chances.
#include "arcade.h"

static int bricks[40], paddle, lives, width, boost;
static int x, y, dx, dy;

static void serve(void)
{
    x = paddle-3;
    y = 236;
    dx = 2;
    dy = -3;
}

static void reset(void)
{
    for (int i = 0; i < 40; i++) bricks[i] = 1;
    paddle = W/2;
    lives = 3;
    width = 64;
    boost = 0;
    serve();
}

// Lesson: Play a short tune
// Ask SDL for mono audio at 48000 samples per second. Each 2400-sample note lasts 50 ms. Alternate the sign every half period to make a quiet square wave. If audio is unavailable the game can still run.
static void chime(int notes)
{
    static SDL_AudioDeviceID device;
    if (!device) {
        if (SDL_InitSubSystem(SDL_INIT_AUDIO) < 0) return;
        SDL_AudioSpec spec = {0};
        spec.freq = 48000;
        spec.format = AUDIO_S16SYS;
        spec.channels = 1;
        spec.samples = 1024;
        device = SDL_OpenAudioDevice(NULL, 0, &spec, NULL, 0);
        if (!device) return;
        SDL_PauseAudioDevice(device, 0);
    }
    const int periods[] = { 92, 73, 61 };
    Sint16 samples[2400];
    for (int n = 0; n < notes; n++) {
        int period = periods[n];
        for (int i = 0; i < 2400; i++)
            samples[i] = i%period < period/2 ? 1100 : -1100;
        SDL_QueueAudio(device, samples, sizeof samples);
    }
}

// Lesson: Bounce off one brick
// Compare the previous horizontal position with the brick. If the ball was outside its sides, reverse horizontal speed. Otherwise reverse vertical speed. Return after one hit so a seam cannot reverse the ball twice.
static void wall(void)
{
    for (int i = 0; i < 40; i++) {
        int a = 10 + i%10*46;
        int b = 26 + i/10*16;
        if (!bricks[i] || !hit(x,y,6,6,a,b,44,14)) continue;
        bricks[i] = 0;
        if (x-dx+6 <= a || x-dx >= a+44) dx = -dx;
        else dy = -dy;
        if (i%7 == 0) boost = 300;
        if (++score == 40) state = WON;
        chime(state == WON ? 3 : 1);
        return;
    }
}

// Lesson: Give the player control over the rebound
// The paddle position marks its center. A hit near an edge sends the ball sideways faster. Gold bricks widen the paddle for five seconds. Move the paddle away to test losing a life.
static void update(void)
{
    width = boost ? 100 : 64;
    if (boost) boost--;
    paddle += 5*(right-left);
    paddle = SDL_clamp(paddle, width/2, W-width/2);
    x += dx;
    y += dy;
    if (x < 0 || x > W-6) {
        x = SDL_clamp(x, 0, W-6);
        dx = -dx;
    }
    if (y < 16) { y = 16; dy = -dy; }
    wall();
    if (dy > 0 && hit(x,y,6,6,paddle-width/2,248,width,8)) {
        y = 242;
        dy = -3;
        dx = (x+3-paddle)/9;
        if (!dx) dx = 1;
    }
    if (y >= H) {
        if (--lives == 0) state = LOST;
        else serve();
    }
}

// Lesson: Draw the remaining chances
// Use exactly the same brick spacing as the collision loop. The three small squares at the top left show lives. Watch the score advance once per missing brick.
static void draw(void)
{
    for (int i = 0; i < 40; i++)
        if (bricks[i])
            box(10+i%10*46, 26+i/10*16, 44, 14, i%7 ? BLUE : GOLD);
    for (int i = 0; i < lives; i++) box(5+i*12, 4, 8, 8, PINK);
    box(paddle-width/2, 248, width, 8, MINT);
    box(x, y, 6, 6, WHITE);
}
