// Lesson: Keep fractions of a pixel
// Position changes by velocity. A small thrust changes velocity, so the ship keeps drifting after you release Up. Store fractions until it is time to draw.
#include "arcade.h"

typedef struct { float x, y, vx, vy; int size; } Rock;
static Rock rocks[12];
static float x, y, vx, vy, angle;
static float sx, sy, svx, svy;
static int life;

static void reset(void)
{
    x = W/2;
    y = H/2;
    vx = vy = angle = 0;
    life = 0;
    for (int i = 0; i < 12; i++) rocks[i].size = 0;
    for (int i = 0; i < 4; i++) {
        Rock r = { i%2 ? 400 : 40, i<2 ? 32 : 210,
                   i%2 ? -0.6f : 0.6f, i<2 ? 0.3f : -0.3f, 24 };
        rocks[i] = r;
    }
}

// Lesson: Point the engine and the cannon
// Zero radians points right. Cosine gives the horizontal part of a unit step and sine gives the vertical part. Positive angles turn clockwise because screen Y grows downward.
static void wrap(float *a, int limit)
{
    if (*a < 0) *a += limit;
    if (*a >= limit) *a -= limit;
}

static void steer(void)
{
    angle += (right-left)*0.065f;
    float ax = cosf(angle), ay = sinf(angle);
    if (up) {
        vx += ax*0.04f;
        vy += ay*0.04f;
    }
    if (down) { vx *= 0.92f; vy *= 0.92f; }
    vx = SDL_clamp(vx, -3.0f, 3.0f);
    vy = SDL_clamp(vy, -3.0f, 3.0f);
    x += vx;
    y += vy;
    wrap(&x, W);
    wrap(&y, H);
    if (fire && !life) {
        sx = x;
        sy = y;
        svx = ax*6;
        svy = ay*6;
        life = 40;
    }
    if (life) {
        sx += svx;
        sy += svy;
        wrap(&sx, W);
        wrap(&sy, H);
    }
}

// Lesson: Split a rock into two smaller ones
// Reserve slots 0 through 3 for parents. Parent i owns slots 4+2*i and 5+2*i. The last parent uses slots 10 and 11, so no dynamic allocation is needed.
static void split(int i)
{
    Rock *r = &rocks[i];
    if (r->size == 24) {
        for (int j = 0; j < 2; j++) {
            Rock child = { r->x+j*12, r->y, j ? 1.2f : -1.2f,
                           r->vy*3, 12 };
            rocks[4+2*i+j] = child;
        }
    }
    r->size = 0;
    if (++score == 12) state = WON;
}

static void update(void)
{
    steer();
    for (int i = 0; i < 12; i++) {
        Rock *r = &rocks[i];
        int size = r->size;
        if (!size) continue;
        r->x += r->vx;
        r->y += r->vy;
        wrap(&r->x, W);
        wrap(&r->y, H);
        if (life && hit(sx,sy,4,4,r->x,r->y,size,size)) {
            life = 0;
            split(i);
        } else if (hit(x-5,y-5,10,10,r->x,r->y,size,size)) {
            state = LOST;
            return;
        }
    }
    if (life) life--;
}

// Lesson: Mark the nose
// The small white square points along the firing direction. Turn without thrust, then accelerate and rotate again. Compare where the nose points with where the ship travels.
static void draw(void)
{
    for (int i = 0; i < 12; i++) {
        Rock r = rocks[i];
        if (r.size) box(r.x,r.y,r.size,r.size,r.size == 24 ? PINK : GOLD);
    }
    box(x-5,y-5,10,10,MINT);
    box(x+cosf(angle)*9-2, y+sinf(angle)*9-2, 4,4,WHITE);
    if (life) box(sx,sy,4,4,WHITE);
}
