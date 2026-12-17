# Configuración de las unidades múltiples
RailControl soporta unidades múltiples. Para ello, todas las locomotoras deben circular a la misma velocidad en el mismo nivel de marcha. Además, todas las locomotoras deben conocer la orientación absoluta y tener el mismo número de niveles de velocidad. Märklin Motorola 1, en particular, no conoce la orientación absoluta.

En la pantalla principal se puede ir a la configuración de las unidades múltiples con el icono ![](../menu_multipleunit.png). Otra posibilidad es usar el icono ![](../menu_settings.png) en la unidad múltiple seleccionada.

## Datos básicos
![](multipleunits_basics_es.png)

### Nombre
El nombre de la unidad múltiple es la identificación única. El mismo nombre sólo puede usarse una vez.

### Control
"Independiente del control" significa que RailControl controla la unidad múltiple y reenvía todos los comandos a las locomotoras. Además se muestran los controles que soportan unidades múltiples (por ejemplo Märklin CS2/CS3). Si ningún control configurado soporta unidades múltiples, "Independiente del control" es la única opción.

### Importar desde el control
Si el control tiene su propia base de datos de unidades múltiples (por ejemplo Märklin CS2/CS3) y RailControl la ha leído, las unidades múltiples que todavía no están vinculadas se muestran en la lista de unidades múltiples con el botón "Importar". Se importan el nombre, las funciones y las locomotoras de la unidad múltiple. Las locomotoras de la unidad múltiple se tienen que importar antes; las locomotoras que no existen en RailControl no se añaden.

### Dirección de servidor Z21
Este campo solamente está visible si el servidor Z21 está activado en railcontrol.conf (`z21server = true`). Con esta dirección los clientes Z21, como la app Z21 o la WLANmaus, controlan la unidad múltiple. Una unidad múltiple no tiene dirección digital propia. Si se introduce 0, se usa la dirección interna por defecto 3. Por eso se debería introducir una dirección que no use ninguna locomotora.

### Longitud del tren
Longitud del tren, preferiblemente en cm. Se usa en el modo automático para decidir si un tren puede entrar en un itinerario o en una vía de destino.

### Tipo de tren
El tipo del tren. Se usa en el modo automático para decidir si un tren puede usar un itinerario. Los valores posibles son los mismos que para las locomotoras.

## Funciones
![](multipleunits_functions_es.png)

Según los decodificadores de las locomotoras, se pueden asignar hasta 32 funciones por locomotora. Siempre se cuenta desde cero. Las funciones usadas se reenvían a todas las locomotoras.

### Tipo
RailControl conoce los siguientes tipos de funciones: desactivado, la función continua y la función momentánea.

Una función desactivada no se usa y no se muestra.

Se puede activar la función continua con un clic y desactivarla con un segundo clic. Es para la luz, el sonido de conducción, el modo de maniobra y otras acciones permanentes.

La función momentánea está activa durante el clic. Es para el claxon, desacoplar, anuncios de voz y control de grúa.

### Símbolo
En RailControl hay varios símbolos disponibles para seleccionar.

## Unidades múltiples
![](multipleunits_multipleunits_es.png)

Se pueden añadir locomotoras a esta unidad múltiple. Después, todas las locomotoras se comportan de la misma manera.

## Modo automático
![](multipleunits_automode_es.png)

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

