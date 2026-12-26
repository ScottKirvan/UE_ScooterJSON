# Moving from Scooter Utilities

How to keep Blueprints and C++ code working now that the JSON and File IO nodes are in their own plugin.

The nodes used to be part of [Scooter Utilities](https://github.com/ScottKirvan/ScooterUtils). They work exactly as they did there, with the same names and pins. In the Blueprint node browser, they're now under **Scooter JSON** instead of **Scooter Utilities**.

## Updating Blueprints

1. Update Scooter Utilities to a version that no longer includes these nodes, or remove it if you don't need the rest of it.

2. Install Scooter JSON. See [Installing and Enabling](./installing).

3. In the **Main Menu**, go to **Edit** > **Plugins**, make sure **Scooter JSON** is enabled, then restart the editor if prompted.

4. Open your project. The nodes load with their connections intact. Each Blueprint records the new location the next time you save it.

> [!WARNING]
> Don't use Scooter JSON with an older Scooter Utilities that still includes these nodes. Both contain the same classes, and building them together from source fails with **Two headers with the same name is not allowed**.

## If Scooter JSON Isn't Enabled

Blueprints that use the nodes don't compile, and report errors like **Could not find a function named "AddField"**. Enable Scooter JSON and reopen the project, and they work again.

> [!WARNING]
> Don't save those Blueprints until Scooter JSON is enabled. Saving permanently turns variables, function parameters, and **Switch** nodes that use the plugin's enums into plain bytes, and you have to set their types again by hand.

## Updating C++ Code

Add `ScooterJSON` to the dependencies in your module's `.Build.cs` file. The headers and the class and function names are the same. See the [C++ Reference](./cpp/).
