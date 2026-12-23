# Konfiguration der Schichten
Im Hauptbildschirm kann man über das Icon ![](../menu_layer.png) zur Konfiguration der Schichten gelangen. Damit können mehrere Schichten erstellt und bearbeitet werden, zwischen denen ausgewählt werden kann.

Auf der rechten Seite des Bildschirmes kann ein Gleisbild der Modelleisenbahn konfiguriert und angezeigt werden. Dabei können Gleise, Weichen, Signale und Rückmelder erfasst, bearbeitet und bedient werden.

Mit der rechten Maustaste auf einen leeren Bereich im Gleisbild können zusätzliche Elemente an diesem Ort hinzugefügt werden:

![](config_layers_de.png)

## Elemente verschieben und drehen
Elemente können direkt im Gleisbild mit der Maus verschoben und gedreht werden:

| Aktion | Ergebnis |
|---|---|
| Shift + Klick | Dreht das Element um 90 Grad. |
| Ctrl + Klick (Cmd + Klick unter macOS) | Wählt das Element aus oder hebt die Auswahl auf. Ausgewählte Elemente werden mit einem gestrichelten Rahmen markiert. |
| Ctrl + Ziehen (Cmd + Ziehen unter macOS) | Verschiebt das Element. Ist das Element ausgewählt, werden alle ausgewählten Elemente gemeinsam verschoben. |
| Ctrl + Ziehen auf einer leeren Stelle (Cmd + Ziehen unter macOS) | Zeichnet ein Auswahlrechteck. Alle Elemente, deren Mittelpunkt im Rechteck liegt, werden zur Auswahl hinzugefügt. |
| Ctrl + Shift + Klick (Cmd + Shift + Klick unter macOS) | Ändert ein Gleis in den nächsten Typ. |
| Ctrl + Alt + Shift + Klick (Cmd + Option + Shift + Klick unter macOS) | Ändert ein Gleis in den vorherigen Typ. Einige Betriebssysteme verwenden Alt + Klick für andere Zwecke; in diesem Fall Ctrl + Shift + Klick mehrmals verwenden. |
| Esc | Bricht ein laufendes Verschieben oder Auswahlrechteck ab. Sonst wird die Auswahl aufgehoben. |
| Klick auf eine leere Stelle | Hebt die Auswahl auf. |

Ohne Ctrl-Taste können Elemente nicht verschoben werden. Ein normaler Klick bedient also nur das Element.

Beim Verschieben mehrerer Elemente werden zuerst alle neuen Positionen geprüft. Würde eines der Elemente ein nicht verschobenes Element überdecken oder das Gleisbild verlassen, wird nichts verschoben und eine Fehlermeldung angezeigt.

Elemente können nur auf normalen Schichten verschoben werden, nicht auf den Rückmelderschichten.

Wird der Typ eines Gleises geändert und passt der neue Typ nicht an die aktuelle Position, wird der darauffolgende Typ verwendet. Kurven und einseitige Tunnel erhalten die Länge 1, Kreuzungen die Länge 2. Alle anderen Typen behalten die aktuelle Länge.

