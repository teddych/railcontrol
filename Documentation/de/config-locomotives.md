# Konfiguration der Lokomotiven
Jede Lokomotive auf der Modellbahn muss in RailControl korrekt konfiguriert werden, damit diese gesteuert werden kann.

Im Hauptbildschirm kann man über das Icon ![](../menu_loco.png) zur Konfiguration der Lokomotiven gelangen. Alternativ kann bei der ausgewählten Lokomotive das Icon ![](../menu_settings.png) gewählt werden.

## Basisdaten
![](locomotives_basics_de.png)

### Name
Der Name einer Lokomotive ist eine eindeutige Identifikation. Derselbe Name kann nur ein Mal vergeben werden. Einige Zentralen verwenden den Namen auch als eindeutige Identifikation zur Synchronisation der Lokomotiv-Datenbank (z.B. Märklin CS2/CS3).

### Zentrale
Sind mehrere Zentralen an RailControl konfiguriert, so muss die Zentrale ausgewählt werden, mir der die Lokomotive gesteuert werden soll. Ist nur eine Zentrale konfiguriert  so wird das Auswahlfeld nicht angezeigt.

### Name in der Datenbank der Zentrale
Dieses Feld wird nur angezeigt, wenn die Zentrale eine eigene Lokomotiv-Datenbank hat (z.B. Märklin CS2/CS3, ESU EcOS) und RailControl diese eingelesen hat. Hier kann die Lokomotive aus der Datenbank der Zentrale ausgewählt werden, die mit dieser Lokomotive verknüpft werden soll.

### Protokoll
Unterstützt eine Zentrale mehr als ein Digital-Protokoll, so muss das Protokoll ausgewählt werden, mit der die Lokomotive gesteuert werden soll. Unterstützt die Zentrale nur ein Protokoll, so wird das Auswahlfeld nicht angezeigt.

### Adresse
Die Digital-Adresse, mit der die Lokomotive gesteuert werden soll. Lokomotiven mit der Adresse 0 sind rein virtuell und können auf der Anlage nicht angesteuert werden.

### Z21 Server Adresse
Dieses Feld wird nur angezeigt, wenn der Z21 Server in railcontrol.conf aktiviert ist (`z21server = true`). Mit dieser Adresse steuern Z21 Clients wie die Z21 App oder die WLANmaus die Lokomotive. Sie kann von der Digital-Adresse abweichen. Wird 0 eingegeben, so wird die Digital-Adresse verwendet.

### Zuglänge
Die Länge des Zuges, vorzugsweise in cm. Dies wird im automatischen Betrieb verwendet um zu entscheiden, ob ein Zug eine Fahrstrasse oder ein Zielgleis benutzen darf.

### Antrieb
Der Antrieb des Zuges des Vorbilds. Dies wird im automatischen Betrieb verwendet um zu entscheiden, ob ein Zug eine Fahrstrasse benutzen darf. Mögliche Werte sind: unbekannter Antrieb, Dampf, Diesel, Gas, elektrisch, Wasserstoff, Akku und anderer Antrieb.

### Zugtyp
Der Typ des Zuges. Dies wird im automatischen Betrieb verwendet um zu entscheiden, ob ein Zug eine Fahrstrasse benutzen darf. Mögliche Werte sind: unbekannter Zugtyp, internationaler und nationaler Hochgeschwindigkeitszug, EuroCity, InterCity, internationaler und nationaler Nachtzug, InterRegio, RegioExpress, Regionalzug, S-Bahn, U-Bahn, historischer Zug, Extrazug, Personenzug mit Güterbeförderung, Langdistanzgüterzug, lokaler Güterzug, Blockzug/Ganzzug, Güterzug mit Traktor, Express Güterzug, Güterzug mit Personenbeförderung, Lösch- oder Rettungszug, Bauzug, Leerzug, Lokzug, Reinigungszug und anderer Zugtyp.

### Bild
Hier kann ein Bild der Lokomotive hochgeladen werden. Es wird im Steuerbereich der Lokomotive angezeigt. RailControl skaliert das Bild mit ImageMagick. Ist ImageMagick nicht installiert, so wird das Bild unskaliert gespeichert.

## Funktionen
![](locomotives_functions_de.png)

Je nach Decoder können einer Lokomotive bis zu 32 Funktionen zugeordnet werden. Gezählt wird immer ab null.

### Typ
RailControl kennt folgende Funktionstypen: deaktiviert, die Dauerfunktion und die Momentfunktion.

Eine deaktivierte Funktion wird nicht verwendet und nicht angezeigt.

Die Dauerfunktion kann mit einem Klick eingeschaltet werden und mit einem zweiten Klick wieder ausgeschaltet werden. Für Licht, Fahrgeräusch, Rangiergang und weitere langandauernde Aktionen sollte dies gewählt werden.

Die Momentfunktion ist für die Dauer des Klicks aktiv. Dies ist für kurze Aktionen wie Horn, Entkuppeln, Sprachansagen oder Kransteuerung sinnvoll.

### Symbol
In RailControl stehen diverse Symbole zur Auswahl.

## Automatikbetrieb
![](locomotives_automode_de.png)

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

