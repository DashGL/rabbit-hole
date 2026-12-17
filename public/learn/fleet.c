// Lesson: Move a formation with one offset
// Store one flag for each drone. Compute positions from a shared origin so the fleet turns together. A negative shot height means the launcher is ready.
#include "arcade.h"

static int active[24], origin, height, direction, clockTicks;
static int player, shotX, shotY, bombX, bombY;

static int column(int i) { return origin + i%8*36; }
static int row(int i) { return height + i/8*24; }

static void reset(void)
{
    for (int i = 0; i < 24; i++) active[i] = 1;
    origin = 20;
    height = 24;
    direction = 1;
    clockTicks = 0;
    player = W/2;
    shotY = bombY = -1;
}

// Lesson: March and return fire
// Move one pixel per tick. The formation is seven gaps plus one drone wide. Once per second choose a living drone to fire. Stop searching after one lap.
static void march(void)
{
    origin += direction;
    if (origin == 0 || origin == W-7*36-20) {
        direction = -direction;
        height += 12;
    }
    if (++clockTicks == 60) {
        clockTicks = 0;
        int start = rand()%24;
        for (int n = 0; n < 24; n++) {
            int i = (start+n)%24;
            if (active[i] && bombY < 0) {
                bombX = column(i)+8;
                bombY = row(i)+12;
                break;
            }
        }
    }
}

// Lesson: Reuse one projectile per side
// Let a held action button fire again after a hit or miss. A shot disappears on contact, so it can only score once. Dodge the red bolt while lining up the next shot.
static void update(void)
{
    player += 4*(right-left);
    player = SDL_clamp(player, 0, W-24);
    march();
    if (fire && shotY < 0) { shotX = player+10; shotY = 244; }
    if (shotY >= 0) shotY -= 5;
    if (bombY >= 0) {
        bombY += 3;
        if (hit(bombX,bombY,4,8,player,248,24,10)) {
            state = LOST;
            return;
        }
        if (bombY >= H) bombY = -1;
    }
    for (int i = 0; i < 24; i++) {
        if (!active[i]) continue;
        if (row(i)+12 >= 248) { state = LOST; return; }
        if (shotY >= 0 && hit(shotX,shotY,4,8,column(i),row(i),20,12)) {
            active[i] = 0;
            shotY = -1;
            if (++score == 24) state = WON;
        }
    }
}

// Lesson: Draw from the same coordinates
// Reuse column and row for drawing and collisions. Change the march distance per descent from 12 to 24 and see how much time you lose.
static void draw(void)
{
    for (int i = 0; i < 24; i++)
        if (active[i]) {
            box(column(i), row(i), 20, 12, BLUE);
            box(column(i)+6, row(i)+4, 8, 4, INK);
        }
    box(player, 248, 24, 10, MINT);
    box(player+10, 242, 4, 6, MINT);
    if (shotY >= 0) box(shotX, shotY, 4, 8, GOLD);
    if (bombY >= 0) box(bombX, bombY, 4, 8, PINK);
}
