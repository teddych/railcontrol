# General Settings
To run RailControl correctly, some settings are required.

On the main screen one can open the configuration of the setting with the icon ![](../menu_settings.png):

![Settings: Basic data](settings_basics_en.png)

## Basic Data
### Language
The language of RailControl can be choosen. All texts will be displayed in this language. Available languages are English, German and Spanish.

### Log level
The level when actions are logged.

Off: Nothing will be logged.

Errors: All serious errors will be logged.

Warnings: Additionally warnings will be logged. Usually a correct execution of RailControl will not be possible any more.

Information: All actions will be logged. This setting is recommended.

Debug: All actions will be logged. Especially if you want to find an error this setting makes sense.

### Default client URL
If RailControl can be reached by more than one URL, the default client URL can be selected. If only one URL is available, no selection is displayed.

### QR code
A QR code of the default client URL is displayed. Scan it with a smartphone or tablet to connect easily to RailControl.

## Startup

![Settings: Startup](settings_startup_en.png)

### Initialization of locos
The locomotives can be initialized when starting RailControl. The speed is set to 0 for all locomotives and the functions are set to the last known statuses.

No initialization: The locomotives are not initialized when RailControl is started.

Speed only: The speed of the locomotives is set to 0 when RailControl is started.

Speed and functions: The speed of the locomotives is set to 0 when RailControl is started and the functions are set to the last known states.

## Feedback

![Settings: Feedback](settings_feedback_en.png)

### Automatically add unknown feedbacks
Most controls send information about changing [feedbacks](#configuration-of-feedbacks) even if they are not configured by RailControl. RailControl can use this information to automatically configure those feedbacks.

### Turn off current on feedback in free track
If this option is selected RailControl turns off current and blocks a track if a feedback is activated in a given track but RailControl does not expect a train in this track.

## Accessory

![Settings: Accessory](settings_accessory_en.png)

### Default switching duration (ms)
The accessories have to be turned on and after the effective switching turned off again. New accessories can switch within 100ms. Older and inert accessories require 250ms to switch. Some controls handle the switching time itself, so 0ms can be choosen.

### Execute accessories
when in wrong position: RailControl only sends a switching command to the control center if the accessory item is in the wrong position.

always: RailControl always sends a switching command to the control center, regardless of the position of the accessory item.

## Automode

![Settings: Automode](settings_automode_en.png)

### Select route by
In automatic operation RailControl has to choose a route if there are several possibilities. The priority to choose a route can be controlled with different concepts. Routes that are actually used will never be chosen.

Do not care: The chosen route is not important. Usually the first configured route will be chosen.

Random: The route is chosen by random.

Minimal track length: The route with the shortest destination track will be chosen.

Longest unused: The route that is not used for the longest time will be chosen.

### Number of routes to reserve
The number of routes (1 or 2) that will be reserved in advance in automatic operation. If only one route is reserved the train stops at the end of each route. If two routes are reserved RailControl already reserves the following route while the train is running and the train can continue without stopping.

## Database

![Settings: Database](settings_database_en.png)

### Export database
With the button "Export database" the complete database of RailControl (controls, all objects, relations and settings) is downloaded as SQL file with the name railcontrol.&lt;timestamp&gt;.sql. The rows are sorted by type and ID, so two exports can be compared easily.

Before exporting, RailControl saves all objects with their current state. Exporting is only possible if no locomotive and no multiple unit is in automode. If a locomotive is in automode, its name is displayed instead of the button.

The exported file can be imported again with the [startup argument](#startup-arguments) `--import`.

