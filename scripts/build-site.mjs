import { copyFile, mkdir, rm, writeFile } from "node:fs/promises";
import { dirname, resolve } from "node:path";
import { fileURLToPath } from "node:url";

const projectRoot = resolve(dirname(fileURLToPath(import.meta.url)), "..");
const outputDirectory = resolve(projectRoot, "_site");
const publicFiles = ["index.html", "terms.html", "LICENSE"];

await rm(outputDirectory, { recursive: true, force: true });
await mkdir(resolve(outputDirectory, "assets"), { recursive: true });

for (const filename of publicFiles) {
    await copyFile(resolve(projectRoot, filename), resolve(outputDirectory, filename));
}

await copyFile(
    resolve(projectRoot, "assets", "jovian-drift.svg"),
    resolve(outputDirectory, "assets", "jovian-drift.svg")
);
await writeFile(resolve(outputDirectory, ".nojekyll"), "");

console.log(`Static game site built in ${outputDirectory}`);
