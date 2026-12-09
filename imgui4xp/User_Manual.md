# Building In-Product Help (IPH) for Your X-Plane Plugin

Welcome! You are reading **`imgui4xp/User_Manual.md`** -- rendered live inside X-Plane by **`ImgDocWindow`** (`ImgWindow v2.6.0` + `ImGee v1.6.0`).

Instead of forcing pilots to alt-tab out to a browser or hunt through a zip folder for a PDF, you can ship a real, searchable, zoomable user manual **right inside your plugin**. This file is a working template: copy the `ImgDocWindow` wiring from `imgui4xp`, replace the contents of `User_Manual.md` with your own documentation, and you have turnkey **In-Product Help (IPH)** in minutes.

> [!TIP]
> **Tell your users to RTFM -- right inside the sim!** When the manual is one click away in your plugin's menu (or bound to a custom X-Plane command), people actually read it instead of guessing how a control works.

---

## Quick Start: Replace This File With Your Own

1. Place your Markdown manual at `Resources/plugins/<your_plugin>/User_Manual.md`.
2. Call `doc->LoadMarkdownFile("User_Manual.md")` on an `ImgDocWindow` instance. `ImgDocWindow` automatically resolves the path relative to your plugin folder and sets the image base directory to the same folder.
3. Register a custom X-Plane command (like `imgui4xp/toggle_user_manual`) and attach it to your Plugins menu so users can open or bind the manual to a hotkey.

> [!NOTE]
> **Live Disk Hot-Reload:** While writing your manual, keep this window open in X-Plane and edit `User_Manual.md` in your favorite editor. Every time you save the file, `ImgDocWindow` detects the updated file timestamp and refreshes the rendered page automatically!

Use the toolbar at the top of this window to try out the built-in viewer features:
* **TOC Jump Menu:** Jump straight to any `#` or `##` heading in the document.
* **Find in Doc:** Click the search field (or search icon) to highlight and step through matches live.
* **Zoom & Fit:** Roll the mouse wheel over the zoom slider or click `+` / `-` / `Fit` to scale the manual cleanly.
* **Themes & Transparency:** Switch palettes or toggle between a solid opaque backdrop and a translucent Glass HUD.

---

## Callouts & Alerts

ImGee supports GitHub-style alert callouts out of the box. Just start a blockquote with `> [!NOTE]`, `> [!TIP]`, `> [!IMPORTANT]`, `> [!WARNING]`, or `> [!CAUTION]`:

> [!IMPORTANT]
> **Keep your docs next to your binary.** Put `User_Manual.md` and any screenshots inside your plugin's folder so they travel together in zip bundles and SkunkCrafts Updater packages.

> [!WARNING]
> **Don't hardcode absolute paths.** Always pass relative paths like `"User_Manual.md"` or `"images/panel.png"` so your manual works on macOS, Windows, and Linux regardless of where X-Plane is installed.

> [!CAUTION]
> **Always provide a fallback string.** Call `SetFallbackMarkdown(...)` on your `ImgDocWindow` so if a user accidentally deletes `User_Manual.md`, your help window still opens cleanly with a helpful message instead of a blank screen.

---

## Floated Screenshots & Click-to-Zoom Lightbox

<img src="imgui_demo.jpg" width="240" float="right" alt="Sample floated screenshot -- click to open the full-resolution zoomable Lightbox!" />

Screenshots make plugin manuals ten times clearer. Drop any `.png` or `.jpg` next to `User_Manual.md` (or in an `images/` subfolder) and embed it with standard HTML `<img>` attributes like `width="240"` and `float="right"` (or `float="left"`).

Text wraps cleanly around floated images, and **clicking any image opens ImGee's built-in Lightbox** -- complete with mouse-wheel zoom, click-and-drag panning, and a caption plate! Go ahead and click the image on the right to try the Lightbox right now.

```html
<img src="imgui_demo.jpg" width="240" float="right"
     alt="Click to open the full-resolution zoomable Lightbox!" />
```

---

## Inline Badges, Pills, Keycaps & Backdrop Cards

ImGee extends standard Markdown with tactile inline elements that match the rest of your plugin UI:

