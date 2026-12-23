# Konfiguration der Fahrstraßen
Im Hauptbildschirm kann man über das Icon ![](../menu_route.png) zur Konfiguration der Fahrstrassen gelangen.

## Grundlagen
### Manueller Betrieb
Im manuellen Betrieb können Fahrstrassen dazu verwendet werden mehrere Elemente mit einem Klick zu schalten. Die zu schaltenden Elemente können Weichen, Signale und Zubehörartikel sein.

### Automatischer Betrieb
Im automatischen Betrieb sind Fahrstrassen ein zentrales Element. Züge fahren immer von einem Startgleis zu einem Zielgleis. Alle Elemente dazwischen (Weichen, Signale, Gleise und Zubehörartikel) müssen dabei auch eingetragen werden (Lasche "Beim Einstellen"), damit diese für diesen Zug reserviert wird und von anderen Zügen nicht mehr verwendet werden kann. Wenn der Zug das Zielgleis erreicht hat werden das Startgleis und alle Elemente dazwischen wieder fregegeben und können von da an von einem anderen Zug beansprucht werden.

Im automatischen Betrieb ist es auch möglich Elemente zu schalten, wenn der Zug das Zielgleis erreicht hat (Lasche "Beim Auflösen").

## Basisdaten
![](routes_basics_de.png)

### Name
Jede Fahrstrasse benötigt einen eindeutigen Namen. Wird kein eindeutiger Name vergeben, so wird ein eindeutiger Name gewählt oder der Name wird mit einer Nummer ergänzt um ihn eindeutig zu machen.

### Wartezeit zwischen Teilnehmern (ms)
Die in den Laschen "Beim Einstellen" und "Beim Auflösen" eingetragenen Elemente dürfen nicht alle gleichzeitig geschaltet werden. Die Zeit sollte so gewählt werden, dass eine einzelne Weiche umgelaufen ist, bevor die nächste Weiche geschaltet wird, damit immer nur eine Weiche gleichzeitig Strom verbraucht. Bei Magnetartikeln kann die Zeit relativ kurz gewählt werden (ca. 100ms), bei motorischen Weichenantrieben oder Servos sollte die Umlaufzeit dieser berücksichtigt werden (je nach Modell und Decoder-Einstellung bis ca. 1s).

## Beim Einstellen
![](routes_atlock_de.png)

Hier können Weichen, Signale, Zubehörartikel, Gleise, Lokfunktionen, Fahrtrichtung der Lok, weitere Fahrstrassen, Pausen, der Booster und Zähler hinzugefügt werden.

Im manuellen Betrieb, wenn die Fahrstrasse mit einem Mausklick ausgelöst wird, werden Weichen, Signale und Zubehörartikel gemäss dem angegebenen Status ausgelöst. Auf die eingetragenen Gleise und Lokfunktionen hat eine manuelle Auslösung keinen Einfluss.

Im automatischen Betrieb, wenn die Fahrstrasse von der Lokomotive selbst ausgelöst wird, werden alle Elemente reserviert. Ab dann können die Elemente weder von einer anderen Fahrstrasse beansprucht werden, noch manuell gestellt werden. Anschliessend werden die Elemente entsprechend dem angegebenen Status gestellt. Wenn die Lokomotive das Zielgleis erreicht hat, werden die Elemente wieder freigegeben und können ab dann wieder von anderen Fahrstrassen beansprucht und manuell geschaltet werden.

Die Elemente werden in der aufgelisteten Reihenfolge ausgeführt. Die Reihenfolge kann mit den Pfeiltasten geändert werden. Folgende Elemente stehen zur Verfügung:

Weiche, Signal: Die Weiche oder das Signal wird in den ausgewählten Zustand gestellt.

Zubehörartikel: Der Zubehörartikel wird ein- oder ausgeschaltet.

Gleis: Das Gleis wird mit der ausgewählten Ausrichtung für den Zug reserviert.

Fahrstrasse: Die ausgewählte Fahrstrasse wird ebenfalls ausgeführt.

