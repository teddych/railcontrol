# Configuración de las capas
En la pantalla principal se puede ir a la configuración de las capas con el icono ![](../menu_layer.png). Se puede añadir, configurar y eliminar capas y se las puede seleccionar en el diagrama de vías.

A la derecha de la pantalla se puede configurar y mostrar un diagrama de las vías de la maqueta. Se puede añadir, configurar y manejar vías, desvíos, semáforos y retroseñales. Para maquetas grandes se puede añadir y seleccionar varios capas.

Con un clic derecho en un area vacío se puede añadir elementos nuevos en este lugar:

![](config_layers_es.png)

## Mover y rotar elementos
Los elementos se pueden mover y rotar directamente en la capa con el ratón:

| Acción | Resultado |
|---|---|
| Mayúsculas + clic | Rota el elemento 90 grados. |
| Ctrl + clic (Cmd + clic en macOS) | Selecciona el elemento o lo quita de la selección. Los elementos seleccionados se marcan con un borde discontinuo. |
| Ctrl + arrastrar (Cmd + arrastrar en macOS) | Mueve el elemento. Si el elemento está seleccionado, se mueven juntos todos los elementos seleccionados. |
| Ctrl + arrastrar en una zona vacía (Cmd + arrastrar en macOS) | Dibuja un rectángulo de selección. Todos los elementos cuyo centro queda dentro del rectángulo se añaden a la selección. |
| Ctrl + Mayúsculas + clic (Cmd + Mayúsculas + clic en macOS) | Cambia una vía al tipo siguiente. |
| Ctrl + Alt + Mayúsculas + clic (Cmd + Opción + Mayúsculas + clic en macOS) | Cambia una vía al tipo anterior. Algunos sistemas operativos usan Alt + clic para otras funciones; en ese caso se puede usar Ctrl + Mayúsculas + clic varias veces. |
| Esc | Cancela un movimiento o un rectángulo de selección en curso. Si no, quita la selección. |
| Clic en una zona vacía | Quita la selección. |

Sin la tecla Ctrl no se pueden mover elementos, así que un clic normal solo maneja el elemento.

Al mover varios elementos, primero se comprueban todas las posiciones nuevas. Si uno de los elementos se superpusiera a un elemento que no se mueve o quedara fuera de la capa, no se mueve nada y aparece un mensaje de error.

Los elementos solo se pueden mover en las capas normales, no en las capas de retroseñales.

Si se cambia el tipo de una vía y el nuevo tipo no cabe en la posición actual, se usa el tipo siguiente. Las curvas y los túneles de un lado reciben la longitud 1, los cruces la longitud 2. Los demás tipos mantienen la longitud actual.

