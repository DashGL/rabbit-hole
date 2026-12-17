// Lesson: Pack four squares into a small grid
// Each string is a 4 by 4 stencil. Adjacent string literals join in C. The well is twelve cells wide. Clear six rows to uncover the ramp.
#include "arcade.h"

enum { COLS = 12, ROWS = 16 };
static const char *pieces[] = {
    "...." "####" "...." "....",
    "...." ".##." ".##." "....",
    ".#.." "###." "...." "....",
    "#..." "###." "...." "....",
    "..#." "###." "...." "....",
    ".##." "##.." "...." "....",
    "##.." ".##." "...." "...."
};
static int grid[ROWS][COLS];
static int x, y, kind, rotation, timer, repeat;

// Lesson: Rotate by looking up a different cell
// To read a clockwise turn, trace a destination square back to its source. The top left reads the bottom left. Four turns return to the original index.
static int filled(int u, int v, int r)
{
    while (r-- > 0) {
        int old = u;
        u = v;
        v = 3-old;
    }
    return pieces[kind][v*4+u] == '#';
}

static int fits(int a, int b, int r)
{
    for (int j = 0; j < 4; j++)
        for (int i = 0; i < 4; i++) {
            if (!filled(i,j,r)) continue;
            int col = a+i, row = b+j;
            if (col < 0 || col >= COLS || row < 0 || row >= ROWS)
                return 0;
            if (grid[row][col]) return 0;
        }
    return 1;
}

static void spawn(void)
{
    kind = rand()%7;
    x = COLS/2-2;
    y = rotation = timer = repeat = 0;
    if (!fits(x,y,0)) state = LOST;
}

static void reset(void)
{
    SDL_memset(grid, 0, sizeof grid);
    spawn();
}

// Lesson: Compact from the floor up
// Read every row once. Copy only incomplete rows to the write position, then erase the space above. This handles adjacent full rows in one pass.
static void clear_rows(void)
{
    int write = ROWS-1;
    for (int row = ROWS-1; row >= 0; row--) {
        int count = 0;
        for (int i = 0; i < COLS; i++) count += grid[row][i];
        if (count == COLS) {
            score++;
        } else {
            for (int i = 0; i < COLS; i++) grid[write][i] = grid[row][i];
            write--;
        }
    }
    while (write >= 0) {
        for (int i = 0; i < COLS; i++) grid[write][i] = 0;
        write--;
    }
}

// Lesson: Try each move before committing it
// A tap rotates once. Holding a direction repeats every six ticks. If a downward step fails, stamp the piece into the grid, remove rows and check whether another piece can enter.
static void update(void)
{
    int next = (rotation+1)%4;
    if (tap && fits(x,y,next)) rotation = next;
    int step = right-left;
    if (!step) repeat = 0;
    else if (repeat) repeat--;
    else {
        if (fits(x+step,y,rotation)) x += step;
        repeat = 5;
    }
    if (++timer < (down ? 3 : 30)) return;
    timer = 0;
    if (fits(x,y+1,rotation)) { y++; return; }
    for (int j = 0; j < 4; j++)
        for (int i = 0; i < 4; i++)
            if (filled(i,j,rotation)) grid[y+j][x+i] = 1;
    clear_rows();
    if (score >= 6) state = WON;
    else spawn();
}

// Lesson: Show which cells can still move
// Blue squares are locked. Gold squares still belong to the falling piece. Test rotating next to a wall. An invalid turn should leave the piece where it was.
static void draw(void)
{
    box(142, 16, 196, 256, WHITE);
    for (int j = 0; j < ROWS; j++)
        for (int i = 0; i < COLS; i++)
            box(144+i*16, 16+j*16, 16, 16, grid[j][i] ? BLUE : INK);
    if (state == WON || state == LOST) return;
    for (int j = 0; j < 4; j++)
        for (int i = 0; i < 4; i++)
            if (filled(i,j,rotation))
                box(144+(x+i)*16, 16+(y+j)*16, 15, 15, GOLD);
}
