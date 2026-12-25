# Configuración de los semáforos
En la pantalla principal se puede ir a la configuración de los semáforos con el icono ![](../menu_signal.png).

## Datos básicos
![](signaledit_main_es.png)

### Nombre
Cada semáforo necesita un nombre inequívoco. Si el nombre no está indicado, RailControl crea un nombre. Si el nombre ya existe, RailControl añade un número al nombre para hacerlo inequívoco.

### Orientación
Obsoleto. Solamente se muestra si ya hay semáforos configurados como inicio o destino en una ruta. Se eliminará en versiones futuras.

Por favor, reemplaza este semáforo con una vía en la ruta y asocia este semáforo con la vía.

### Tipo
RailControl conoce los siguientes tipos de semáforos:

Simple izquierda: Este semáforo conoce solamente los dos aspectos "parada" y "vía libre". El semáforo está posicionado a la izquierda de la vía.

Simple derecha: Este semáforo conoce solamente los dos aspectos "parada" y "vía libre". El semáforo está posicionado a la derecha de la vía.

Suiza enana: El semáforo enano de Suiza conoce los aspectos "parada", "vía libre" y "cuidado". Vea también: Swiss railway signaling.

Suiza L principal: El semáforo principal tipo L de Suiza conoce los aspectos "parada", "vía libre", "40 km/h", "60 km/h", "90 km/h" y "vía libre corta". Vea también: Swiss railway signaling.

Suiza L avanzada: El semáforo avanzado tipo L de Suiza anuncia el aspecto del semáforo principal siguiente. Conoce los aspectos "parada esperado", "vía libre esperado", "40 km/h esperado", "60 km/h esperado" y "90 km/h esperado".

Suiza N principal: El semáforo principal tipo N de Suiza conoce los aspectos "parada", "vía libre" y las velocidades de "40 km/h" a "120 km/h" en pasos de 10 km/h. Además anuncia el aspecto del semáforo siguiente con los aspectos "parada esperado" y "40 km/h esperado" a "120 km/h esperado".

Alemania Ks: El semáforo Ks conoce los aspectos "parada", "vía libre", "parada esperado", "maniobra", "cuidado Zs 7" y "oscuro".

Alemania H/V principal: El semáforo principal H/V de Alemania conoce los aspectos "parada", "vía libre", "marcha lenta" y "maniobra".

Alemania bloqueo: El semáforo de bloqueo de Alemania conoce solamente los dos aspectos "parada" y "vía libre".

### Longitud
Obsoleto. Solamente se muestra si ya hay semáforos configurados como inicio o destino en una ruta. Se eliminará en versiones futuras.

Por favor, reemplaza este semáforo con una vía en la ruta y asocia este semáforo con la vía.

### Control
Si hay más de un control configurado en RailControl, se tiene que seleccionar el control que controla el semáforo. Si solamente hay un control configurado en RailControl, el campo de selección no está visible.

### Nombre en el control
Este campo solamente está visible si el control tiene su propia base de datos de accesorios (p. ej. ESU ECoS, Märklin CS1) y RailControl la ha leído. Aquí se puede seleccionar el semáforo de la base de datos del control que se vincula con este semáforo.

### Protocolo
Si un control soporta más de un protocolo, se tiene que seleccionar el protocolo que controla el semáforo. Si el control solamente soporta un protocolo, el campo de selección no está visible.

### Dirección básica
La dirección básica que controla el semáforo. En "Direcciones" se puede introducir la dirección de cada aspecto del semáforo. La dirección básica es la dirección más baja que se puede usar. Los semáforos con la dirección básica 0 son puramente virtuales y no se pueden controlar en la maqueta.

### Duración de conmutación (ms)
Después del procedimiento de conmutación se tienen que apagar los accesorios. Para accesorios nuevos suelen bastar 100ms. A veces accesorios más viejos o lentos necesitan 250ms. Algunos controles apagan los accesorios automáticamente con un valor que se puede configurar directamente en el control. En este caso se puede configurar 0ms aquí.

### Invertido
Cuando las conexiones del accesorio están conectadas al revés, RailControl puede invertirlas virtualmente.

### Dirección de servidor Z21
Este campo solamente está visible si el servidor Z21 está activado en railcontrol.conf (`z21server = true`). Con esta dirección los clientes Z21, como la app Z21 o la WLANmaus, conmutan el semáforo. Puede ser distinta de la dirección básica. Si se introduce 0, se usa la dirección básica.

## Direcciones
![](signaledit_addresses_es.png)

Según el tipo de semáforo elegido en "Datos básicos", los aspectos posibles se muestran aquí. Para cada aspecto se puede elegir una dirección. La dirección más baja es la dirección básica elegida en "Datos básicos". Por defecto, las direcciones se eligen en orden ascendente empezando con la dirección básica.

## Posición
![](signaledit_position_es.png)
 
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

## Retroseñales
Obsoleto. Solamente se muestra si ya hay retroseñales configuradas. Se eliminará en versiones futuras.

Por favor, elimina las retroseñales configuradas.

## Modo automático
Obsoleto. Solamente se muestra si ya hay semáforos configurados como inicio o destino en una ruta. Se eliminará en versiones futuras.

Por favor, reemplaza este semáforo con una vía en la ruta y asocia este semáforo con la vía.

