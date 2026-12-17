// Lesson: Scroll the world past the ship
// Keep the ship at x = 80. Two gates start half a screen apart. Each stores the top of its opening. Change GAP to make the course tighter.
#include "arcade.h"

enum { GAP = 100, SHIP = 80 };
static float y, speed;
static int gate[2], top[2];

static void reset(void)
{
    y = 128;
    speed = 0;
    gate[0] = 320;
    gate[1] = 560;
    top[0] = 82;
    top[1] = 60;
}

// Lesson: Give a tap one impulse
// Gravity adds to speed every tick. A tap replaces speed with an upward impulse. After twenty ticks the ship reaches the peak. The first press starts the round, so tap again to fly.
static void update(void)
{
    if (tap) speed = -3.6f;
    speed += 0.18f;
    y += speed;
    if (y < 16 || y+12 > H) { state = LOST; return; }

    for (int i = 0; i < 2; i++) {
        int old = gate[i];
        gate[i] -= 2;
        int end = top[i]+GAP;
        if (hit(SHIP,y,16,12,gate[i],16,32,top[i]-16) ||
            hit(SHIP,y,16,12,gate[i],end,32,H-end)) {
            state = LOST;
            return;
        }
        if (old+32 > SHIP && gate[i]+32 <= SHIP) {
            if (++score == 10) state = WON;
        }
        if (gate[i] <= -32) {
            gate[i] += W;
            top[i] = 44 + rand()%73;
        }
    }
}

// Lesson: Recycle both gates
// The scoring test checks for a crossing between two ticks. A simple less-than test would award points every frame. Watch for exactly one point after each trailing edge.
static void draw(void)
{
    box(0, 14, W, 2, PINK);
    for (int i = 0; i < 2; i++) {
        int end = top[i]+GAP;
        box(gate[i], 16, 32, top[i]-16, BLUE);
        box(gate[i], end, 32, H-end, BLUE);
    }
    box(SHIP,y,16,12,GOLD);
    box(SHIP+10,y+2,4,4,INK);
}
