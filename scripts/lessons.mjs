import { readFileSync } from "node:fs";

// Each checkpoint appends a small, removable test to the code typed so far.
// Once the real update() exists, only draw() needs a temporary definition.
const ship = "box(x, y, 24, 25, BLUE);";
const paddle = "box(paddle-width/2, 248, width, 8, MINT);\nbox(x,y,6,6,WHITE);";
const well = `for (int j = 0; j < ROWS; j++)
    for (int i = 0; i < COLS; i++)
        if (grid[j][i]) box(144+i*16,16+j*16,15,15,BLUE);`;
const fleet = `for (int i = 0; i < 24; i++)
    if (active[i]) box(column(i),row(i),20,12,BLUE);`;
const rocks = `for (int i = 0; i < 12; i++) {
    Rock r = rocks[i];
    if (r.size) box(r.x,r.y,r.size,r.size,PINK);
}
box(x-5,y-5,10,10,MINT);`;
const gates = `for (int i = 0; i < 2; i++) {
    box(gate[i],top[i]-4,32,4,BLUE);
    box(gate[i],top[i]+GAP,32,4,BLUE);
}
box(SHIP,y,16,12,GOLD);`;

// [what to check, temporary drawing, temporary update, temporary reset]
const checks = {
    triangle: [
        ["A blue rectangle waits on the left.", ship, ""],
        ["Steer into the target to earn a check mark.", ship+"\nbox(420,60,20,20,MINT);"],
        ["The rectangle becomes a triangle. Reach the target and restart."],
    ],
    brickout: [
        ["The ball rests just above the paddle.", paddle, ""],
        ["After starting, tap action again to play three notes.", paddle, "if (tap) chime(3);"],
        ["The ball removes one brick and bounces away. Restart the preview to repeat.",
         paddle+`\nfor (int i = 0; i < 40; i++)
    if (bricks[i]) box(10+i%10*46,26+i/10*16,44,14,BLUE);`,
         "y += dy;\nwall();\nif (y > H) state = LOST;"],
        ["Play blind for a moment. Listen for a hit and watch the score.", paddle],
        ["Clear all 40 bricks. Gold bricks widen the paddle for five seconds."],
    ],
    snake: [
        ["Find the apple and the three starting cells.",
         `box(apple.x*16,apple.y*16+16,12,12,PINK);
for (int i = 0; i < length; i++)
    box(body[i].x*16,body[i].y*16+16,12,12,MINT);`, ""],
        ["Steer the head. Hit an edge to check the loss screen.",
         "box(body[0].x*16,body[0].y*16+16,12,12,WHITE);\nbox(apple.x*16,apple.y*16+16,12,12,PINK);"],
        ["Collect twelve apples without hitting a wall or your body."],
    ],
    blocks: [
        ["Tap action to inspect all seven stencils.",
         `for (int i = 0; i < 16; i++)
    if (pieces[kind][i] == '#')
        box(64+i%4*16,32+i/4*16,15,15,GOLD);`,
         "if (tap) kind = (kind+1)%7;", "kind = 0;"],
        ["Tap action to rotate. Four turns restore the starting shape.",
         `for (int j = 0; j < 4; j++)
    for (int i = 0; i < 4; i++)
        if (filled(i,j,rotation))
            box(144+(x+i)*16,16+(y+j)*16,15,15,GOLD);`,
         "if (tap) rotation = (rotation+1)%4;"],
        ["Tap action to clear two full rows. The lone square drops to the floor.", well,
         `if (tap) clear_rows();
else if (!score) {
    grid[ROWS-3][0] = 1;
    for (int i = 0; i < COLS; i++)
        grid[ROWS-1][i] = grid[ROWS-2][i] = 1;
}`],
        ["Hold Down to stamp pieces. This test shows only the locked squares.", well],
        ["Move left or right, tap to rotate and hold Down to speed up. Clear six rows."],
    ],
    fleet: [
        ["Count three rows of eight drones.", fleet, ""],
        ["Watch the formation drop when it reaches the side.", fleet, "march();"],
        ["Hold action to fire. Dodge the red bolt.", fleet+`
box(player,248,24,10,MINT);
if (shotY >= 0) box(shotX,shotY,4,8,GOLD);
if (bombY >= 0) box(bombX,bombY,4,8,PINK);`],
        ["Clear the fleet before it reaches your ship."],
    ],
    orbit: [
        ["Four rocks surround the stationary ship.", rocks, ""],
        ["Hold Up for thrust, then release it. Down brakes. Turn with Left and Right.", rocks, "steer();"],
        ["Hold action to shoot. Watch a large rock split into two.", rocks+"\nif (life) box(sx,sy,4,4,WHITE);"],
        ["Use the white nose to aim. Destroy all twelve rocks and fragments."],
    ],
    glide: [
        ["The blue marks outline the first opening.", gates, ""],
        ["Tap action repeatedly to stay between the moving marks.", gates],
        ["Start, then tap to boost. Fly through ten gaps."],
    ],
};

function stub(name, body) {
    if (body === undefined) return "";
    const lines = body ? body.split("\n").map(line => "    "+line+"\n").join("") : "";
    return "\nstatic void "+name+"(void)\n{\n"+lines+"}\n";
}

export function sections(file) {
    const source = readFileSync("public/learn/"+file, "utf8");
    return source.split(/(?=^\/\/ Lesson: )/m).map(raw => {
        const [title, description, ...code] = raw.split("\n");
        return { raw, title: title.slice(11), description: description.slice(3), code: code.join("\n").trimEnd() };
    });
}

export const names = Object.keys(checks);

export function steps(name) {
    const parts = sections(name+".c");
    if (parts.length !== checks[name].length) throw Error("Missing checkpoint for "+name);
    let prefix = "";
    return parts.map((part, i) => {
        prefix += part.raw;
        const [goal, draw, update, reset] = checks[name][i];
        const test = stub("reset", reset)+stub("update", update)+stub("draw", draw);
        return { ...part, goal, test, source: prefix+test, id: name+"-"+(i+1) };
    });
}