Lokomotive: Die ausgewählte Funktion der Lokomotive wird ein- oder ausgeschaltet oder für 0.5s, 1s, 1.5s oder 2s eingeschaltet. Anstelle einer Funktionsnummer kann auch ein Funktionssymbol ausgewählt werden. Dann wird die Funktion mit diesem Symbol verwendet.

Ausrichtung: Die Fahrtrichtung der Lokomotive wird auf links oder rechts gestellt oder gewechselt.

Pause: RailControl wartet die eingegebene Zeit (0.1s bis 60s), bevor das nächste Element ausgeführt wird.

Booster: Der Booster wird ein- oder ausgeschaltet.

Zähler: Der Zähler wird erhöht oder reduziert. Zähler stehen nur in der Lasche "Beim Einstellen" zur Verfügung.

## Beim Auflösen
![](routes_atunlock_de.png)

Hier können dieselben Elemente wie in der Lasche "Beim Einstellen" hinzugefügt werden, ausser Zähler.

**Im manuellen Betrieb, wenn die Fahrstrasse mit einem Mausklick ausgelöst wird, werden die eingetragenen Elemente nicht berücksichtigt.**

Im automatischen Betrieb, wenn die Fahrstrasse von der Lokomotive selbst ausgelöst wird und die Lokomotive das Zielgleis erreicht hat, werden alle eingetragenen Elemente entsprechend ihrem Status geschaltet. Zu beachten ist, dass die beim einlaufen der Fahrstrasse reservierten Elemente automatisch wieder freigegeben werden. Damit bleibt die Liste üblicherweise leer.

## Bedingungen
Hier können Weichen, Signale, Zubehörartikel und Rückmelder mit einem Zustand hinzugefügt werden. Die Fahrstrasse kann nur ausgeführt werden, wenn alle Elemente den angegebenen Zustand haben, zum Beispiel wenn ein Rückmelder frei ist oder eine Weiche auf gerade steht. Ist keine Bedingung eingetragen, so kann die Fahrstrasse immer ausgeführt werden.

## Position
![](routes_position_de.png)

### Sichtbar
Eine Fahrstrasse kann auf dem Gleisbildstellpult angezeigt werden oder eben nicht. Fahrstrassen die ausschliesslich für den automatischen Betrieb benötigt werden, können deshalb ausgeblendet werden. Nur Fahrstrassen die manuell ausgelöst werden sollten sichtbar sein.

Wenn die Fahrstrasse nicht sichtbar sein soll, werden die folgenden Eingabefelder ausgeblendet.

### Position X
Die Position des Elements in Quadraten ab dem linken Rand des Gleisbildes. Es wird bei null angefangen zu zählen.

### Position Y
Die Position des Elements in Quadraten ab dem oberen Rand des Gleisbildes. Es wird bei null angefangen zu zählen.

Elemente können im Gleisbild mit der Maus verschoben werden, während die Ctrl-Taste (Cmd unter macOS) gedrückt wird. Ctrl+Klick wählt ein Element aus oder hebt die Auswahl auf. Ziehen mit gedrückter Ctrl-Taste auf einer leeren Stelle im Gleisbild zeichnet ein Rechteck; alle Elemente, deren Mittelpunkt darin liegt, werden zur Auswahl hinzugefügt. Wird ein ausgewähltes Element verschoben, werden alle ausgewählten Elemente gemeinsam verschoben. Würde eines der Elemente ein anderes Element überdecken, wird nichts verschoben. Esc oder ein Klick auf eine leere Stelle im Gleisbild hebt die Auswahl auf.

### Schicht
Die Schicht auf der das Element sichtbar sein soll.

## Automode
![](routes_automode_de.png)

### Automode
Wenn die Fahrstrasse im automatischen Betrieb eingesetzt werden soll, dann kann dies hier ausgewählt werden.

Wenn die Fahrstrasse nur im manuellen Betrieb eingesetzt werden soll, werden die folgenden Eingabefelder ausgeblendet.

### Startgleis
Ein Zug fährt immer von einem Startgleis aus, welches hier angegeben werden muss. Ebenso muss die Fahrtrichtung angegeben werden in welcher der Zug das Startgleis verlässt.

### Zielgleis
Ein Zug fährt immer bis zum Zielgleis, welches hier angegeben werden muss. Ebenso muss die Fahrtrichtung angegeben werden in welcher der Zug das Zielgleis erreicht.

