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
await writeFile(resolve(outputDirectory, "robots.txt"), [
    "User-agent: *",
    "Allow: /",
    "",
    "User-agent: GPTBot",
    "Disallow: /",
    "",
    "User-agent: ChatGPT-User",
    "Disallow: /",
    "",
    "User-agent: ClaudeBot",
    "Disallow: /",
    "",
    "User-agent: Claude-Web",
    "Disallow: /",
    "",
    "User-agent: anthropic-ai",
    "Disallow: /",
    "",
    "User-agent: Google-Extended",
    "Disallow: /",
    "",
    "User-agent: CCBot",
    "Disallow: /",
    "",
    "User-agent: Bytespider",
    "Disallow: /",
    "",
    "User-agent: Meta-ExternalAgent",
    "Disallow: /",
    "",
    "User-agent: Applebot-Extended",
    "Disallow: /",
    "",
    "User-agent: OAI-SearchBot",
    "Disallow: /",
    "",
].join("\n"));
await writeFile(resolve(outputDirectory, "_headers"), [
    "/*",
    "  X-Content-Type-Options: nosniff",
    "  X-Frame-Options: SAMEORIGIN",
    "  Referrer-Policy: strict-origin-when-cross-origin",
    "  Permissions-Policy: camera=(), microphone=(), geolocation=()",
    "  Content-Security-Policy: default-src 'self'; script-src 'self' 'unsafe-inline' https://cdn.babylonjs.com; style-src 'self' 'unsafe-inline'; img-src 'self' data:; media-src 'none'; connect-src 'none'; frame-ancestors 'self'; base-uri 'self'; form-action 'none'",
    "",
    "/index.html",
    "  Cache-Control: no-store",
    "",
    "/terms.html",
    "  Cache-Control: no-store",
    "",
].join("\n"));

console.log(`Static game site built in ${outputDirectory}`);
