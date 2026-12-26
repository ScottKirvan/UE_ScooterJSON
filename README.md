# UE_ScooterJSON [![starline](https://raw.githubusercontent.com/ScottKirvan/UE_ScooterJSON/refs/heads/starlines/ScottKirvan/UE_ScooterJSON/starline.svg)](https://github.com/qoomon/starlines)
<div align="center">

  <img src="assets/media/logo.jpg" alt="logo" width="200" height="auto" />
    <h1><a href="https://github.com/ScottKirvan/UE_ScooterJSON">ScottKirvan/UE_ScooterJSON</a></h1>
  <h3>JSON and text files in Unreal Engine Blueprints</h3>
  
  
<!-- Badges -->
<p>
  <a href="https://github.com/ScottKirvan/UE_ScooterJSON/graphs/contributors">
    <img src="https://img.shields.io/github/contributors/ScottKirvan/UE_ScooterJSON" alt="contributors" />
  </a>
  <a href="">
    <img src="https://img.shields.io/github/last-commit/ScottKirvan/UE_ScooterJSON" alt="last update" />
  </a>
  <a href="https://github.com/ScottKirvan/UE_ScooterJSON/network/members">
    <img src="https://img.shields.io/github/forks/ScottKirvan/UE_ScooterJSON" alt="forks" />
  </a>
  <a href="https://github.com/ScottKirvan/UE_ScooterJSON/stargazers">
    <img src="https://img.shields.io/github/stars/ScottKirvan/UE_ScooterJSON" alt="stars" />
  </a>
  <a href="https://github.com/ScottKirvan/UE_ScooterJSON/issues/">
    <img src="https://img.shields.io/github/issues/ScottKirvan/UE_ScooterJSON" alt="open issues" />
  </a>
  <a href="https://github.com/ScottKirvan/UE_ScooterJSON/blob/main/LICENSE.md">
    <img src="https://img.shields.io/github/license/ScottKirvan/UE_ScooterJSON.svg" alt="license" />
  </a>
  <a href="https://discord.gg/TN6XJSNK5Y">
    <!--<img src="https://img.shields.io/discord/704680098577514527?style=flat-square&label=%F0%9F%92%AC%20discord&color=00ACD7">-->
    <img src="https://img.shields.io/discord/1052011377415438346?style=flat-square&label=discord&color=00ACD7">
  </a>
</p>
   
<h4>
    <a href="https://github.com/ScottKirvan/UE_ScooterJSON/blob/main/docs/guide/index.md">Documentation</a>
  <span> · </span>
    <a href="https://github.com/ScottKirvan/UE_ScooterJSON/issues/new?template=bug_report.md">Report Bug</a>
  <span> · </span>
    <a href="https://github.com/ScottKirvan/UE_ScooterJSON/issues/new?template=feature_request.md">Request Feature</a>
  </h4>
</div>

**Scooter JSON** is an Unreal Engine plugin with Blueprint nodes for building and parsing JSON and for loading, saving, and appending text files. The nodes work in the editor and in packaged games, and you can call the same functions from C++ and Python.

