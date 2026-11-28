# Programmierer
Im Hauptbildschirm kann man über das Icon ![](../menu_program.png) zum Programmierer gelangen. Das Icon wird nur angezeigt, wenn mindestens eine konfigurierte Zentrale die Decoder-Programmierung unterstützt.

## Direkt
In dieser Lasche können die Konfigurationsvariablen (CV) von Decodern gelesen und geschrieben werden.

### Zentrale
Unterstützen mehrere Zentralen die Programmierung, so muss die Zentrale ausgewählt werden, mit der programmiert werden soll.

### Modus
Es werden nur die Modi angezeigt, die von der ausgewählten Zentrale unterstützt werden:

DCC direkt (Programmiergleis, alle Decoder): DCC Decoder auf dem Programmiergleis werden byteweise programmiert.

DCC Seite (Programmiergleis, alle Decoder): Programmiermodus für ältere DCC Decoder auf dem Programmiergleis.

DCC Register (Programmiergleis, alle Decoder): Programmiermodus für sehr alte DCC Decoder auf dem Programmiergleis.

DCC POM Lokomotive (Hauptgleis): Ein DCC Lokdecoder wird auf dem Hauptgleis programmiert (Programming on the main). Die Adresse des Decoders muss angegeben werden.

DCC POM Zubehörartikel (Hauptgleis): Ein DCC Zubehördecoder wird auf dem Hauptgleis programmiert. Die Adresse des Decoders muss angegeben werden.

Märklin Motorola (Programmiergleis, alle Decoder): Märklin Motorola Decoder auf dem Programmiergleis werden programmiert. Diese Decoder können nur geschrieben, nicht gelesen werden.

Märklin Motorola POM (Hauptgleis): Ein Märklin Motorola Decoder wird auf dem Hauptgleis programmiert. Die Adresse des Decoders muss angegeben werden. Diese Decoder können nur geschrieben, nicht gelesen werden.

Märklin mfx (Programmier- und Hauptgleis): Ein mfx Decoder wird programmiert. Die Adresse des Decoders, die CV (0 bis 1023) und der Index (0 bis 63) müssen angegeben werden.

### Adresse
Die Adresse des Decoders. Wird nur bei den POM Modi und bei mfx angezeigt.

### CV
Die Nummer der Konfigurationsvariable, die gelesen oder geschrieben werden soll.

### Index
Der Index der Konfigurationsvariable. Wird nur bei mfx angezeigt.

### Wert
Der Wert (0 bis 255), der gelesen wurde oder geschrieben werden soll. Der Wert kann als Zahl oder bitweise mit den Checkboxen eingegeben werden. Neben dem Wert wird die hexadezimale Darstellung angezeigt.

Mit den Knöpfen "schreiben" und "lesen" wird der Wert in den Decoder geschrieben bzw. aus dem Decoder gelesen. Die Knöpfe werden nur angezeigt, wenn die Zentrale im ausgewählten Modus das Schreiben bzw. Lesen unterstützt.

## mfx
Diese Lasche wird nur angezeigt, wenn eine Zentrale die mfx Programmierung unterstützt. Nach Eingabe der Adresse des mfx Decoders liest der Knopf "lesen" den Hersteller, das Produkt und den Namen des Decoders.
