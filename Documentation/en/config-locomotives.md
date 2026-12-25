# Configuration of Locomotives
Each locomotive on a railway layout has to be configured correctly to be controled by RailControl.

On the main screen one can open the configuration of the setting with the icon ![](../menu_loco.png). Alternatively at the selected locomotive one can use the icon ![](../menu_settings.png) to get directly to the settings of that locomotive.

## Basics
![](locomotives_basics_en.png)

### Name
The Name of the locomotive.

### Control
If more than one control is configured by RailControl, the control that controls the locomotive has to be selected. Otherwise the selection is not shown at all.

### Name in control's database
This field is only visible if the control has its own database of locomotives (e.g. Märklin CS2/CS3, ESU EcOS) and RailControl has read it. The locomotive of the control's database can be selected here to link it with this locomotive.

### Protocol
If the control supports more than one digital protocol, the protocol that is used by de locomotive has to be selected.

### Address
The digital address that is used by the locomotive has to be entered. Locomotives with address 0 are purely virtual and can not be controlled on the layout.

### Z21 Server Address
This field is only visible if the Z21 server is enabled in railcontrol.conf (`z21server = true`). Z21 clients like the Z21 app or the WLANmaus control the locomotive with this address. It can differ from the digital address. If 0 is entered, the digital address is used.

### Train Length
The length of the train in cm. This is used for the automatic operation to decide if a train can enter a route or a destination track.

### Propulsion
The propulsion of the train. This is used for the automatic operation to decide if a train can enter a route. Possible values are: unknown propulsion, steam, diesel, gas, electric, hydrogen, accu and other propulsion.

### Train type
The type of the train. This is used for the automatic operation to decide if a train can enter a route. Possible values are: unknown train type, international and national high speed train, international and national long distance train, international and national night train, long distance fast local train, fast local train, local train, suburban train, underground, historic train, extra train, passenger train with cargo, long distance cargo train, local cargo train, cargo block train/unit train, tractor cargo train, express cargo train, cargo train with passenger, rescue train, construction train, empty train, locomotive train, cleaning train and other train type.

### Image
An image of the locomotive can be uploaded here. It is shown in the control area of the locomotive. RailControl scales the image with ImageMagick. If ImageMagick is not installed, the image is saved unscaled.

## Functions
![](locomotives_functions_en.png)

Depending on the decoder up to 32 functions can be assigned to a locomotive. The counting always starts at zero.

### Type
RailControl knows the following function types: Deactivated, permanent function and moment function.

A deactivated function is not used and not shown.

The permanent function can be turned on with one click and can be turned off again with a second click. For lights, running noise, shunting mode and other actions with a long duration this should be selected.

The moment function is active while pressing the mouse only. This can be used for short actions like horns, uncoupling, voice announcements or a crane controls.

### Symbol
RailControl offers to select one of many symbols on the button.

## Automode
![](locomotives_automode_en.png)

### Push-Pull train
A push-pull train can run in both directions. In automode RailControl can change the running direction of a push-pull train. If push-pull train is not selected, RailControl will only try to continue the journey of the train in the same running direction.

### Maximum speed
The maximum speed of the train can be entered here. This is important for manual operation. The setting here does not have an effect if the speed is set at the control.

### Travel speed
This speed is used by RailControl for normal operation in automode.

### Reduced speed
The reduced speed is used by RailControl in automode if the first feedback of the route is reached.

### Creeping speed
The creeping speed is used by RailControl in automode if the second feedback of the route is reached.

