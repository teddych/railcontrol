# Konfiguration der Mehrfachtraktionen
RailControl unterstützt Mehrfachtraktion. Dabei wird vorausgesetzt, dass die Lokomotiven bei gleicher Fahrstufe gleich schnell fahren. Auch sollten nur Lokomotiven mit einem Protokoll mit absoluter Fahrtrichtung und gleich vielen Fahrstufen verwendet werden. Märklin Motorola 1 unterstützt die absolute Fahrtrichtung nicht.

Im Hauptbildschirm kann man über das Icon ![](../menu_multipleunit.png) zur Konfiguration der Mehrfachtraktionen gelangen. Alternativ kann bei der ausgewählten Mehrfachtraktion das Icon ![](../menu_settings.png) gewählt werden.

## Basisdaten
![](multipleunits_basics_de.png)

### Name
Der Name einer Mehrfachtraktion ist eine eindeutige Identifikation. Derselbe Name kann nur ein Mal vergeben werden.

### Zentrale
"Unabhängig der Zentrale" bedeutet, dass RailControl die Mehrfachtraktion selbst steuert und alle Befehle an die Lokomotiven weiterleitet. Zusätzlich werden die Zentralen angezeigt, die Mehrfachtraktionen unterstützen (z.B. Märklin CS2/CS3). Unterstützt keine konfigurierte Zentrale Mehrfachtraktionen, so ist "Unabhängig der Zentrale" die einzige Auswahl.

### Import aus der Zentrale
Hat die Zentrale eine eigene Datenbank mit Mehrfachtraktionen (z.B. Märklin CS2/CS3) und hat RailControl diese gelesen, so werden die noch nicht verknüpften Mehrfachtraktionen in der Liste der Mehrfachtraktionen mit dem Knopf "Importieren" angezeigt. Importiert werden der Name, die Funktionen und die Lokomotiven der Mehrfachtraktion. Die Lokomotiven der Mehrfachtraktion müssen vorher importiert werden; Lokomotiven, die in RailControl nicht existieren, werden nicht hinzugefügt.

### Z21 Server Adresse
Dieses Feld wird nur angezeigt, wenn der Z21 Server in railcontrol.conf aktiviert ist (`z21server = true`). Mit dieser Adresse steuern Z21 Clients wie die Z21 App oder die WLANmaus die Mehrfachtraktion. Eine Mehrfachtraktion hat keine eigene Digital-Adresse. Wird 0 eingegeben, so wird die interne Standardadresse 3 verwendet. Deshalb sollte eine Adresse eingegeben werden, die von keiner Lokomotive verwendet wird.

### Zuglänge
Die Länge des Zuges, vorzugsweise in cm. Dies wird im automatischen Betrieb verwendet um zu entscheiden, ob ein Zug eine Fahrstrasse oder ein Zielgleis benutzen darf.

### Zugtyp
Der Typ des Zuges. Dies wird im automatischen Betrieb verwendet um zu entscheiden, ob ein Zug eine Fahrstrasse benutzen darf. Die möglichen Werte sind dieselben wie bei den Lokomotiven.

## Funktionen
![](multipleunits_functions_de.png)

Je nach Decoder können einer Lokomotive bis zu 32 Funktionen zugeordnet werden. Gezählt wird immer ab null. Die geschalteten Funktionen werden an alle zur Mehrfachtraktion gehörenden Lokomotiven weitergeleitet.

### Typ
RailControl kennt folgende Funktionstypen: deaktiviert, die Dauerfunktion und die Momentfunktion.

Eine deaktivierte Funktion wird nicht verwendet und nicht angezeigt.

Die Dauerfunktion kann mit einem Klick eingeschaltet werden und mit einem zweiten Klick wieder ausgeschaltet werden. Für Licht, Fahrgeräusch, Rangiergang und weitere langandauernde Aktionen sollte dies gewählt werden.

Die Momentfunktion ist für die Dauer des Klicks aktiv. Dies ist für kurze Aktionen wie Horn, Entkuppeln, Sprachansagen oder Kransteuerung sinnvoll.

### Symbol
In RailControl stehen diverse Symbole zur Auswahl.


## Mehrfachtraktion
![](multipleunits_multipleunits_de.png)

Einer Mehrfachtraktion können mehrere andere Lokomotiven zugeordnet werden, welche sich danach identisch verhalten.

## Automatikbetrieb
![](multipleunits_automode_de.png)

### Wendezug
Wenn der Zug in beide Richtungen fahren kann ist dies ein Wende- oder Pendelzug. Im Automatikbetrieb kann RailControl die Fahrtrichtung eines Wendezuges wechseln. Ist Wendezug nicht angewählt, so lässt RailControl den Zug nur in der Ursprünglichen Fahrtrichtung weiterfahren.

### Maximale Geschwindigkeit
Die maximale Geschwindigkeit des Zuges kann hier eingestellt werden. Diese gilt dann auch für den manuellen Betrieb, jedoch nicht wenn die Geschwindigkeit von der Zentrale aus schneller gestellt wird.

### Reisegeschwindigkeit
Dies ist die Geschwindigkeit, mit der im Automatikbetrieb üblicherweise gefahren wird.

### Reduzierte Geschwindigkeit
Die reduzierte Geschwindigkeit wird eingestellt, wenn im Automatikbetrieb der erste Rückmelder der Fahrstrasse erreicht wird.

### Kriechgeschwindigkeit
Die Kriechgeschwindigkeit wird im Automatikbetrieb eingestellt, wenn der zweite Rückmelder der Fahrstrasse erreicht wird.

