# Configuration of Switches
On the main screen one can open the configuration of the switches with the icon ![](../menu_switch.png).

## Basic data
![](switchedit_main_en.png)

### Name
Every switch requires a unique name. If there is no name RailControl chooses a name for you and if the name is not unique it will be prefixed with a number to make it unique.

### Type
RailControl knows different switch types:

left: On the tracklayout this is shown as a left turnout switch. This is not neccessary equal on the real layout.

right: On the tracklayout this is shown as a right turnout switch. This is not neccessary equal on the real layout.

threeway: This type represents two switches at the same position. One of the logical ways is not possible in praxis. Railcontro restricts the usage of this forth logical possibility. The selected address is used for the left switch and the following address is used for the the right switch.

Märklin Double Slip Switch left: In contrary to other manufacturers Märklin Double Slip Switches only have one motor.

Märklin Double Slip Switch right: In contrary to other manufacturers Märklin Double Slip Switches only have one motor.

Double crossing switches with two motors have to be configured as two seperate switches. Important is that the physical switch motor on the left is controled by the switch on the right on the layout of RailControl and vise versa.

### Control
If more than one control is configured by RailControl, the control that controls the switch has to be selected. Otherwise the selection is not shown at all. If there is only one control configured the field is not visible.

### Name in control's database
This field is only visible if the control has its own database of accessories (e.g. ESU ECoS, Märklin CS1) and RailControl has read it. The switch of the control's database can be selected here to link it with this switch.

### Protocol
If the control supports more than one digital protocol, the protocol that is used by the switch has to be selected. If the control only supports one protocol the field is not visible.

### Address
The digital address that is used by the switch has to be entered. Switches with address 0 are purely virtual and can not be controlled on the layout.

### Switching duration (ms)
The accessories have to be turned on and after the effective switching turned off again. New accessories can switch within 100ms. Older and inert accessories require 250ms to switch. Some controls handle the switching time itself, so 0ms can be choosen. Dependent on the accessory type turning off is not needed, especially servo and motordrivers and corresponding decoders do not need it.

### Inverted
If an accessory is connected inverted to the decoder, RailControl can invert them virtually again.

### Z21 Server Address
This field is only visible if the Z21 server is enabled in railcontrol.conf (`z21server = true`). Z21 clients like the Z21 app or the WLANmaus switch the switch with this address. It can differ from the digital address. If 0 is entered, the digital address is used.

## Position
![](switchedit_position_en.png)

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

