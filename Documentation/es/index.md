# ¿Qué es RailControl?
RailControl es un software para controlar maquetas de trenes. Se conecta a una o varias centrales digitales y permite controlar locomotoras, desvíos, señales y otros accesorios, así como hacer circular trenes automáticamente por itinerarios. Se maneja a través de un navegador web, de modo que RailControl puede utilizarse desde cualquier dispositivo de la red.

## Funciones

- Manejo de todos los elementos de una maqueta a través de un navegador web
- Manejo con PC, tableta, smartphone y mandos manuales compatibles con Z21
- Control de [locomotoras](#configuración-de-las-locomotoras), incluidas sus funciones
- [Unidades múltiples](#configuración-de-las-unidades-múltiples)
- Esquema de vías con varias [capas](#configuración-de-las-capas)
- [Vías](#configuración-de-las-vías) y [grupos de vía](#configuración-de-los-grupos-de-vía)
- [Desvíos](#configuración-de-los-desvíos), [semáforos](#configuración-de-los-semáforos) y [accesorios](#configuración-de-los-accesorios)
- [Retroseñales](#configuración-de-las-retroseñales)
- [Itinerarios](#configuración-de-los-itinerarios)
- [Operación automática](#operación-automática) de trenes
- [Contadores](#configuración-de-los-contadores) y [textos](#configuración-de-los-textos)
- [Programación CV](#programador), si el control lo admite
- Conexión de varios [controles](#configuración-de-controles) al mismo tiempo
- Emulación de una Roco Z21, para que p. ej. aplicaciones y mandos manuales puedan acceder a RailControl

## Controles compatibles

RailControl es compatible con los siguientes controles:

::: {.controls}
| Fabricante | Control |
|---|---|
| Arduino | DCC-EX (antes DCC++EX o DCC++) |
| CAN-Digital-Bahn | CC-Schnitte 2.1 |
| Digikeijs | DR5000 |
| ESU | Central Station Reloaded (beta) |
| ESU | ECoS (beta) |
| Fleischmann | Twin-Center |
| Gerhard Bertelsmann | SRSE II (hay que configurarlo como Märklin CS2) |
| KM-1 | System Control 7 |
| LDT | HSI-88 (solo la versión RS-232) |
| Märklin | Central Station 1 |
| Märklin | Central Station 2 |
| Märklin | Central Station 3 |
| Märklin | Interface 6050/6051 |
| OpenDCC | Z1 |
| Roco | Z21/z21 |
| Tams | Master Control |
| Tams | Master Control 2 |
| Tams | Red Box |
| Uhlenbrock | Adapter 63120 |
| Uhlenbrock | Adapter 63820 |
| Uhlenbrock | Intellibox |
| Uhlenbrock | Intellibox II |
:::

Si alguien presta un control, con gusto se implementará la interfaz necesaria.
