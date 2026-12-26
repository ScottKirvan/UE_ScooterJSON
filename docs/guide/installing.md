# Installing and Enabling Scooter JSON

How to add Scooter JSON to your Unreal Engine project.

## Installing a Release

Each release has a Windows build for every supported engine version, which also works in Blueprint-only projects.

1. Download the `.zip` file for your engine version from the [latest release](https://github.com/ScottKirvan/UE_ScooterJSON/releases/latest), for example `ScooterJSON-UE5.8-Win64.zip`.

2. Create a `Plugins/ScooterJSON` folder in your project directory, and unzip the file into it.

3. Open the project.

## Installing from Source

1. Open an existing Unreal C++ project, or create a new one.

2. Create a `Plugins` folder in your project directory if there isn't one.

3. Clone [ScottKirvan/UE_ScooterJSON](https://github.com/ScottKirvan/UE_ScooterJSON) into the `Plugins` folder, or download and unzip it there.

4. Open the project. Unreal asks to build the plugin; click **Yes**.

Once it's built, you can copy the plugin folder to the `Plugins` folder of a Blueprint-only project that uses the same engine version.

> [!WARNING]
> If you also use Scooter Utilities, update it first. Older versions include the same nodes, and the two conflict. See [Moving from Scooter Utilities](./migrating).

## Enabling the Plugin

A plugin in your project's `Plugins` folder is enabled automatically. If you installed it in the engine instead, enable it for each project:

1. In the **Main Menu**, go to **Edit** > **Plugins**.

2. Search for **Scooter JSON**, then enable the checkbox next to it.

3. Click **Restart Now** when prompted to restart the editor.
