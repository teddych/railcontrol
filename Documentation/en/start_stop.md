# Using RailControl
RailControl is designed as a client-server application. The actual RailControl application is the server. The clients are web browsers that access the server.

## Starting the server
RailControl can be started with a double click on the executable file railcontrol.exe (Windows) or railcontrol (other operating systems). To get detailed information it is recommended to start RailControl from the command line. When started from the command line, the behavior of RailControl can be adjusted with various [startup arguments](#startup-arguments).

## Operating with a web browser
RailControl is operated with a web browser on any device. PCs, tablets and smartphones can be used.

When RailControl has been started, one can connect to RailControl with a recent browser. RailControl lists the possible links in its window. One of these links can be copied into the browser. The links with localhost, 127.0.0.1 and [::1] only work on the device where RailControl is running. The other links also work on other devices.

## Shutting down the server
RailControl should be shut down by entering q+Enter or pressing Ctrl+C in the server console, or by clicking the corresponding button in the browser.

**Important: If the X in the top right corner is simply clicked, the settings are not saved completely and problems may occur at the next start.**

Pressing q+Enter, Ctrl+C or the shutdown button in the browser several times terminates RailControl prematurely. This should only be done if RailControl does not shut down cleanly.