### Geschwindigkeit
Die Geschwindigkeit, mit der der Zug die Fahrstrasse befahren soll. So kann z.B. mit reduzierter Geschwindigkeit über ablenkende Weichen gefahren werden.

### Folgefahrstrasse
Legt fest, wie der Zug weiterfährt, wenn er das Zielgleis erreicht hat:

keine: Der Zug hält auf dem Zielgleis an und wird in den manuellen Betrieb versetzt.

Wähle automatisch: RailControl sucht eine passende Fahrstrasse ab dem Zielgleis.

Eine Fahrstrasse: Der Zug fährt auf dieser Fahrstrasse weiter, sofern sie reserviert werden kann.

### Reduziere Geschwindigkeit bei
Wenn dieser Rückmelder erreicht wird, reduziert RailControl die Geschwindigkeit der Lokomotive, sofern nicht eine nachfolgende Fahrstrasse bereits eingestellt ist. Dieser Rückmelder ist fakultativ. Neben dem Rückmelder kann eine Verzögerung (0s bis 60s) eingegeben werden. Dann wird die Geschwindigkeit erst nach dieser Verzögerung reduziert.

### Schleichgeschwindigkeit bei
Wenn dieser Rückmelder erreicht wird, reduziert RailControl die Geschwindigkeit der Lokomotive auf die Schleichgeschwindigkeit, sofern nicht eine nachfolgende Fahrstrasse bereits eingestellt ist. Dieser Rückmelder ist fakultativ. Auch hier kann eine Verzögerung eingegeben werden.

### Anhalten bei
Wenn dieser Rückmelder erreicht wird, stoppt RailControl die Lokomotive, sofern nicht eine nachfolgende Fahrstrasse bereits eingestellt ist. Dieser Rückmelder ist obligatorisch. Auch hier kann eine Verzögerung eingegeben werden.

### Überfahrt bei
Wenn dieser Rückmelder erreicht wird, stellt RailControl den Strom ab, sofern nicht eine nachfolgende Fahrstrasse bereits eingestellt ist. Dieser Rückmelder ist als zusätzlicher Schutz gedacht, dass ein Zug nicht versehentlich zu weit fährt. Dieser Rückmelder ist fakultativ.

### Erlaubte Pendelzüge
Alle Züge: Alle Züge können diese Fahrstrasse benutzen.

Keine Wendezüge: Wendezüge dürfen diese Fahrstrasse nicht benutzen.

Nur Wendezüge: Wendezüge können diese Fahrstrasse benutzen.

### Erlaubte Antriebe
Damit können gewisse Fahrten ausgeschlossen werden, wie zum Beispiel, dass Elektrolokomotiven nicht auf nicht elektrifizierten Strecken verkehren und Dampflokomotiven nicht auf die U-Bahn-Gleise geleitet werden. Es können mehrere Antriebe ausgewählt werden (alle, Dampf, Diesel, Gas, elektrisch, Wasserstoff, Akku, anderer Antrieb).

### Erlaubte Zugtypen
Damit können Einschränkungen gemacht werden, welche Zugtypen auf welchen Fahrstrassen verkehren dürfen. Zum Beispiel sollten Personenzüge in den Personenbahnhof einfahren und Güterzüge in den Güterbahnhof geleitet werden. Es können mehrere Zugtypen ausgewählt werden. "Alle Personenzüge" und "Alle Güterzüge" umfassen alle Personen- bzw. Güterzugtypen.

### Minimale Zuglänge
Die minimale Zuglänge, damit ein Zug diese Fahrstrasse benutzen darf. Die Zuglänge kann bei der Lokomotive eingestellt werden.

### Maximale Zuglänge
Die maximale Zuglänge, damit ein Zug diese Fahrstrasse benutzen darf. Die Zuglänge kann bei der Lokomotive eingestellt werden.

### Wartezeit nach Auflösen (s)
Nachdem der Zug das Zielgleis erreicht hat, kann eine Wartezeit in Sekunden erzwungen werden. Wird 0 eingetragen, so muss der Zug nicht warten und kann direkt die nächste Fahrstrasse befahren.

