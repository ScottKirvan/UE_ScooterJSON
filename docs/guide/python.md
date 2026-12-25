# Python Scripting

Call the Scooter JSON nodes from Unreal Editor Python scripts.

Every Scooter JSON node is also available in the editor's Python environment through the `unreal` module.

## Enabling Python

1. In the **Main Menu**, go to **Edit** > **Plugins**.

2. Enable **Python Editor Script Plugin**, then restart the editor.

3. Open the Python console: in the **Output Log**, switch the command box from **Cmd** to **Python**.

> [!NOTE]
> Editor Python runs only in the editor, not in packaged games.

## Name Mapping

Unreal converts the C++ names automatically:

* **Classes** drop their `U` prefix: `UJSONBlueprintLibrary` becomes `unreal.JSONBlueprintLibrary`.
* **Enums** drop their `E` prefix, and their values become upper snake case: `EFileLocation::ProjectSaved` becomes `unreal.FileLocation.PROJECT_SAVED`.
* **Functions and parameters** become snake case: `GetStringField` becomes `get_string_field`.
* **Output pins** come back as a tuple, after the return value if there is one.

| Blueprint category | Python class |
| ------------------ | ------------ |
| [JSON](./blueprint-nodes/json/) | `unreal.JSONBlueprintLibrary` |
| [File IO](./blueprint-nodes/file-io) | `unreal.FileIO` |

> [!TIP]
> Run `help(unreal.JSONBlueprintLibrary)` in the Python console to list every function and its exact signature.

## Examples

Build some JSON and save it to the project's `Saved` folder:

```python
import unreal

json = unreal.JSONBlueprintLibrary.add_field(unreal.JSONFieldType.STRING, "", "name", "Bob")
json = unreal.JSONBlueprintLibrary.add_field(unreal.JSONFieldType.NUMBER, json, "health", "100")

ok, path = unreal.FileIO.save_text_to_file(unreal.FileLocation.PROJECT_SAVED, "Scripts/player.json", json)
unreal.log(f"Saved: {ok} -> {path}")
```

Read it back and pull out a value:

```python
ok, text, path = unreal.FileIO.load_file_to_string(unreal.FileLocation.PROJECT_SAVED, "Scripts/player.json")
found, name = unreal.JSONBlueprintLibrary.get_string_field(text, "name")
```
