# Programador
En la pantalla principal se puede ir al programador con el icono ![](../menu_program.png). El icono solamente se muestra si al menos un control configurado soporta la programación de decodificadores.

## Directo
En esta pestaña se pueden leer y escribir las variables de configuración (CV) de los decodificadores.

### Control
Si más de un control soporta la programación, se tiene que seleccionar el control que se usa para programar.

### Modo
Solamente se muestran los modos que soporta el control seleccionado:

DCC directo (vía de programación, todos los decodificadores): Los decodificadores DCC en la vía de programación se programan byte a byte.

DCC página (vía de programación, todos los decodificadores): Modo de programación para decodificadores DCC antiguos en la vía de programación.

DCC registro (vía de programación, todos los decodificadores): Modo de programación para decodificadores DCC muy antiguos en la vía de programación.

DCC POM locomotora (vía principal): Un decodificador DCC de locomotora se programa en la vía principal (programming on the main). Se tiene que introducir la dirección del decodificador.

DCC POM accesorio (vía principal): Un decodificador DCC de accesorio se programa en la vía principal. Se tiene que introducir la dirección del decodificador.

Märklin Motorola (vía de programación, todos los decodificadores): Se programan decodificadores Märklin Motorola en la vía de programación. Estos decodificadores solamente se pueden escribir, no leer.

Märklin Motorola POM (vía principal): Un decodificador Märklin Motorola se programa en la vía principal. Se tiene que introducir la dirección del decodificador. Estos decodificadores solamente se pueden escribir, no leer.

Märklin mfx (vía de programación y vía principal): Se programa un decodificador mfx. Se tienen que introducir la dirección del decodificador, la CV (0 a 1023) y el índice (0 a 63).

### Dirección
La dirección del decodificador. Solamente se muestra en los modos POM y en mfx.

### CV
El número de la variable de configuración que se quiere leer o escribir.

### Índice
El índice de la variable de configuración. Solamente se muestra en mfx.

### Valor
El valor (0 a 255) que se ha leído o que se quiere escribir. Se puede introducir el valor como número o bit a bit con las casillas. Junto al valor se muestra la representación hexadecimal.

Con los botones "escribir" y "leer" el valor se escribe en el decodificador o se lee del decodificador. Los botones solamente se muestran si el control soporta escribir o leer en el modo seleccionado.

## mfx
Esta pestaña solamente se muestra si un control soporta la programación mfx. Después de introducir la dirección del decodificador mfx, el botón "leer" lee el fabricante, el producto y el nombre del decodificador.
