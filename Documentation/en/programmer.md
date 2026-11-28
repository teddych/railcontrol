# Programmer
On the main screen one can open the programmer with the icon ![](../menu_program.png). The icon is only shown if at least one configured control supports decoder programming.

## Direct
In this tab the configuration variables (CV) of decoders can be read and written.

### Control
If more than one control supports programming, the control that is used for programming has to be selected.

### Mode
Only the modes are shown that are supported by the selected control:

DCC direct (programming track, all decoders): DCC decoders on the programming track are programmed byte by byte.

DCC page (programming track, all decoders): Programming mode for older DCC decoders on the programming track.

DCC register (programming track, all decoders): Programming mode for very old DCC decoders on the programming track.

DCC POM locomotive (main track): A DCC locomotive decoder is programmed on the main track (programming on the main). The address of the decoder has to be entered.

DCC POM accessory (main track): A DCC accessory decoder is programmed on the main track. The address of the decoder has to be entered.

Märklin Motorola (programming track, all decoders): Märklin Motorola decoders on the programming track are programmed. These decoders can only be written, not read.

Märklin Motorola POM (main track): A Märklin Motorola decoder is programmed on the main track. The address of the decoder has to be entered. These decoders can only be written, not read.

Märklin mfx (programming track and main track): An mfx decoder is programmed. The address of the decoder, the CV (0 to 1023) and the index (0 to 63) have to be entered.

### Address
The address of the decoder. Only shown for the POM modes and for mfx.

### CV
The number of the configuration variable that should be read or written.

### Index
The index of the configuration variable. Only shown for mfx.

### Value
The value (0 to 255) that has been read or that should be written. The value can be entered as number or bit by bit with the checkboxes. Next to the value the hexadecimal representation is shown.

With the buttons "write" and "read" the value is written to or read from the decoder. The buttons are only shown if the control supports writing respectively reading in the selected mode.

## mfx
This tab is only shown if a control supports mfx programming. After entering the address of the mfx decoder, the button "read" reads the manufacturer, the product and the name of the decoder.