These nodes used to be part of [ScooterUtils](https://github.com/ScottKirvan/ScooterUtils). Blueprints saved with them keep working once this plugin is enabled; see [Moving from Scooter Utilities](docs/guide/migrating.md).

If you're looking for information on how to *use* the plugin, see the [User Guide](docs/guide/index.md).

## Key Features

**Automated Release Management**: The `release.yml` workflow uses [Release-Please](https://github.com/googleapis/release-please) for automated versioning and CHANGELOG updates driven by [Conventional Commits](https://www.conventionalcommits.org/). AI-generated release notes (via Gemini) and Discord notifications are wired in. See [CONTRIBUTING.md](CONTRIBUTING.md) for commit conventions.

**VitePress Documentation Site**: The `docs/` folder contains the user guide, a [VitePress](https://vitepress.dev/) site that deploys to GitHub Pages via the `docs.yml` workflow. Enable Pages in your repo settings (source: GitHub Actions) to publish it.

**Pre-release Staging**: The `pre-release-staging.yml` workflow lets you generate and review AI-drafted release notes on a staging branch before the release goes out.

**.gitignore Templates**: The `.github/gitignore-templates/` folder contains ready-to-use `.gitignore` files for Unreal Engine, Unity, Python, Node.js, C++, and general development. See the [templates README](.github/gitignore-templates/) for usage.

**AI Agent Context (optional)**: The included `CLAUDE.md` gives AI coding agents (e.g. [Claude Code](https://claude.ai/code)) the project's engineering standards — branching conventions, commit discipline, test-driven development, verification discipline, and a no-shortcuts ethos.

## Repo Layout

```
UE_ScooterJSON/
├── .github/
│   ├── gitignore-templates/    # Ready-to-use .gitignore files (Unreal, Unity, Python, Node, C++)
│   ├── release-please/         # Release-Please configuration and version manifest
│   └── workflows/              # GitHub Actions workflows (see Key Features above)
├── assets/
│   └── media/                  # Images and logos
├── Config/                     # Core Redirects from the old ScooterUtils paths
├── docs/                       # VitePress documentation site
├── notes/                      # CHANGELOG, VERSION, TODO
├── Source/
│   └── ScooterJSON/            # Runtime module: the nodes and their automation tests
├── CLAUDE.md                   # AI agent context (optional)
├── CODE_OF_CONDUCT.md
├── CONTRIBUTING.md
├── LICENSE.md
├── README.md
└── ScooterJSON.uplugin         # Plugin descriptor
```

> **Note:** Issue templates, PR templates, and funding config live in the org-level [`ScottKirvan/.github`](https://github.com/ScottKirvan/.github) repo and apply here automatically via GitHub's community health file fallback.

Features
--------
- **JSON nodes** that create, parse, merge, and format JSON stored in plain strings
- **File IO nodes** that load, save, and append text files in the project's `Saved` or `Content` folder, or the user's Documents folder

Installation
------------
Supported Unreal Engine versions: **4.27 and 5.4–5.9**, on Windows, macOS, Linux, and Android.

1. Create a new Unreal C++ project, or open an existing one.
2. Create a `Plugins` folder in your project directory.
3. Clone the repository (or download and unzip it) into your `Plugins` folder.
4. Launch Unreal; you should be prompted to build the plugin.

See [Installing and Enabling](docs/guide/installing.md) for more.

Usage
-----
Find the nodes under the **Scooter Utilities** category in the Blueprint node browser. **Right-click** in a graph and search for **json** or **file**.

From C++, add `ScooterJSON` to your module's dependencies and include `JSONBlueprintLibrary.h` or `FileIO.h`. See the [C++ Reference](docs/guide/cpp/index.md).

Contributions / Contact
-----------------------
- Please [file an issue](https://github.com/ScottKirvan/UE_ScooterJSON/issues/new), or [grab a fork](https://github.com/ScottKirvan/UE_ScooterJSON/fork), hack away, and submit a [pull request](https://github.com/ScottKirvan/UE_ScooterJSON/pulls).
- Contact me at [linkedin.com/in/scottkirvan/](https://www.linkedin.com/in/scottkirvan/)
- You can also contact me at my [discord](https://discord.gg/TN6XJSNK5Y) server, I'm cptvideo.

Credits
-------
**[UE_ScooterJSON](https://github.com/ScottKirvan/UE_ScooterJSON)** — Copyright (c) 2025 [Scott Kirvan](https://github.com/ScottKirvan). [MIT License](LICENSE.md).

Project Link:  [UE_ScooterJSON](https://github.com/ScottKirvan/UE_ScooterJSON)  
[CHANGELOG](notes/CHANGELOG.md)  
[TODO](notes/TODO.md)
