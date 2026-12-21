# Operación automática
## Principio básico
Un tren circula siempre sobre un itinerario. Un itinerario empieza en una vía y termina en otra vía. En cada vía solo puede haber un tren a la vez. Un tren solo puede salir cuando RailControl ha podido reservar para él el itinerario y, con ello, la vía de destino. Cuando el tren llega a la vía de destino, la vía de inicio se libera y la puede usar otro tren.

Para que RailControl pueda hacer circular un tren automáticamente, se necesitan los siguientes elementos:

### Locomotora
La locomotora tiene que estar configurada en RailControl, y RailControl tiene que saber en qué vía está. Para ello se pone la locomotora sobre la vía de inicio (Clic en la vía en diagrama de vías->Poner locomotora sobre vía).

### Vías
Cada vía en la que un tren puede pararse se tiene que configurar como vía. Las vías que solo sirven para dibujar el diagrama de vías (p. ej. curvas o piezas de unión) no se necesitan para la operación automática.

Siempre tiene que haber por lo menos una vía más que trenes en operación automática. Si no, ningún tren encuentra una vía de destino libre y los trenes se bloquean entre sí. Cuantas más vías libres haya, más fluida será la operación.

### Retroseñales
Cada vía de destino necesita por lo menos una retroseñal asignada a la vía (Clic sobre vía en diagrama de vías->editar vía->retroseñales). Solo así RailControl sabe cuándo el tren ha llegado a la vía de destino. La retroseñal no tiene que ser visible en el diagrama de vías.

### Itinerarios
Para cada trayecto de una vía a otra se necesita un itinerario. En la pestaña "Modo automático" se indica lo siguiente:

- Modo automático activado
- Vía de inicio con el sentido en el que el tren sale de la vía de inicio
- Vía de destino con el sentido en el que el tren entra en la vía de destino
- Por lo menos una retroseñal "Parar a". Es una retroseñal de la vía de destino.

Un itinerario solo vale en un sentido. Si un tren también tiene que circular en el sentido contrario, se necesita otro itinerario.

Todos los elementos entre la vía de inicio y la vía de destino – sobre todo todos los desvíos con la posición necesaria, pero también las vías en las que podría estar otro tren – se tienen que indicar en la pestaña "Durante bloquear". Así estos elementos se reservan para el tren y se ponen en la posición correcta.

Si desde una vía hay varios itinerarios posibles, RailControl elige por sí mismo un itinerario cuya vía de destino esté libre.

### Semáforos
A diferencia de los ferrocarriles reales, los semáforos no tienen un significado relevante en una maqueta, porque RailControl controla las locomotoras directamente. Por eso los semáforos son opcionales. Se pueden asignar a una vía y poner en "vía libre" en la pestaña "Durante bloquear" del itinerario. Los semáforos asignados a la vía de inicio vuelven a ponerse automáticamente en "parada" en cuanto el tren ha salido de la vía de inicio y esta se libera.

### Ejemplos
En el directorio `Examples` hay tres ejemplos que se pueden importar con el argumento de inicio `--import`:

- `railcontrol.automode_basics_1.sql`: Un círculo con tres vías A, B y C y los itinerarios A-B, B-C y C-A. Un tren circula en el círculo.
- `railcontrol.automode_basics_2.sql`: Un círculo con cuatro vías A1, B, C y D. Dos trenes circulan a la vez en el círculo. Como siempre hay por lo menos una vía libre, los trenes no se pueden bloquear.
- `railcontrol.automode_basics_3.sql`: Como el ejemplo 2, pero además con una estación con las dos vías A1 y A2. Los dos desvíos se ponen en la pestaña "Durante bloquear" de los itinerarios A1-B, A2-B, D-A1 y D-A2. Desde la vía D, RailControl elige por sí mismo si el tren va a A1 o a A2.

En todos los ejemplos, cada vía tiene asignada una retroseñal invisible y un semáforo. Cada itinerario para en la retroseñal de la vía de destino y pone el semáforo de la vía de inicio en "vía libre".

## Guía rápida

1. Crea una locomotora (../menu->Locomotoras)
2. Crea una vía de inicio (Clic sobre diagrama de vías->añadir vía)
3. Crea un retroseñal para vía de destino (Clic sobre diagrama de vías->añadir retroseñal) (Puede ser un retroseñal invisible)
4. Crea una vía de destino (Clic sobre diagrama de vías->añadir vía)
5. Configura un retroseñal a la vía de destino (Clic sobre vía de destino en diagrama de vías->editar vía->retroseñales)
6. Crea itinerario (Clic sobre diagrama de vías->añadir itinerario) (Puede ser una itinerario invisible)
7. Configura itinerario con vías de inicio y de destino y con un o más retroseñales (Clic sobre itinerario en diagrama de vías->editar itinerario->automático)
8. Si es necesario configure otros elementos a la itinerario (Clic sobre itinerario en diagrama de vías->editar itinerario->relaciones)
9. Pone locomotora sobre vía (física)
10. Pone locomotora sobre vía (Clic en la vía en diagrama de vías->Poner locomotora sobre vía)
11. Pone locomotora en marcha (Clic en la vía en diagrama de vías->Poner locomotora en marcha)

