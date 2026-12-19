# Was ist RailControl?
RailControl ist eine Software zur Steuerung von Modelleisenbahnen. Sie verbindet sich mit einer oder mehreren digitalen Zentralen und ermöglicht es, Lokomotiven, Weichen, Signale und weitere Zubehörartikel zu steuern sowie Züge über Fahrstraßen automatisch fahren zu lassen. Die Bedienung erfolgt über einen Webbrowser, sodass RailControl von jedem Gerät im Netzwerk aus genutzt werden kann.

## Funktionen

- Bedienung aller Elemente einer Modellbahn über einen Webbrowser
- Bedienung mit PC, Tablet, Smartphone und Z21-kompatiblen Handreglern
- Steuerung von [Lokomotiven](#konfiguration-der-lokomotiven) inklusive ihrer Funktionen
- [Mehrfachtraktionen](#konfiguration-der-mehrfachtraktionen)
- Gleisbildstellpult mit mehreren [Schichten](#konfiguration-der-schichten)
- [Gleise](#konfiguration-der-gleise) und [Gleisgruppen](#konfiguration-der-gleisgruppen)
- [Weichen](#konfiguration-der-weichen), [Signale](#konfiguration-der-signale) und [Zubehörartikel](#konfiguration-der-zubehörartikel)
- [Rückmelder](#konfiguration-der-rückmelder)
- [Fahrstraßen](#konfiguration-der-fahrstraßen)
- [Automatikbetrieb](#automatikbetrieb) von Zügen
- [Zähler](#konfiguration-der-zähler) und [Texte](#konfiguration-der-texte)
- [CV-Programmierung](#programmierer), sofern die Zentrale dies unterstützt
- Anbindung von mehreren [Zentralen](#konfiguration-der-zentralen) gleichzeitig
- Emulation einer Roco Z21, damit z.B. Apps und Handregler auf RailControl zugreifen können

## Unterstützte Zentralen

Folgende Zentralen werden von RailControl unterstützt:

::: {.controls}
| Hersteller | Zentrale |
|---|---|
| Arduino | DCC-EX (ehemals DCC++EX bzw. DCC++) |
| CAN-Digital-Bahn | CC-Schnitte 2.1 |
| Digikeijs | DR5000 |
| ESU | Central Station Reloaded (beta) |
| ESU | ECoS (beta) |
| Fleischmann | Twin-Center |
| Gerhard Bertelsmann | SRSE II (als Märklin CS2 zu konfigurieren) |
| KM-1 | System Control 7 |
| LDT | HSI-88 (nur RS-232-Version) |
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

Falls jemand leihweise eine Zentrale zur Verfügung stellt, wird die nötige Schnittstelle gerne implementiert.
