# Konfiguration der Signale
Im Hauptbildschirm kann man über das Icon ![](../menu_signal.png) zur Konfiguration der Signale gelangen.

## Basisdaten
![](signaledit_main_de.png)

### Name
Jedes Signal benötigt einen eindeutigen Namen. Wird kein eindeutiger Name vergeben, so wird ein eindeutiger Name gewählt oder der Name wird mit einer Nummer ergänzt um ihn eindeutig zu machen.

### Ausrichtung
Obsolet. Wird nur noch angezeigt, wenn das Signal als Start oder Ziel konfiguriert war. Wird in künftigen Versionen ganz entfernt werden.

Bitte dieses Signal in der Fahrstrasse mit einem Gleis ersetzen und dieses Signal dem Gleis assoziieren.

### Typ
RailControl kennt folgende Signaltypen:

Einfach links: Dieses Signal kennt lediglich die beiden Fahrbegriffe "Halt" und "Fahrt". Es ist links vom Gleis angeordnet.

Einfach rechts: Dieses Signal kennt lediglich die beiden Fahrbegriffe "Halt" und "Fahrt". Es ist rechts vom Gleis angeordnet.

Schweizer Zwergsignal: Das Schweizer Zwergsignal kennt die Fahrbegriffe "Halt", "Fahrt" und "Vorsicht". Siehe auch: [Schweizer Zwergsignal](https://de.wikipedia.org/wiki/Zwergsignal)

Schweizer L Hauptsignal: Das Schweizer L Hauptsignal kennt die Fahrbegriffe "Halt", "Fahrt", "40 km/h", "60 km/h", "90 km/h" und "Kurze Fahrt". Siehe auch: [Schweizer Signalsystem L](https://de.wikipedia.org/wiki/Signalsystem_L)

Schweizer L Vorsignal: Das Schweizer L Vorsignal kündigt den Fahrbegriff des folgenden Hauptsignals an. Es kennt die Fahrbegriffe "Halt erwarten", "Fahrt erwarten", "40 km/h erwarten", "60 km/h erwarten" und "90 km/h erwarten".

Schweizer N Hauptsignal: Das Schweizer N Hauptsignal kennt die Fahrbegriffe "Halt", "Fahrt" und die Geschwindigkeiten von "40 km/h" bis "120 km/h" in Schritten von 10 km/h. Zusätzlich kündigt es den Fahrbegriff des folgenden Signals mit den Fahrbegriffen "Halt erwarten" und "40 km/h erwarten" bis "120 km/h erwarten" an. Siehe auch: [Schweizer Signalsystem N](https://de.wikipedia.org/wiki/Signalsystem_N)

Deutsches Ks: Das Deutsche Ks kennt die Fahrbegriffe "Halt", "Fahrt", "Halt erwarten", "Rangieren", "Vorsichtssignal Zs 7" und "Dunkel". Siehe auch: [Deutsches Signalsystem Ks](https://de.wikipedia.org/wiki/Ks-Signalsystem)

Deutsches H/V Hauptsignal: Das Deutsche H/V Hauptsignal kennt die Fahrbegriffe "Halt", "Fahrt", "Langsamfahrt" und "Rangieren". Siehe auch: [Deutsches Signalsystem H/V](https://de.wikipedia.org/wiki/H/V-Signalsystem)

Deutsches Sperrsignal: Das Deutsche Sperrsignal kennt lediglich die beiden Fahrbegriffe "Halt" und "Fahrt".

### Länge
Obsolet. Wird nur noch angezeigt, wenn das Signal als Start oder Ziel konfiguriert war. Wird in künftigen Versionen ganz entfernt werden.

Bitte dieses Signal in der Fahrstrasse mit einem Gleis ersetzen und dieses Signal dem Gleis assoziieren.

### Zentrale
Sind mehrere Zentralen an RailControl konfiguriert, so muss die Zentrale ausgewählt werden, mit der das Signal geschaltet werden soll. Ist nur eine Zentrale konfiguriert so wird das Auswahlfeld nicht angezeigt.

### Name in der Datenbank der Zentrale
Dieses Feld wird nur angezeigt, wenn die Zentrale eine eigene Zubehör-Datenbank hat (z.B. ESU ECoS, Märklin CS1) und RailControl diese eingelesen hat. Hier kann das Signal aus der Datenbank der Zentrale ausgewählt werden, das mit diesem Signal verknüpft werden soll.

### Protokoll
Unterstützt eine Zentrale mehr als ein Digital-Protokoll, so muss das Protokoll ausgewählt werden, mit der das Signal geschaltet werden soll. Unterstützt die Zentrale nur ein Protokoll, so wird das Auswahlfeld nicht angezeigt.

### Basisadresse
Die Digital-Basisadresse, mit der das Signal geschaltet werden soll. Unter "Adressen" können die Adressen der einzelnen Fahrbegriffe genau angegeben werden. Die Basisadresse ist jedoch die tiefste Adresse, die dort angegeben werden kann. Signale mit der Basisadresse 0 sind rein virtuell und können auf der Anlage nicht angesteuert werden.

### Schaltzeit (ms)
Alle Magnetartikel müssen nach dem eigentlichen Schaltvorgang wieder ausgeschaltet werden. Bei neueren Magnetartikeln reichen dazu 100ms, ältere und trägere Magnetartikel erfordern manchmal 250ms. Manche Zentralen schalten selbständig mit einem dort konfigurierten Wert wieder aus, dann kann hier 0ms angegeben werden. Je nach verwendetem Weichenantriebstyp bzw. Weichendecoder kann auf den Ausschaltvorgang verzichtet werden. Dies betrifft insbesondere viele Servo- und Motorweichenantriebe und den entsprechenden Decodern.

### Invertiert
Wenn die Signalanschlüsse am Decoder vertauscht angeschlossen sind können die Anschlüsse in RailControl virtuell zurückgetauscht werden.

### Z21 Server Adresse
Dieses Feld wird nur angezeigt, wenn der Z21 Server in railcontrol.conf aktiviert ist (`z21server = true`). Mit dieser Adresse schalten Z21 Clients wie die Z21 App oder die WLANmaus das Signal. Sie kann von der Basisadresse abweichen. Wird 0 eingegeben, so wird die Basisadresse verwendet.

## Adressen
![](signaledit_addresses_de.png)

Je nach ausgewähltem Signaltype unter "Basisdaten" werden hier die möglichen Fahrbegriffe des Signals angezeigt. Für jeden möglichen Fahrbegriff kann eine Adresse ausgewählt werden, basierend auf der Basisadresse unter . Als Standard werden die Adressen aufsteigend vergeben.

## Position
![](signaledit_position_de.png)

### Position X
Die Position des Element in Quadraten ab dem linken Rand des Gleisbildes. Es wird bei null angefangen zu zählen. Ist ein Element grösser als ein Quadrat ist das Quadrat oben links relevant für die Zählung.

### Position Y
Die Position des Element in Quadraten ab dem oberen Rand des Gleisbildes. Es wird bei null angefangen zu zählen. Ist ein Element grösser als ein Quadrat ist das Quadrat oben links relevant für die Zählung.

Elemente können im Gleisbild mit der Maus verschoben werden, während die Ctrl-Taste (Cmd unter macOS) gedrückt wird. Ctrl+Klick wählt ein Element aus oder hebt die Auswahl auf. Ziehen mit gedrückter Ctrl-Taste auf einer leeren Stelle im Gleisbild zeichnet ein Rechteck; alle Elemente, deren Mittelpunkt darin liegt, werden zur Auswahl hinzugefügt. Wird ein ausgewähltes Element verschoben, werden alle ausgewählten Elemente gemeinsam verschoben. Würde eines der Elemente ein anderes Element überdecken, wird nichts verschoben. Esc oder ein Klick auf eine leere Stelle im Gleisbild hebt die Auswahl auf.

### Schicht
Die Schicht auf der das Element sichtbar sein soll.

### Drehung
Die Elemente können jeweils in 90 Grad Schritten gedreht werden.

Elemente können im Gleisbild mit einem Klick gedreht werden, während die Shift-Taste gedrückt wird.

## Rückmelder
Obsolet. Wird nur noch angezeigt, wenn schon Rückmelder konfiguriert waren. Wird in künftigen Versionen ganz entfernt werden.

Bitte dieses Signal in der Fahrstrasse mit einem Gleis ersetzen und dieses Signal dem Gleis assoziieren.

## Automode
Obsolet. Wird nur noch angezeigt, wenn das Signal als Start oder Ziel konfiguriert war. Wird in künftigen Versionen ganz entfernt werden.

Bitte dieses Signal in der Fahrstrasse mit einem Gleis ersetzen und dieses Signal dem Gleis assoziieren.

