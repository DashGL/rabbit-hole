// Compile separately for each lesson so tests can exercise its private state.
#include <assert.h>
#define main lesson_main
#include LESSON
#undef main

static void start_round(void)
{
    tap = 1;
    tick();
    tap = 0;
    assert(state == PLAY && score == 0);
}

int main(void)
{
    assert(SDL_Init(SDL_INIT_VIDEO) == 0);
    SDL_Window *window = SDL_CreateWindow("test", 0, 0, W, H, SDL_WINDOW_HIDDEN);
    assert(window);
    screen = SDL_CreateRenderer(window, -1, SDL_RENDERER_SOFTWARE);
    assert(screen);
    reset();
    frame();
    assert(!hit(0,0,4,4,4,0,4,4));
    assert(hit(0,0,4,4,3,0,4,4));
    start_round();
    frame();
#if defined(triangle)
    x = 395;
    y = 60;
    right = 1;
    tick();
    assert(state == WON && score == 1);
#elif defined(brickout)
    x = 12;
    y = 21;
    dy = 3;
    wall();
    assert(!bricks[0] && dy == -3 && score == 1 && boost == 300);
    wall();
    assert(score == 1);
    for (int i = 0; i < 3; i++) {
        y = H;
        dy = 3;
        tick();
    }
    assert(state == LOST);
#elif defined(snake)
    apple = (Cell){9,8};
    left = 1;
    for (int i = 0; i < 8; i++) tick();
    assert(length == 4 && score == 1 && body[0].x == 9);
    assert(!occupied(apple, length));
    for (int i = 0; i < 30*8; i++) tick();
    assert(state == LOST);
#elif defined(blocks)
    for (kind = 0; kind < 7; kind++)
        for (int r = 0; r < 4; r++) {
            assert(fits(4,0,r) && !fits(-4,0,r));
            int cells = 0;
            for (int i = 0; i < 16; i++) cells += filled(i%4,i/4,r);
            assert(cells == 4);
        }
    kind = 0;
    for (int i = 0; i < COLS; i++)
        grid[ROWS-1][i] = grid[ROWS-2][i] = 1;
    grid[ROWS-3][1] = 1;
    clear_rows();
    assert(score == 2 && grid[ROWS-1][1] && !grid[ROWS-2][1]);
    grid[0][5] = grid[1][5] = 1;
    spawn();
    assert(state == LOST);
#elif defined(fleet)
    shotX = column(0)+2;
    shotY = row(0)+5;
    tick();
    assert(score == 1 && !active[0] && shotY < 0);
    bombX = player;
    bombY = 245;
    tick();
    assert(state == LOST);
#elif defined(orbit)
    x = -1;
    wrap(&x, W);
    assert(x == W-1);
    for (int i = 0; i < 12; i++) {
        assert(rocks[i].size == (i < 4 ? 24 : 12));
        split(i);
    }
    assert(score == 12 && state == WON);
#elif defined(glide)
    gate[0] = SHIP-31;
    tick();
    tick();
    assert(score == 1);
    gate[0] = SHIP;
    y = 30;
    tick();
    assert(state == LOST);
#else
#error Unrecognized lesson
#endif
    frame();
    start_round();
    frame();
    SDL_DestroyRenderer(screen);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
