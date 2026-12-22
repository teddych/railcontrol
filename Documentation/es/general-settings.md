# Opciones generales
Para usar RailControl algunas opciones son necesarias.

En la pantalla principal se puede ir a la configuración de las opciones con el icono ![](../menu_settings.png):

![Opciones: Datos básicos](settings_basics_es.png)

## Datos básicos
### Idioma
Se puede seleccionar el idioma. Todos los textos se muestran en este idioma.

### Nivel de registro
El nivel de registro que RailControl escribe acciones.

apagado: No se registra nada.

Errores: Sólo se registran errores graves.

Advertencias: También se registran advertencias que probablemente impidan una ejecución correcta de RailControl.

Información: Se registran todas las acciones importantes. Esta opción está recomendada.

Depurar: Se registran todas las acciones. Esta opción es especialmente útil para la búsqueda de errores.

### URL predeterminada del cliente
Si se puede acceder a RailControl con más de una URL, se puede seleccionar la URL predeterminada del cliente. Si solo hay una URL disponible, no se muestra ninguna selección.

### Código QR
Se muestra un código QR con la URL predeterminada del cliente. Escaneándolo con un smartphone o una tableta se puede conectar fácilmente a RailControl.

## Iniciar

![Opciones: Iniciar](settings_startup_es.png)

### Inicialización de las locomotoras
Las locomotoras pueden inicializarse al iniciar RailControl. La velocidad se establece en 0 para todas las locomotoras y las funciones se establecen en los últimos estados conocidos.

Sin inicialización: Las locomotoras no se inicializan al arrancar RailControl.

Sólo velocidad: La velocidad de las locomotoras se pone a 0 al arrancar RailControl.

Velocidad y funciones: La velocidad de las locomotoras se pone a 0 al arrancar RailControl y las funciones se establecen a los últimos estados conocidos.

## Retroseñal

![Opciones: Retroseñal](settings_feedback_es.png)

### Añadir retroseñales desconocidas automáticamente
La mayoría de los controles informan automáticamente a RailControl de [retroseñales](#configuración-de-las-retroseñales) activadas sin configurar en RailControl. RailControl puede usar esta información para configurarlas automáticamente.

### Apagar la corriente en una retroseñal en una vía libre
RailControl puede apagar la corriente y bloquear una vía, si una retroseñal está activada en esta vía pero RailControl no espera un tren.

## Accesorio

![Opciones: Accesorio](settings_accessory_es.png)

### Duración de conmutación por defecto (ms)
Después del procedimiento de conmutación se tienen que apagar los accesorios. Para accesorios nuevos suelen bastar 100ms. Accesorios más viejos o lentos a veces necesitan 250ms. Algunos controles apagan los accesorios automáticamente con un valor que se puede configurar directamente en el control. En este caso se puede configurar 0ms aquí.

### Conmutar accesorios
si está en la posición incorrecta: RailControl sólo envía una orden de conmutación al control si el accesorio está en la posición incorrecta.

siempre: RailControl siempre envía una orden de conmutación al control, independientemente de la posición del accesorio.

## Modo automático

![Opciones: Modo automático](settings_automode_es.png)

### Seleccionar itinerario por
En el modo automático RailControl tiene que elegir qué itinerario usar. Hay diferentes conceptos disponibles. Los itinerarios en uso nunca se eligen.

No importa: Se elige un itinerario cualquiera. Normalmente siempre se elige el mismo itinerario.

Aleatorio: El itinerario se elige al azar.

Vía más corta: Se elige el itinerario con la vía de destino más corta.

El más largo sin usar: Se elige el itinerario que lleva más tiempo sin usarse.

### Número de itinerarios a reservar
El número de itinerarios (1 o 2) que se reservan por adelantado en el modo automático. Si se reserva solamente un itinerario, el tren se detiene al final de cada itinerario. Si se reservan dos itinerarios, RailControl ya reserva el itinerario siguiente durante el viaje y el tren puede continuar sin detenerse.

## Base de datos

![Opciones: Base de datos](settings_database_es.png)

### Exportar base de datos
Con el botón "Exportar base de datos" se descarga la base de datos completa de RailControl (controles, todos los objetos, relaciones y opciones) como archivo SQL con el nombre railcontrol.&lt;timestamp&gt;.sql. Las filas están ordenadas por tipo e ID, así se pueden comparar fácilmente dos exportaciones.

Antes de exportar, RailControl guarda todos los objetos con su estado actual. Exportar sólo es posible si ninguna locomotora y ninguna unidad múltiple está en modo automático. Si una locomotora está en modo automático, se muestra su nombre en lugar del botón.

El archivo exportado se puede importar de nuevo con el [argumento de inicio](#argumentos-de-inicio) `--import`.