* **Status Pills & Version Badges:** <pill color=#2ecc71>ONLINE</pill>  <pill color=#f39c12>STANDBY</pill>  <pill color=#e74c3c>FAULT</pill>  <badge>ImgWindow v2.6.0</badge>  <badge blue>ImGee v1.6.0</badge>
* **Keyboard Shortcuts & Mixed Icon Keycaps:** Press <key>Ctrl</key>+<key>Shift</key>+<key>H</key> or <key white black>Shift+:up-arrow:</key> / <key white black>Alt+:down-arrow:</key> to step values.
* **Inline Color & Emphasis:** Highlight critical values like <style green>**+1200 fpm**</style> or <style orange>`121.500 MHz`</style> without breaking paragraph flow.

You can also wrap **entire multi-line blocks** (headings, lists, or tables) inside a `<backdrop>` card for visual callout panels:

<backdrop color=#1e2b3a>
**Multi-Line Backdrop Card Example**

* Works across multiple paragraphs, bullet lists, and inline badges like <pill color=#3498db>INFO</pill>.
* Inherits theme contrast cleanly in both dark and light themes.
* Great for "Quick Reference" cheat sheets inside a user manual!
</backdrop>

---

## Interactive Tables & Live-Preview Code Blocks

Standard GitHub Flavored Markdown tables automatically get **click-to-sort columns** and **draggable column dividers** -- try clicking any column header below:

| Feature | How Users Trigger It | Built Into `ImgDocWindow` |
| :--- | :--- | :---: |
| **Table of Contents** | Top-bar section dropdown | <pill color=#2ecc71>YES</pill> |
| **Find in Document** | Search box in toolbar | <pill color=#2ecc71>YES</pill> |
| **Image Lightbox** | Click any embedded image | <pill color=#2ecc71>YES</pill> |
| **Live Hot-Reload** | Save `User_Manual.md` on disk | <pill color=#2ecc71>YES</pill> |
| **Saved Preferences** | `Output/preferences/imgui4xp_prefs.cfg` | <badge blue>Starter Code</badge> |

Fenced `markdown` / `md` code blocks render in **live Preview mode by default** (click **Raw / Preview** in the top-right corner of the card to inspect the raw Markdown source!):

```markdown
**Live Preview Card:** <pill color=#2ecc71>READY</pill>
* Click **Raw** in the corner to see the exact Markdown that produced this box.
* Click **Copy** to copy the raw Markdown straight to your clipboard!
```

And here is all the C++ it takes to wire up an `ImgDocWindow` in your own plugin:

```cpp
auto doc = std::make_shared<ImgDocWindow>("My Plugin User Manual", 740, 620);
doc->SetFallbackMarkdown("# User Manual\n`User_Manual.md` was not found in the plugin folder.");
doc->LoadMarkdownFile("User_Manual.md");
doc->SetVisible(true);
```

---

## Modern Transparent Windows & Saved Preferences

Notice how this window (and the `ImGee Showcase Window`) uses `xplm_WindowDecorationSelfDecoratedResizable` rather than X-Plane's legacy beveled round-rectangle window:

* **Zero Window Recreation:** Toggling **Glass** switches in place between a 100% opaque neutral backdrop (**Saturation**) and live translucent Glass HUD (**Opacity**) -- no window destroy/recreate, no lost scroll position, and no lost edits!
* **Clean Close Handling:** Clicking the top-left `[X]` close button calls `SetVisible(false)` directly, keeping your plugin state and menu checkmarks in sync cleanly.
* **Saved Preferences Pattern:** Look at `LoadUserManualPrefs()` and `SaveUserManualPrefs()` in `src/imgui4xp.cpp` to see how `imgui4xp` saves this window's geometry (sanitized onto your monitor via `WindowGeometry::Sanitize`), zoom level, theme, transparent toggle, and opacity to `Output/preferences/imgui4xp_prefs.cfg` whenever you close the window or disable the plugin!

> [!TIP]
> **Want to explore every single ImGee widget?** Open the **ImGee Showcase Window** from `Plugins -> imgui4xp` for copy-pasteable C++ examples, or bind the command `imgui4xp/imgee/toggle_demo_window` to open ImGee's built-in 8-tab interactive test suite!
