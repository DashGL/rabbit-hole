import { mkdirSync, writeFileSync, readFileSync, existsSync, copyFileSync, rmSync } from "node:fs";
import { execFileSync } from "node:child_process";
import { names, steps } from "./lessons.mjs";

const dir = "public/previews";
mkdirSync(dir, { recursive: true });
const header = readFileSync("public/learn/arcade.h", "utf8");
const flags = ["-std=c11", "-Os", "-sUSE_SDL=2", "-sENVIRONMENT=web", "-sALLOW_MEMORY_GROWTH=1"];
const cmd = process.platform === "win32" ? "emcc.bat" : "emcc";
const options = { shell: process.platform === "win32" };
const version = execFileSync(cmd, ["--version"], options).toString();
const stamp = JSON.stringify({ version, flags, header });
const cache = "node_modules/.cache/rabbit-wasm";
const rebuild = !existsSync(cache) || readFileSync(cache, "utf8") !== stamp;
copyFileSync("public/learn/arcade.h", dir+"/arcade.h");
for (const name of names) {
    for (const { id, source } of steps(name)) {
        const base = dir+"/"+id;
        if (!rebuild && [".js", ".wasm", ".c"].every(ext => existsSync(base+ext))
            && readFileSync(base+".c", "utf8") === source) continue;
        console.log("Compiling "+id);
        rmSync(base+".js", { force: true });
        writeFileSync(base+".c", source);
        try {
            execFileSync(cmd, [base+".c", ...flags, "-o", base+".js"], { ...options, stdio: "inherit" });
        } catch (error) {
            rmSync(base+".js", { force: true });
            throw error;
        }
    }
}
mkdirSync("node_modules/.cache", { recursive: true });
writeFileSync(cache, stamp);
