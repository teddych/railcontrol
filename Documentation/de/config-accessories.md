# Konfiguration der Zubehörartikel
Im Hauptbildschirm kann man über das Icon ![](../menu_accessory.png) zur Konfiguration des Zubehörartikels gelangen.

## Basisdaten
![](accessoryedit_main_de.png)

### Name
Jeder Zubehörartikel benötigt einen eindeutigen Namen. Wird kein eindeutiger Name vergeben, so wird ein eindeutiger Name gewählt oder der Name wird mit einer Nummer ergänzt um ihn eindeutig zu machen.

### Typ
Der Typ bestimmt das Symbol, das im Gleisbild angezeigt wird. Auf das Schaltverhalten hat er keinen Einfluss:

standard: Ein Quadrat.

gerade: Ein Quadrat auf einem geraden Gleis.

gebogen: Ein Quadrat auf einem gebogenen Gleis.

Entkuppler: Ein Entkuppler auf einem geraden Gleis.

Licht: Eine Lampe.

Licht in Haus: Ein Haus mit einer Lampe.

Strassenlaterne: Eine Strassenlaterne.

Raute: Ein auf der Spitze stehendes Quadrat.

Raute gerade: Ein auf der Spitze stehendes Quadrat auf einem geraden Gleis.

Raute gebogen: Ein auf der Spitze stehendes Quadrat auf einem gebogenen Gleis.

Dreieck gerade: Ein gleichseitiges Dreieck auf einem geraden Gleis.

### Anschluss
ein-ein: Jeder Decoder hat einen roten und einen grünen Anschluss. Beim Anklicken des Zubehörartikels wird der eine oder der andere Anschluss aktiviert und nach der Schaltzeit wieder deaktiviert.

beim Drücken: Beim Anklicken des Zubehörartikels wird der ausgewählte Anschluss aktiviert und beim Loslassen der Maustaste wieder deaktiviert.

ein-aus: Beim Anklicken des Zubehörartikels wird der ausgewählte Anschluss aktiviert und beim zweiten Anklicken wieder deaktiviert. Einige Zentralen und Decoder können diesen Modus nicht verarbeiten, insbesondere Z21, EcOS und DCC-EX.

Bei beim Drücken und ein-aus muss neben der Adresse der Anschluss (rot oder grün) ausgewählt werden.

### Zentrale
Sind mehrere Zentralen an RailControl konfiguriert, so muss die Zentrale ausgewählt werden, mit der die Weiche geschaltet werden soll. Ist nur eine Zentrale konfiguriert so wird das Auswahlfeld nicht angezeigt.

### Name in der Datenbank der Zentrale
Dieses Feld wird nur angezeigt, wenn die Zentrale eine eigene Zubehör-Datenbank hat (z.B. ESU ECoS, Märklin CS1) und RailControl diese eingelesen hat. Hier kann der Zubehörartikel aus der Datenbank der Zentrale ausgewählt werden, der mit diesem Zubehörartikel verknüpft werden soll.

### Protokoll
Unterstützt eine Zentrale mehr als ein Digital-Protokoll, so muss das Protokoll ausgewählt werden, mit der die Weiche geschaltet werden soll. Unterstützt die Zentrale nur ein Protokoll, so wird das Auswahlfeld nicht angezeigt.

### Adresse
Die Digital-Adresse, mit der die  Weiche geschaltet werden soll. Zubehörartikel mit der Adresse 0 sind rein virtuell und können auf der Anlage nicht angesteuert werden.

### Schaltzeit (ms)
Alle Magnetartikel müssen nach dem eigentlichen Schaltvorgang wieder ausgeschaltet werden. Bei neueren Magnetartikeln reichen dazu 100ms, ältere und trägere Magnetartikel erfordern manchmal 250ms. Manche Zentralen schalten selbständig mit einem dort konfigurierten Wert wieder aus, dann kann hier 0ms angegeben werden. Je nach verwendetem Weichenantriebstyp bzw. Weichendecoder kann auf den Ausschaltvorgang verzichtet werden. Dies betrifft insbesondere viele Servo- und Motorweichenantriebe und den entsprechenden Decodern.

### Invertiert
Wenn die Weichenanschlüsse am Decoder vertauscht angeschlossen sind können die Anschlüsse in RailControl virtuell zurückgetauscht werden.

### Z21 Server Adresse
Dieses Feld wird nur angezeigt, wenn der Z21 Server in railcontrol.conf aktiviert ist (`z21server = true`). Mit dieser Adresse schalten Z21 Clients wie die Z21 App oder die WLANmaus den Zubehörartikel. Sie kann von der Digital-Adresse abweichen. Wird 0 eingegeben, so wird die Digital-Adresse verwendet.

## Position
![](accessoryedit_position_de.png)

### Position X
Die Position des Elements in Quadraten ab dem linken Rand des Gleisbildes. Es wird bei null angefangen zu zählen. Ist ein Element grösser als ein Quadrat ist das Quadrat oben links relevant für die Zählung.

### Position Y
Die Position des Elements in Quadraten ab dem oberen Rand des Gleisbildes. Es wird bei null angefangen zu zählen. Ist ein Element grösser als ein Quadrat ist das Quadrat oben links relevant für die Zählung.

Elemente können im Gleisbild mit der Maus verschoben werden, während die Ctrl-Taste (Cmd unter macOS) gedrückt wird. Ctrl+Klick wählt ein Element aus oder hebt die Auswahl auf. Ziehen mit gedrückter Ctrl-Taste auf einer leeren Stelle im Gleisbild zeichnet ein Rechteck; alle Elemente, deren Mittelpunkt darin liegt, werden zur Auswahl hinzugefügt. Wird ein ausgewähltes Element verschoben, werden alle ausgewählten Elemente gemeinsam verschoben. Würde eines der Elemente ein anderes Element überdecken, wird nichts verschoben. Esc oder ein Klick auf eine leere Stelle im Gleisbild hebt die Auswahl auf.

### Schicht
Die Schicht auf der das Element sichtbar sein soll.

### Drehung
Die Elemente können jeweils in 90 Grad Schritten gedreht werden.

Elemente können im Gleisbild mit einem Klick gedreht werden, während die Shift-Taste gedrückt wird.

