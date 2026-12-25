# Configuration of Accessories
On the main screen one can open the configuration of the accessories with the icon ![](../menu_accessory.png).

## Basic data
![](accessoryedit_main_en.png)

### Name
Every accessory requires a unique name. If there is no name RailControl chooses a name for you and if the name is not unique it will be prefixed with a number to make it unique.

### Type
The type defines the symbol that is shown on the track diagram. It has no influence on the switching behaviour:

default: A square.

straight: A square on a straight track.

turn: A square on a curved track.

decoupler: A decoupler on a straight track.

light: A lamp.

light in house: A house with a lamp.

street light: A street light.

diamond: A square standing on its tip.

diamond straight: A square standing on its tip on a straight track.

diamond turn: A square standing on its tip on a turned track.

triangle straight: An equilateral triangle on a straight track.

### Connection
on-on: Each decoder has a red and a green port. While clicking on the accessory, one or the other of the ports is activated and deactivated again after the duration.

on push: While clicking on the accessory, the selected port is activated and while releasing the mouse button the port is deactivated again.

on-off: While clicking on the accessory, the selected port is activated and while clicking the second time it is deactivated again. Some controls and some decoders can not handle this mode, especially Z21, EcOS and DCC-EX.

For on push and on-off the port (red or green) has to be selected next to the address.
 
### Control
If more than one control is configured by RailControl, the control that controls the accessory has to be selected. Otherwise the selection is not shown at all. If there is only one control configured the field is not visible.

### Name in control's database
This field is only visible if the control has its own database of accessories (e.g. ESU ECoS, Märklin CS1) and RailControl has read it. The accessory of the control's database can be selected here to link it with this accessory.

### Protocol
If the control supports more than one digital protocol, the protocol that is used by the accessory has to be selected. If the control only supports one protocol the field is not visible.

### Address
The digital address that is used by the accessory has to be entered. Accessories with address 0 are purely virtual and can not be controlled on the layout.
 
### Duration (ms)
The accessories have to be turned on and after the effective switching turned off again. New accessories can switch within 100ms. Older and inert accessories require 250ms to switch. Some controls handle the switching time itself, so 0ms can be choosen. Dependent on the accessory type turning off is not needed, especially servo and motordrivers and corresponding decoders do not need it.

### Inverted
If an accessory is connected inverted to the decoder, RailControl can invert them virtually again.

### Z21 Server Address
This field is only visible if the Z21 server is enabled in railcontrol.conf (`z21server = true`). Z21 clients like the Z21 app or the WLANmaus switch the accessory with this address. It can differ from the digital address. If 0 is entered, the digital address is used.

## Position
![](accessoryedit_position_en.png)

### Position X
The position of the element in squares from the left of the track diagram. Counting starts at zero. If an element is bigger then one square the square at the top left is relevant for the counting.

### Position Y
The position of the element in squares from the top of the track diagram. Counting starts at zero. If an element is bigger then one square the square at the top left is relevant for the counting.

Elements can be moved in the layout by dragging them with the mouse while the Ctrl key (Cmd on macOS) is pressed. Ctrl+click selects or unselects an element. Dragging with the Ctrl key pressed on an empty area of the layout draws a rectangle; all elements whose center lies inside it are added to the selection. If a selected element is dragged, all selected elements are moved together. If one of the elements would overlap another element, nothing is moved. Esc or a click on an empty area of the layout clears the selection.

### Layer
The layer the element should be visible on.

### Rotation
The elements can be rotated in steps of 90 degrees.

Elements can be rotated in the layout by clicking on them while the Shift key is pressed.

