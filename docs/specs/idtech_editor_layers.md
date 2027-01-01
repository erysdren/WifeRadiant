# idTech Level Editor Layers Specification

**NOTE:** This document is a draft.

This spec defines a standard for "layers" in an idTech level editor tool.

"Layers" constitute a way for the level designer to categorize and hide
chunks of the level they are working on. Layers should support the following
general metadata:

- Name
- Color
- Parent
- Visibility
- Editability

Further metadata may be implemented by the editor using this spec.

## New Entities

None.

## Modifications to Existing Entities

### func_group

New keys:

| Name                | Required? | Default Value | Possible Values                               | Printable Name   | Description                                                                             |
|---------------------|-----------|---------------|-----------------------------------------------|------------------|-----------------------------------------------------------------------------------------|
| `_layer_type`       | ✅        | `layer`       | An ASCII string identifier.                   | Layer Type       | Layer type. May be used as a sentinel to identify this entity as a layer container.     |
| `_layer_id`         | ✅        | `0`           | An integer value greater than or equal to 0.  | Layer ID         | ID value to match other entities to this layer.                                         |
| `_layer_parent`     | ✅        | `-1`          | An integer value greater than or equal to -1. | Layer Parent     | ID value of the parent layer. A value of -1 indicates no parent.                        |
| `_layer_name`       | ❌        |               | An ASCII string identifier.                   | Layer Name       | Name of this layer which can be set and modified by the user.                           |
| `_layer_color`      | ❌        | `1 1 1`       | A normalized RGB color value.                 | Layer Color      | Color of this layer which can be set and modified by the user.                          |
| `_layer_locked`     | ❌        | `0`           | A boolean value of either `0` or `1`.         | Layer Locked     | Boolean value indicating whether or not this layer can be edited by the user.           |
| `_layer_visible`    | ❌        | `1`           | A boolean value of either `0` or `1`.         | Layer Visible    | Boolean value indicating whether or not this layer can be seen by the user.             |
| `_layer_export`     | ❌        | `1`           | A boolean value of either `0` or `1`.         | Layer Exportable | Boolean value indicating whether or not this layer can be exported to the map compiler. |
| `_layer_sort_index` | ❌        | `0`           | An integer value greater than or equal to 0.  | Layer Sort Index | GUI sorting index of this layer, relative to parent layer hierarchy.                    |
