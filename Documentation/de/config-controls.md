# Konfiguration der Zentralen
Im Hauptbildschirm kann man über das Icon ![](../menu_control.png) zur Konfiguration der Zentralen gelangen:

![](control_list_de.png)

Im obigen Beispiel ist bereits eine Zentrale mit dem Namen "Meine Zentrale" angelegt worden.

Unten gibt es einen Button "Neu", damit kann eine weitere Zentrale angelegt werden.

Üblicherweise ist pro Modelleisenbahn lediglich eine Zentrale vorhanden und zu erfassen. Bei großen Anlagen können auch mehrere Zentralen erfasst werden, so dass die Steuerung der Lokomotiven, der Zubehörartikel und der Rückmelder getrennt werden kann.

## Daten einer Zentrale

### Name
Jede Zentrale benötigt einen eindeutigen Namen.

### Typ
Der Typ der Zentrale. Je nach ausgewähltem Typ werden die für die Verbindung benötigten Felder angezeigt (z.B. IP-Adresse, serielle Schnittstelle oder Rückmelder-Intervall). Die Details sind in den Kapiteln der einzelnen Zentralen beschrieben.

## Unterstützte Zentralen
RailControl unterstützt zur Zeit folgende Zentralen:

* Arduino 	DCC-EX (formerly DCC++EX formerly DCC++)
* CAN-Digital-Bahn 	[CC-Schnitte 2.1](#cc-schnitte)
* Digikeijs 	DR5000
* ESU 	ECoS/Central Station Reloaded (beta)
* Fleischmann 	[Twin-Center](#fleischmann-twin-center)
* LDT 	[HSI-88 RS232](#hsi-88-rs232)
* KM-1 	System Control 7
* LokStoreDigital 	LoDi-Rektor (beta)
* Märklin 	Central Station 1 (beta)
* Märklin 	[Central Station 2/3 with TCP (new)](#märklin-central-station-23-cs23-mit-tcp-neu)
* Märklin 	[Central Station 2/3 with UDP (old)](#märklin-central-station-23-cs23-mit-udp-alt)
* Märklin 	[Interface 6050/6051](#märklin-interface-60506051)
* OpenDCC 	[OpenDCC Z1](#opendcc-z1)
* Roco 	[Z21/z21](#roco-z21)
* Tams 	[MasterControl](#tams-mastercontrol)
* Tams 	[MasterControl 2](#tams-mastercontrol-2)
* Tams 	[RedBox](#tams-redbox)
* Uhlenbrock 	Adapter 63120
* Uhlenbrock 	Adapter 63820
* Uhlenbrock 	[Intellibox](#uhlenbrock-intellibox)
* Uhlenbrock 	Intellibox II
* Virtual Command Station: Eine virtuelle Zentrale ohne Hardware zum Testen von RailControl.

