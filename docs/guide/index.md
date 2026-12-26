# Scooter JSON Overview

An overview of Scooter JSON, a set of Blueprint nodes for JSON and text files.

**Scooter JSON** is an Unreal Engine plugin with two groups of nodes that work in packaged games as well as in the editor. Build and read JSON, load and save text files, and put the two together for save games, settings, or anything else you want in a file people can read.

## Features

| Category | Description |
| -------- | ----------- |
| [JSON](./blueprint-nodes/json/) | Build, parse, and modify JSON strings. |
| [File IO](./blueprint-nodes/file-io) | Load, save, and append text files in the project's `Saved` or `Content` folders, or the user's Documents folder. |

The nodes live under the **Scooter Utilities** category in the Blueprint node browser. **Right-click** in a graph and search for **json** or **file** to find them. You can also call the same functions from [C++](./cpp/) and [Python](./python).

## Supported Engine Versions

Scooter JSON supports **Unreal Engine 4.27 and 5.4 through 5.9** on Windows, macOS, Linux, and Android.

## Getting Started

<div class="card-grid">
  <a class="card" href="./installing.html">
    <strong>Installing and Enabling</strong>
    <span>Add the plugin to your project.</span>
  </a>
  <a class="card" href="./migrating.html">
    <strong>Moving from Scooter Utilities</strong>
    <span>Keep Blueprints that used these nodes before they moved here.</span>
  </a>
  <a class="card" href="./blueprint-nodes/json/">
    <strong>JSON Nodes</strong>
    <span>Create, parse, and modify JSON.</span>
  </a>
  <a class="card" href="./blueprint-nodes/file-io.html">
    <strong>File IO Nodes</strong>
    <span>Load, save, and append text files.</span>
  </a>
</div>
