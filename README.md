# Jovian Drift: The Last Stream

**Jovian Drift: The Last Stream** is a browser-playable liminal horror prototype credited to **soulzmit**, set in a research station drifting above Jupiter. Eight entities haunt the station: five fictional, streamer-inspired crew echoes and three original entities. Recover the five memory beacons, power three relays, restore the human crew, then reach and launch the escape rocket while the other entities remain active.

The characters are fictional parody, not depictions of real people or claims about real-world incidents. The game uses no real likenesses, logos, clips, or cloned voices; optional dialogue uses the browser's generic speech synthesis with captions. Its Jupiter-station setting, monsters, dialogue, and level are original and do not use Poppy Playtime characters or assets.

## Play the web build

Open `index.html` directly, or run the Flask server:

```bash
python -m pip install -r requirements.txt
python main.py
```

Visit [http://localhost:8080](http://localhost:8080). Babylon.js is loaded from a CDN, so the browser build needs an internet connection. The Flask server serves the game, terms, license, and logo.

### Controls

- **W / A / S / D** — Move
- **Mouse** — Look around
- **Shift** — Sprint (uses stamina)
- **Space** — Jump
- **F** — Toggle flashlight
- **E** — Interact with a nearby beacon, relay, crew member, or rocket console
- **V** — Toggle CRT / signal effects
- **M** — Toggle synthesized voice playback (captions remain enabled)
- **Esc** — Pause/resume

### Mission sequence

1. Recover all five memory beacons. One apparent beacon is a mimic.
2. Activate all three station relays.
3. Approach each revealed crew echo and restore them with **E**.
4. Interact with the rocket console and survive the launch countdown.

## Separate engine and art targets

These are distinct runtimes and asset tools—not engines stacked into one executable. Babylon.js is the playable web target; the other tools are separate prototypes, source pipelines, or future ports.

| Tool | Appropriate role | Repository status |
| --- | --- | --- |
| **Babylon.js** | Web-based 3D runtime, rendering, input, and gameplay. | Current browser game in `index.html`. |
| **Blender** | Create and export 3D models and source art for engine projects. | `Blender/generate_assets.py` exports 11 stylized FBX meshes, including station props and three original entities. |
| **Godot 4** | Separate lightweight engine build and gameplay prototyping. | Procedural Jupiter-station prototype with five memory pickups and an Obby Mimic in `Godot/LostSignal/`; not editor-tested here. |
| **Unreal Engine 5.4+** | Separate native 3D target and higher-fidelity rendering. | C++ prototype builds a procedural Jupiter-station level with five memory pickups and a rocket exit; not built here. |
| **Unreal Engine 4.27** | Legacy Unreal target where required. | Not included; requires its own compatibility port. |
| **Unity** | Separate C# target for Unity-specific platforms and tooling. | Not implemented as a runnable port. |
| **Luau / Roblox Studio** | Roblox-only scripts for a distinct Roblox experience. | No Roblox place or Luau port is included. |

Open [`Godot/LostSignal/project.godot`](Godot/LostSignal/project.godot) with Godot 4 to inspect the separate mimic prototype. Open [`Unreal/LostSignal/LostSignal.uproject`](Unreal/LostSignal/LostSignal.uproject) with Unreal Engine 5.4+ to inspect the native prototype. To generate the Unreal FBX assets, run with Blender 4.x:

```bash
blender --background --python Blender/generate_assets.py
```

The generated assets are written to `Unreal/LostSignal/Content/Generated/`. The Unreal prototype now uses the Jupiter-station setting but does not yet include the browser build's monster AI, five-person restoration sequence, or launch animation. Blender exports original static models for the station, rocket, relay, and three entities; import them into Unreal to use them. These are separate projects, not feature-equivalent ports. Engine editors are not available in this environment, so their builds have not been verified.

## Public web hosting

Cloudflare Pages is prepared as the recommended free host. The build has no third-party package dependencies and outputs only the game, terms, license, and logo to `_site/`. To publish it, sign in at the Cloudflare dashboard, create a Pages project, and connect the public repository `soulzm1stofficial/3DHorror`:

1. Choose **Workers & Pages → Create → Pages → Connect to Git** and authorize the repository.
2. Select **None** for the framework preset, use `npm run build` as the build command, and `_site` as the output directory.
3. Use the project name `jovian-drift-last-stream-soulzmit` if it is available. Cloudflare will provide its free `*.pages.dev` address.

The Cloudflare account authorization must be completed by its owner in Cloudflare's secure sign-in flow; do not share passwords or API tokens. After the first deployment, pushes to `main` will redeploy automatically.

The optional GitHub Pages workflow in `.github/workflows/pages.yml` is also available. Its free project URL would be `https://soulzm1stofficial.github.io/3DHorror/`, but Pages must first be enabled by selecting **GitHub Actions** in the repository's Pages settings. A custom `.io` domain must be registered by its owner and configured separately; this repository does not register one.

## Copyright and collaboration

See [Terms of Service & Copyright](terms.html). The repository keeps its existing [MIT License](LICENSE), which permits reuse of covered code if its required notices are retained; removing those notices may violate the license and could prompt legal enforcement, but lawsuits and outcomes are not automatic. MIT does not grant rights to third-party names, likenesses, trademarks, recordings, media, story, art, or the project's distinctive branding. Payment or in-game attribution alone does not change the existing license or establish ownership of every contribution.

Browser games are downloadable in the browser, so their client code and assets cannot be made technically impossible to copy. The static build publishes `robots.txt` requests asking several AI crawler user agents not to access the site; crawler rules are voluntary and do not prevent copying, repository clones, or unlisted bots. The public GitHub repository exposes its source independently of the website. The MIT License governs code it covers, and these requests do not narrow its permissions.

The project includes a non-binding community request not to use generative AI to reproduce the entire game verbatim; that request does not override the MIT License. Babylon.js is the web runtime. Unreal 5, Unreal 4, Unity, and Godot are separate engine targets, not components that can be stacked into the browser build. This repository has Unreal 5 and Godot prototypes; Unity and Unreal 4 ports are not implemented. CryEngine is a native engine, not a practical browser substitute for this game.

For questions about the project or a proposed GitHub or Roblox collaboration, contact **soulzm1stofficial@gmail.com**. Contact does not itself grant any license or permission.
