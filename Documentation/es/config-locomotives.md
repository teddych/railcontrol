# Configuración de las locomotoras
Cada locomotora en la maqueta tiene que estar configurada para ser controlada por RailControl.

En la pantalla principal se puede ir a la configuración de las locomotoras con el icono ![](../menu_loco.png). Otra posibilidad es usar el icono ![](../menu_settings.png) en la locomotora seleccionada.

## Datos básicos
![](locomotives_basics_es.png)

### Nombre
El nombre de la locomotora es la identificación única. El mismo nombre sólo puede usarse una vez. Algunos controles usan el nombre para sincronizar la base de datos de las locomotoras (por ejemplo Märklin CS2/CS3).

### Control
Si hay más de un control configurado en RailControl, se tiene que seleccionar el control que controla la locomotora. Si solamente hay un control configurado en RailControl, el campo de selección no está visible.

### Nombre en el control
Este campo solamente está visible si el control tiene su propia base de datos de locomotoras (por ejemplo Märklin CS2/CS3, ESU EcOS) y RailControl la ha leído. Aquí se puede seleccionar la locomotora de la base de datos del control que se vincula con esta locomotora.

### Protocolo
Si un control soporta más de un protocolo, se tiene que seleccionar el protocolo que controla la locomotora. Si el control solamente soporta un protocolo, el campo de selección no está visible.

### Dirección
La dirección que controla la locomotora. Las locomotoras con la dirección 0 son puramente virtuales y no se pueden controlar en la maqueta.

### Dirección de servidor Z21
Este campo solamente está visible si el servidor Z21 está activado en railcontrol.conf (`z21server = true`). Con esta dirección los clientes Z21, como la app Z21 o la WLANmaus, controlan la locomotora. Puede ser distinta de la dirección digital. Si se introduce 0, se usa la dirección digital.

### Longitud del tren
Longitud del tren, preferiblemente en cm. Se usa en el modo automático para decidir si un tren puede entrar en un itinerario o en una vía de destino.

### Propulsión
La propulsión del tren. Se usa en el modo automático para decidir si un tren puede usar un itinerario. Los valores posibles son: propulsión desconocida, vapor, diésel, gas, eléctrico, hidrógeno, acumulador y otra propulsión.

### Tipo de tren
El tipo del tren. Se usa en el modo automático para decidir si un tren puede usar un itinerario. Los valores posibles son: tipo de tren desconocido, tren de alta velocidad internacional y nacional, tren de larga distancia internacional y nacional, tren nocturno internacional y nacional, tren local rápido de larga distancia, tren local rápido, tren local, tren suburbano, metro, tren histórico, tren extra, tren de pasajeros con carga, tren de carga de larga distancia, tren de carga local, tren bloque/tren completo, tren de carga con tractor, tren de carga expreso, tren de carga con pasajeros, tren de rescate, tren de construcción, tren vacío, tren locomotora, tren de limpieza y otro tipo de tren.

### Imagen
Aquí se puede subir una imagen de la locomotora. Se muestra en la zona de control de la locomotora. RailControl escala la imagen con ImageMagick. Si ImageMagick no está instalado, la imagen se guarda sin escalar.

## Funciones
![](locomotives_functions_es.png)

Según el decodificador de la locomotora, se pueden asignar hasta 32 funciones por locomotora. Siempre se cuenta desde cero.

### Tipo
RailControl conoce los siguientes tipos de funciones: desactivado, la función continua y la función momentánea.

Una función desactivada no se usa y no se muestra.

Se puede activar la función continua con un clic y desactivarla con un segundo clic. Es para la luz, el sonido de conducción, el modo de maniobra y otras acciones permanentes.

La función momentánea está activa durante el clic. Es para el claxon, desacoplar, anuncios de voz y control de grúa.

### Símbolo
En RailControl hay varios símbolos disponibles para seleccionar.

## Modo automático
![](locomotives_automode_es.png)

### Tren push-pull
Un tren push-pull puede circular en ambas direcciones. En el modo automático RailControl puede cambiar la dirección de marcha. Si el tren push-pull no está seleccionado, RailControl no cambia la dirección de marcha.

### Velocidad máxima
Se puede ajustar la velocidad máxima. Es importante en el modo manual. Si se cambia la velocidad desde el control se puede exceder la velocidad máxima.

### Velocidad de viaje
Es la velocidad que RailControl usa normalmente en el modo automático.

### Velocidad reducida
Es la velocidad que RailControl usa en el modo automático cuando se alcanza la primera retroseñal.

### Velocidad a rastras
Es la velocidad que RailControl usa en el modo automático cuando se alcanza la segunda retroseñal.

