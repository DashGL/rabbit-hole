// Lesson: Count cells instead of pixels
// Each cell is 16 pixels square. Reserve the top strip for the score. Store the head at index zero. Three starting cells plus twelve apples is the most space we need.
#include "arcade.h"

typedef struct { int x, y; } Cell;
static Cell body[15], apple;
static int length, dx, dy, timer, turnX, turnY;

static int occupied(Cell p, int count)
{
    for (int i = 0; i < count; i++)
        if (body[i].x == p.x && body[i].y == p.y) return 1;
    return 0;
}

static void feed(void)
{
    do {
        apple.x = rand()%30;
        apple.y = rand()%16;
    } while (occupied(apple, length));
}

static void reset(void)
{
    length = 3;
    for (int i = 0; i < length; i++) {
        body[i].x = 8-i;
        body[i].y = 8;
    }
    dx = turnX = 1;
    dy = turnY = timer = 0;
    feed();
}

// Lesson: Save a turn until the next step
// Read the pad on every tick but move only every eighth tick. Only accept a turn perpendicular to the last move. That prevents a quick double tap from reversing into the neck.
static void update(void)
{
    if (dx && up != down) { turnX = 0; turnY = down-up; }
    if (dy && left != right) { turnX = right-left; turnY = 0; }
    if (++timer < 8) return;
    timer = 0;
    dx = turnX;
    dy = turnY;
    Cell next = { body[0].x+dx, body[0].y+dy };
    int eat = next.x == apple.x && next.y == apple.y;

    // The old tail vacates its square unless we grow.
    if (next.x < 0 || next.x >= 30 || next.y < 0 || next.y >= 16 ||
        occupied(next, length-1+eat)) {
        state = LOST;
        return;
    }
    if (eat) length++;
    for (int i = length-1; i > 0; i--) body[i] = body[i-1];
    body[0] = next;
    if (eat) {
        if (++score == 12) state = WON;
        else feed();
    }
}

// Lesson: Convert cells back to pixels
// Leave a two-pixel gap between squares. Try changing only the timer limit to 12 and predict how many steps the snake will take each second.
static void draw(void)
{
    if (state != WON)
        box(apple.x*16+2, apple.y*16+18, 12, 12, PINK);
    for (int i = 0; i < length; i++)
        box(body[i].x*16+1, body[i].y*16+17, 14, 14, i ? MINT : WHITE);
}
