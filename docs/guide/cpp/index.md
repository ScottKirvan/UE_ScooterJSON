# C++ Reference

Call the Scooter JSON nodes from your own C++ code.

Every node is a static function on a Blueprint function library class in the `ScooterJSON` runtime module.

## Setting Up Your Module

1. Make sure the plugin is installed and enabled in your project. See [Installing and Enabling](../installing).

2. In your module's `.Build.cs` file, add `ScooterJSON` to your dependencies:

   ```csharp
   PrivateDependencyModuleNames.AddRange(new string[] { "ScooterJSON" });
   ```

   Use `PublicDependencyModuleNames` instead if your module's public headers include Scooter JSON headers.

3. If your code lives in another plugin, list Scooter JSON as a dependency in that plugin's `.uplugin` file:

   ```json
   "Plugins": [
     { "Name": "ScooterJSON", "Enabled": true }
   ]
   ```

4. Include the header for the class you want to call, then call its static functions. You never need to create an instance.

## Headers and Classes

| Header | Class | Description |
| ------ | ----- | ----------- |
| `JSONBlueprintLibrary.h` | `UJSONBlueprintLibrary` | String-based JSON creation and parsing. See [JSON](./json). |
| `FileIO.h` | `UFileIO` | Load, save, and append text files. See [File IO](./file-io). |
