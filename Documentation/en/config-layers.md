# Configuration of Layers
On the main screen one can open the configuration of the layers with the icon ![](../menu_layer.png). There one can add, configure and delete several layers, which then can be selected in the layout.

On the right half of the screen it is possible to configure and display the layout of the model railway. Therefore one can add, configure and operate tracks, switches, signals and feedbacks. For larger layouts it is possible to add and select more than one layer.

With a right mouse click on an empty area on the layout one can add additional elements at this place:

![](config_layers_en.png)

## Moving and rotating elements
Elements can be moved and rotated directly in the layout with the mouse:

| Action | Result |
|---|---|
| Shift + click | Rotates the element by 90 degrees. |
| Ctrl + click (Cmd + click on macOS) | Selects the element or removes it from the selection. Selected elements are marked with a dashed frame. |
| Ctrl + drag (Cmd + drag on macOS) | Moves the element. If the element is selected, all selected elements are moved together. |
| Ctrl + drag on an empty area (Cmd + drag on macOS) | Draws a selection rectangle. All elements whose center lies inside the rectangle are added to the selection. |
| Ctrl + Shift + click (Cmd + Shift + click on macOS) | Changes a track to the next type. |
| Ctrl + Alt + Shift + click (Cmd + Option + Shift + click on macOS) | Changes a track to the previous type. Some operating systems use Alt + click for other purposes; in this case use Ctrl + Shift + click several times. |
| Esc | Cancels a running move or selection rectangle. Otherwise it clears the selection. |
| Click on an empty area | Clears the selection. |

Without the Ctrl key elements cannot be moved, so a normal click only operates the element.

When moving several elements, all new positions are checked first. If one of the elements would overlap an element which is not moved or would leave the layout, nothing is moved and an error message is shown.

Elements can only be moved on normal layers, not on the feedback layers.

When the type of a track is changed and the new type does not fit at the current position, the following type is used. Turns and one sided tunnels get the length 1, crossings get the length 2. All other types keep the current length.

