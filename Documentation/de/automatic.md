# Automatikbetrieb
## Grundprinzip
Ein Zug fährt immer auf einer Fahrstrasse. Eine Fahrstrasse startet auf einem Gleis und endet auf einem anderen Gleis. Auf jedem Gleis darf sich immer nur ein Zug befinden. Ein Zug darf erst losfahren, wenn RailControl die Fahrstrasse und damit das Zielgleis für ihn reservieren konnte. Erreicht der Zug das Zielgleis, wird das Startgleis wieder freigegeben und kann von einem anderen Zug benutzt werden.

Damit RailControl einen Zug automatisch fahren lassen kann, werden folgende Elemente benötigt:

### Lokomotive
Die Lokomotive muss in RailControl erfasst sein und RailControl muss wissen, auf welchem Gleis sie steht. Dazu wird die Lokomotive auf dem Startgleis gesetzt (Mit linker Maustaste auf Gleis->Lokomotive setzen).

### Gleise
Jedes Gleis, auf dem ein Zug anhalten kann, muss als Gleis erfasst werden. Gleise, die nur zur Darstellung des Gleisbilds dienen (z.B. Kurven oder Verbindungsstücke), werden für den Automatikbetrieb nicht benötigt.

Es muss immer mindestens ein Gleis mehr vorhanden sein, als Züge im Automatikbetrieb unterwegs sind. Ansonsten findet kein Zug ein freies Zielgleis und die Züge blockieren sich gegenseitig. Je mehr freie Gleise vorhanden sind, desto flüssiger ist der Betrieb.

### Rückmelder
Jedes Zielgleis benötigt mindestens einen Rückmelder, der dem Gleis zugeordnet ist (Mit rechter Maustaste auf Gleis->Gleis bearbeiten->Rückmelder). Nur so weiss RailControl, wann der Zug das Zielgleis erreicht hat. Der Rückmelder muss im Gleisbild nicht sichtbar sein.

### Fahrstrassen
Für jede Fahrt von einem Gleis zu einem anderen Gleis wird eine Fahrstrasse benötigt. In der Lasche "Automode" wird Folgendes eingetragen:

- Automode aktiviert
- Startgleis mit der Fahrtrichtung, in der der Zug das Startgleis verlässt
- Zielgleis mit der Fahrtrichtung, in der der Zug ins Zielgleis einfährt
- Mindestens ein Rückmelder "Anhalten bei". Dies ist ein Rückmelder des Zielgleises.

Eine Fahrstrasse gilt nur in eine Richtung. Soll ein Zug auch in die Gegenrichtung fahren, wird eine weitere Fahrstrasse benötigt.

Sämtliche Elemente zwischen dem Start- und dem Zielgleis – insbesondere alle Weichen mit der benötigten Stellung, aber auch Gleise, auf denen ein anderer Zug stehen könnte – müssen in der Lasche "Beim Einstellen" eingetragen werden. Damit werden diese Elemente für den Zug reserviert und richtig gestellt.

Gibt es ab einem Gleis mehrere mögliche Fahrstrassen, wählt RailControl selbständig eine Fahrstrasse, deren Zielgleis frei ist.

### Signale
Im Gegensatz zum Vorbild haben Signale bei einer Modellbahn keine relevante Bedeutung, denn RailControl steuert die Lokomotiven direkt. Signale sind deshalb optional. Sie können einem Gleis zugeordnet und in der Lasche "Beim Einstellen" der Fahrstrasse auf "Fahrt" gestellt werden. Signale, die dem Startgleis zugeordnet sind, werden automatisch wieder auf "Halt" gestellt, sobald der Zug das Startgleis verlassen hat und dieses freigegeben wird.

### Beispiele
Im Verzeichnis `Examples` befinden sich drei Beispiele, die mit dem Startparameter `--import` importiert werden können:

- `railcontrol.automode_basics_1.sql`: Ein Kreis mit drei Gleisen A, B und C und den Fahrstrassen A-B, B-C und C-A. Ein Zug fährt im Kreis.
- `railcontrol.automode_basics_2.sql`: Ein Kreis mit vier Gleisen A1, B, C und D. Zwei Züge fahren gleichzeitig im Kreis. Da immer mindestens ein Gleis frei ist, können sich die Züge nicht blockieren.
- `railcontrol.automode_basics_3.sql`: Wie Beispiel 2, aber zusätzlich mit einem Bahnhof mit den zwei Gleisen A1 und A2. Die beiden Weichen werden in den Fahrstrassen A1-B, A2-B, D-A1 und D-A2 in der Lasche "Beim Einstellen" gestellt. Ab Gleis D wählt RailControl selbständig, ob der Zug nach A1 oder nach A2 fährt.

In allen Beispielen ist jedem Gleis ein unsichtbarer Rückmelder und ein Signal zugeordnet. Jede Fahrstrasse hält beim Rückmelder des Zielgleises an und stellt das Signal des Startgleises auf "Fahrt".

## Schnellanleitung

1. Lokomotive erstellen (Menüleiste->Lokomotiven)
2. Startgleis erstellen (Mit rechter Maustaste auf Layout->Gleis hinzufügen)
3. Rückmelder für Zielgleis erstellen (Mit rechter Maustaste auf Layout->Rückmelder hinzufügen) (Es kann auch ein nicht sichtbarer Rückmelder sein)
4. Zielgleis erstellen (Mit rechter Maustaste auf Layout->Gleis hinzufügen)
5. Das Zielgleis mit mindestens einem Rückmelder konfigurieren (Mit rechter Maustaste auf Gleis->Gleis bearbeiten->Rückmelder)
6. Fahrstrasse erstellen (Mit rechter Maustaste auf Layout->Fahrstrasse hinzufügen) (Es kann auch eine nicht sichtbare Fahrstrasse sein)
7. Die Fahrstrasse mit Start- und Zielgleis sowie einem Stop-Rückmelder konfigurieren (Mit rechter Maustaste auf Rückmelder->Rückmelder bearbeiten->Automatik)
8. Allenfalls Fahrstrasse mit weiteren Komponenten wie Weichen konfigurieren (Mit rechter Maustaste auf Rückmelder->Rückmelder bearbeiten->Relationen)
9. Lokomotive auf Startgleis stellen (physisch auf der Anlage)
10. Lokomotive setzen (Mit linker Maustaste auf Gleis->Lokomotive setzen)
11. Lokomotive starten (Mit linker Maustaste auf Gleis->Lokomotive starten oder auf Menu->grünes Signal um alle Lokomotiven zu starten)

