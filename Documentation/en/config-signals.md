# Configuration of Signals
On the main screen one can open the configuration of the signals with the icon ![](../menu_signal.png).

## Basic data
![](signaledit_main_en.png)

### Name
Every signal requires a unique name. If there is no name RailControl chooses a name for you and if the name is not unique it will be prefixed with a number to make it unique.

### Orientation
Obsolete. Is only shown if this signal is configured as start or target in a route. Will be removed in future versions.

Please replace this signal in the route by a track and associate this signal to this track (if needed).

### Type
RailControl knows the following signal types:

Simple left: It is a simple signal that only has the two aspects "stop" and "clear". It is located on the left side of the track.

Simple right: It is a simple signal that only has the two aspects "stop" and "clear". It is located on the right side of the track.

Swiss dwarf: The dwarf signal from Switzerland has the aspects "stop", "clear" and "caution". See also: [Swiss railway signaling](https://en.wikipedia.org/wiki/Swiss_railway_signalling).

Swiss L main: The main L signal from Switzerland has the aspects "stop", "clear", "40 km/h", "60 km/h", "90 km/h" and "short clear". See also: [Swiss railway signaling](https://en.wikipedia.org/wiki/Swiss_railway_signalling).

Swiss L distant: The distant L signal from Switzerland announces the aspect of the following main signal. It has the aspects "stop expected", "clear expected", "40 km/h expected", "60 km/h expected" and "90 km/h expected".

Swiss N main: The main N signal from Switzerland has the aspects "stop", "clear" and the speeds from "40 km/h" to "120 km/h" in steps of 10 km/h. Additionally it announces the aspect of the following signal with the aspects "stop expected" and "40 km/h expected" to "120 km/h expected".

German Ks: The Ks signal from Germany has the aspects "stop", "clear", "stop expected", "shunting", "caution Zs 7" and "dark".

German H/V main: The H/V main signal from Germany has the aspects "stop", "clear", "slow" and "shunting".

German block: The block signal from Germany only has the two aspects "stop" and "clear".

### Length
Obsolete. Is only shown if this signal is configured as start or target in a route. Will be removed in future versions.

Please replace this signal in the route by a track and associate this signal to this track (if needed).

### Control
If more than one control is configured by RailControl, the control that controls the switch has to be selected. Otherwise the selection is not shown at all. If there is only one control configured the field is not visible.

### Name in control's database
This field is only visible if the control has its own database of accessories (e.g. ESU ECoS, Märklin CS1) and RailControl has read it. The signal of the control's database can be selected here to link it with this signal.

### Protocol
If the control supports more than one digital protocol, the protocol that is used by de signal has to be selected. If the control only supports one protocol the field is not visible.

### Baseaddress
The digital address that is used by the signal has to be entered. Under "Addresses" the address can be chosen for each aspect. The baseaddress entered here is the lowest possible address that can be chosen. Signals with baseaddress 0 are purely virtual and can not be controlled on the layout.

### Switching duration (ms)
The accessories have to be turned on and after the effective switching turned off again. New accessories can switch within 100ms. Older and inert accessories require 250ms to switch. Some controls handle the switching time itself, so 0ms can be chosen. Dependent on the signal type turning off is not needed, especially servo and motordrivers and corresponding decoders do not need it.

### Inverted
If a signal is connected inverted to the decoder, RailControl can invert this virtually again.

### Z21 Server Address
This field is only visible if the Z21 server is enabled in railcontrol.conf (`z21server = true`). Z21 clients like the Z21 app or the WLANmaus switch the signal with this address. It can differ from the baseaddress. If 0 is entered, the baseaddress is used.

## Addresses
![](signaledit_addresses_en.png)

Dependent of the signal type chosen in "Basic data" the possible aspects of the signals will be shown here. For each aspect an address can be chosen, based on the baseaddress in "Basic data". The default is to use ascending addresses starting with the baseaddress.

## Position
![](signaledit_position_en.png)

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

## Feedbacks
Obsolete. Is only shown if there is already a feedback configured. Will be removed in future versions.

Please replace this signal in the route by a track and associate this signal to this track. Then remove all configured feedbacks here.

## Automode
Obsolete. Is only shown if this Signal is configured as start or target in a route. Will be removed in future versions.

Please replace this signal in the route by a track and associate this signal to this track.

