// Lesson: Put a point on the screen
// Save arcade.h beside this file. Static variables keep their values between ticks. Start the ship near the left edge, halfway down.
#include "arcade.h"

static int x, y;

static void reset(void)
{
    x = 32;
    y = H/2;
}

// Lesson: Move toward a target
// Subtract opposite directions to get -1, 0 or 1. At two pixels per tick you cover 120 pixels in one second. Try holding both directions together.
static void update(void)
{
    x += 2*(right-left);
    y += 2*(down-up);
    x = SDL_clamp(x, 0, W-24);
    y = SDL_clamp(y, 16, H-25);
    if (hit(x, y, 24, 25, 420, 60, 20, 20)) {
        score = 1;
        state = WON;
    }
}

// Lesson: Build a blue triangle from strips
// Each column starts a little lower and ends a little higher. The bounding box is deliberately easier to hit than the tip. Compile now and steer into the mint square.
static void draw(void)
{
    box(420, 60, 20, 20, MINT);
    for (int i = 0; i < 24; i++)
        box(x+i, y+i/2, 1, 25-i, BLUE);
}
