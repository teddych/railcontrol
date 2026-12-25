# Configuración de los accesorios
En la pantalla principal se puede ir a la configuración de los accesorios con el icono ![](../menu_accessory.png).

## Datos básicos
![](accessoryedit_main_es.png)

### Nombre
Cada accesorio necesita un nombre inequívoco. Si el nombre no está indicado, RailControl crea un nombre. Si el nombre ya existe, RailControl añade un número al nombre para hacerlo inequívoco.

### Tipo
El tipo define el símbolo que se muestra en el diagrama de vías. No influye en el modo de conmutación:

predeterminado: Un cuadrado.

recto: Un cuadrado sobre una vía recta.

curvo: Un cuadrado sobre una vía curva.

desacoplador: Un desacoplador sobre una vía recta.

luz: Una lámpara.

luz en casa: Una casa con una lámpara.

farola: Una farola.

rombo: Un cuadrado apoyado sobre un vértice.

rombo recto: Un cuadrado apoyado sobre un vértice sobre una vía recta.

rombo curvo: Un cuadrado apoyado sobre un vértice sobre una vía curvada.

triángulo recto: Un triángulo equilátero sobre una vía recta.

### Conexión
on-on: Cada decodificador tiene un puerto rojo y otro verde. Al hacer clic en el accesorio, se activa uno u otro de los puertos y se desactiva de nuevo después de la duración de conmutación.

al pulsar: Al hacer clic en el accesorio, se activa el puerto seleccionado y al soltar el botón del ratón se desactiva de nuevo.

on-off: Al hacer clic en el accesorio, se activa el puerto seleccionado y al hacer clic por segunda vez se desactiva de nuevo. Algunos controles y decodificadores no pueden manejar este modo, especialmente Z21, EcOS y DCC-EX.

Con al pulsar y on-off se tiene que seleccionar el puerto (rojo o verde) junto a la dirección.

### Control
Si hay más de un control configurado en RailControl, se tiene que seleccionar el control que controla el accesorio. Si solamente hay un control configurado en RailControl, el campo de selección no está visible.

### Nombre en el control
Este campo solamente está visible si el control tiene su propia base de datos de accesorios (p. ej. ESU ECoS, Märklin CS1) y RailControl la ha leído. Aquí se puede seleccionar el accesorio de la base de datos del control que se vincula con este accesorio.

### Protocolo
Si un control soporta más de un protocolo, se tiene que seleccionar el protocolo que controla el accesorio. Si el control solamente soporta un protocolo, el campo de selección no está visible.

### Dirección
La dirección digital con la que se controla el accesorio. Los accesorios con la dirección 0 son puramente virtuales y no se pueden controlar en la maqueta.

### Duración de conmutación (ms)
Después del procedimiento de conmutación se tienen que apagar los accesorios electromagnéticos. En accesorios nuevos suelen bastar 100ms; accesorios más viejos o lentos a veces necesitan 250ms. Algunos controles apagan los accesorios automáticamente con un valor que se puede configurar directamente en el control. En este caso se puede configurar 0ms aquí. Según el tipo de accionamiento o decodificador utilizado, se puede prescindir del apagado. Esto afecta especialmente a muchos accionamientos de desvíos con servomotor o motor y a sus decodificadores correspondientes.

### Invertido
Cuando las conexiones del accesorio están conectadas al revés en el decodificador, RailControl puede invertirlas virtualmente.

### Dirección de servidor Z21
Este campo solamente está visible si el servidor Z21 está activado en railcontrol.conf (`z21server = true`). Con esta dirección los clientes Z21, como la app Z21 o la WLANmaus, conmutan el accesorio. Puede ser distinta de la dirección digital. Si se introduce 0, se usa la dirección digital.

## Posición
![](accessoryedit_position_es.png)

### Posición X
La posición del elemento en cuadros desde la izquierda en el diagrama de vías. Se empieza a contar con cero. Si un elemento es más grande que un cuadrado, el cuadrado superior izquierdo es importante para contar.

### Posición Y
La posición del elemento en cuadros desde arriba en el diagrama de vías. Se empieza a contar con cero. Si un elemento es más grande que un cuadrado, el cuadrado superior izquierdo es importante para contar.

Los elementos se pueden mover en la capa arrastrándolos con el ratón mientras se mantiene pulsada la tecla Ctrl (Cmd en macOS). Ctrl+clic selecciona un elemento o quita la selección. Arrastrar con la tecla Ctrl pulsada en una zona vacía de la capa dibuja un rectángulo; todos los elementos cuyo centro queda dentro se añaden a la selección. Si se arrastra un elemento seleccionado, se mueven juntos todos los elementos seleccionados. Si uno de los elementos se superpusiera a otro elemento, no se mueve nada. Esc o un clic en una zona vacía de la capa quita la selección.

### Capa
La capa en que el elemento está visible.

### Rotación
Se puede rotar los elementos en pasos de 90 grados.

Los elementos se pueden rotar en la capa con un clic mientras se mantiene pulsada la tecla de mayúsculas.

