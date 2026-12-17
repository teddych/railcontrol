# Configuration of Multiple Units
RailControl supports multiple units. It is required that all locomotives in a multiple unit have the same speed at the same level. Also all locomotives shall know the absolute driving direction. Märklin Motorola 1 does not support absolute driving direction.

On the main screen one can open the configuration of the multiple units with the icon ![](../menu_multipleunit.png). Alternatively at the selected multiple unit one can use the icon ![](../menu_settings.png) to get directly to the settings of that multiple unit.

## Basics
![](multipleunits_basics_en.png)

### Name
The name of the multiple unit is a unique identification. The same name can be used only once.

### Control
"Independent of control" means that RailControl itself controls the multiple unit and forwards all commands to the locomotives. Additionally the controls that support multiple units (e.g. Märklin CS2/CS3) are shown. If no configured control supports multiple units, "Independent of control" is the only option.

### Import from control
If the control has its own database of multiple units (e.g. Märklin CS2/CS3) and RailControl has read it, the multiple units that are not linked yet are shown in the list of multiple units with the button "Import". The name, the functions and the locomotives of the multiple unit are imported. The locomotives of the multiple unit have to be imported first; locomotives that do not exist in RailControl are not added.

### Z21 Server Address
This field is only visible if the Z21 server is enabled in railcontrol.conf (`z21server = true`). Z21 clients like the Z21 app or the WLANmaus control the multiple unit with this address. A multiple unit has no digital address of its own. If 0 is entered, the internal default address 3 is used. Therefore an address should be entered that is not used by any locomotive.

### Train Length
The length of the train in cm. This is used for the automatic operation to decide if a train can enter a route or a destination track.

### Train type
The type of the train. This is used for the automatic operation to decide if a train can enter a route. The possible values are the same as for locomotives.

## Functions
![](multipleunits_functions_en.png)

Depending on the decoders of the locomotives up to 32 functions can be assigned to a locomotive. The counting always starts at zero. The used functions are forwarded to all locomotives of the multiple unit.

### Type
RailControl knows the following function types: Deactivated, permanent function and moment function.

A deactivated function is not used and not shown.

The permanent function can be turned on with one click and can be turned off again with a second click. For lights, running noise, shunting mode and other actions with a long duration this should be selected.

The moment function is active while pressing the mouse only. This can be used for short actions like horns, uncoupling, voice announcements or a crane controls.

### Symbol
RailControl offers to select one of many symbols on the button.

## Multiple Units
![](multipleunits_multipleunits_en.png)

One multiple unit can have configured several locomotives, which then have the same behaviour like the multiple unit.

## Automode
![](multipleunits_automode_en.png)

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

