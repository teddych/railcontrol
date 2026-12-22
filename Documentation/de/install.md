# Installieren

## Windows

RailControl für Windows kann auf der [Download](https://www.railcontrol.org/index.php/de/download-de "Download-Seite")-Seite heruntergeladen werden. Die vorkompilierte Version ist nicht immer auf dem neuesten veröffentlichten Stand. Die neuesten Funktionen sind dann möglicherweise noch nicht verfügbar. Es wird empfohlen, stattdessen die Entwicklerversion zu installieren (siehe [Entwicklerversion](#entwicklerversion)).

Unter Windows muss beachtet werden, dass RailControl in einem Unterverzeichnis entpackt wird. z.B. ist D:\\ nicht zulässig, D:\\Modellbahn\\ hingegen ist in Ordnung.

**Hinweis: Es wird empfohlen, auch unter Windows die Entwicklerversion zu installieren.**

## Debian GNU/Linux

Ab Debian GNU/Linux 13 "trixie" ist RailControl in der Paketverwaltung von Debian enthalten. Mit folgendem Befehl wird RailControl installiert:

```
sudo apt install railcontrol
```

**Hinweis:** Debian-spezifische Dokumentation befindet sich im Verzeichnis
`/usr/share/doc/railcontrol`.

## Andere Betriebssysteme

Für alle weiteren Systeme stehen keine vorkompilierten Versionen zur Verfügung. RailControl kann aus dem Source-Code auf allen POSIX-Umgebungen selbst kompiliert werden. Siehe dazu den nächsten Abschnitt [Entwicklerversion](#entwicklerversion).

## Entwicklerversion

Wenn die aktuellste Entwicklerversion verwendet werden soll, muss die Entwicklerversion von [GitHub RailControl](https://github.com/teddych/railcontrol) verwendet werden. Der Source-Code ist unter der [GPLv3](https://www.gnu.org/licenses/gpl-3.0.html) Open-Source-Lizenz freigegeben.

Die Entwicklerversion wird jeweils auf folgenden Systemen getestet:

- Windows mit Cygwin
- Ubuntu Linux
- macOS

RailControl sollte auf allen POSIX-Systemen kompilierbar sein, auf denen ein GCC- oder Clang-Compiler installiert ist.

### Windows

RailControl ist auf eine POSIX-Umgebung angewiesen. Windows bietet dies von Haus aus nicht an, jedoch kann eine POSIX-Umgebung in Form von [Cygwin](https://www.cygwin.com/) nachgerüstet werden. Um die benötigten Entwickler-Werkzeuge mitzuinstallieren, müssen folgende Pakete zusätzlich ausgewählt werden:

```
gcc-g++
make
git
libsqlite3-devel
zlib-devel
ImageMagick
```

Nach der Installation von Cygwin kann in einem Cygwin-Terminal der Quellcode geholt werden:

```
git clone https://github.com/teddych/railcontrol.git
```

Der Quellcode ist nun im Verzeichnis railcontrol. In dieses Verzeichnis muss nun gewechselt werden:

```
cd railcontrol
```

Nun kann RailControl kompiliert werden:

```
make
```

Anschließend ist die Datei railcontrol.exe zu starten.

Dieter hat eine [ausführliche Schritt-für-Schritt-Anleitung](https://www.railcontrol.org/forum/download/file.php?id=93) erstellt.

#### Aktualisieren

Ein Update kann folgendermaßen durchgeführt werden:

```
git pull
make
```

#### Cygwin in 32-Bit

Cygwin gibt es zwar noch in einer 32-Bit-Variante, diese wird jedoch nur noch mit niedriger Priorität betreut. RailControl sollte auch auf der 32-Bit-Version noch voll funktionsfähig sein. Jedoch wird dies unsererseits nicht generell unterstützt.

### Linux bzw. POSIX-Umgebung

Auf Debian-basierten Systemen können die nötigen Entwickler-Werkzeuge in einem Terminal folgendermaßen installiert werden (je nach Distribution kann dies etwas abweichen):

```
sudo apt-get install g++ binutils make git libsqlite3-dev zlib1g-dev imagemagick
```

Nach der Installation der Entwickler-Werkzeuge kann der Quellcode geholt werden:

```
git clone https://github.com/teddych/railcontrol.git
```

Der Quellcode ist nun im Verzeichnis railcontrol. In dieses Verzeichnis muss nun gewechselt werden:

```
cd railcontrol
```

Nun kann RailControl kompiliert werden:

```
make
```

Anschließend ist die Datei railcontrol zu starten:

```
./railcontrol
```

#### Aktualisieren

Ein Update kann folgendermaßen durchgeführt werden:

```
git pull
make
```

### macOS

Die nötigen Entwickler-Werkzeuge können in einem Terminal folgendermaßen installiert werden:

```
sudo xcode-select --install
```

SQLite, zlib und ImageMagick können mit [Homebrew](https://brew.sh/) installiert werden:

```
brew install sqlite zlib imagemagick
```

Nach der Installation der Entwickler-Werkzeuge kann der Quellcode geholt werden:

```
git clone https://github.com/teddych/railcontrol.git
```

Der Quellcode ist nun im Verzeichnis railcontrol. In dieses Verzeichnis muss nun gewechselt werden:

```
cd railcontrol
```

Nun kann RailControl kompiliert werden:

```
make
```

Anschließend ist die Datei railcontrol zu starten:

```
./railcontrol
```

#### Aktualisieren

Ein Update kann folgendermaßen durchgeführt werden:

```
git pull
make
```

## Konfigurations-Datei
Im ausgepackten Archiv befindet sich eine Vorlage der Konfigurations-Datei (railcontrol.conf.dist). Diese wird beim ersten Start von RailControl nach railcontrol.conf kopiert. Üblicherweise ist es nicht nötig darin Einstellungen zu ändern.

## Argumente beim Programmstart
RailControl kann direkt vom Windows-Explorer, von einem Linux-Explorer oder von der Kommandozeile aus gestartet werden.

Wenn RailControl von der Kommandozeile aus gestartet wird stehen verschiedene Optionen zur Verfügung, mit denen RailControl gestartet werden kann:

::: {.arguments}
| Kurz | Lang | Beschreibung |
|---|---|---|
| | `--config=ConfigFile` | Lese die Konfigurationsdatei mit dem Namen ConfigFile. (Standard ConfigFile: railcontrol.conf) |
| `-d` | `--daemonize` | Dämonisiere RailControl: RailControl läuft als Dämon im Hintergrund und die Kommandozeile steht sofort wieder zur Verfügung. Impliziert -s. |
| | `--logfile=LogFile` | Schreibe eine Log-Datei mit dem Namen LogFile (Standard LogFile: railcontrol.log). Wenn keine Log-Datei gewünscht ist, dann muss LogFile leer gelassen werden. |
| `-h` | `--help` | Zeige eine Hilfe in Englisch an |
| | `--import=ImportFile` | Ersetze vor dem Start den Inhalt der Datenbank mit dem Inhalt von ImportFile. ImportFile muss eine von RailControl exportierte Datei sein. |
| `-s` | `--silent` | Unterdrücke jegliche Ausgaben in der Konsole. Die Log-Datei wird trotzdem geschrieben. |
:::

Mit `--daemonize` wird RailControl von der Kommandozeile gelöst: Der gestartete Prozess beendet sich sofort, während RailControl ohne Ein- und Ausgaben in der Konsole im Hintergrund weiterläuft. Das ist z.B. sinnvoll, um RailControl beim Hochfahren des Computers automatisch zu starten. Als Dämon kann RailControl nicht mit der Taste `q` beendet werden, sondern über die Weboberfläche oder mit einem Signal (z.B. `kill`).

Die Log-Datei wird in jedem Fall geschrieben, auch mit `--silent` und `--daemonize`. Nur mit einem leeren `--logfile=` wird keine Log-Datei geschrieben.

## Import einer Datenbank
Eine in den [allgemeinen Einstellungen](#datenbank) exportierte Datenbank kann mit dem Startparameter `--import=ImportFile` importiert werden. Der Import erfolgt, bevor die Daten geladen werden, RailControl startet also direkt mit den importierten Daten.

- Existiert noch keine Datenbank, wird eine neue erstellt und die Daten werden importiert.
- Ist die bestehende Datenbank nicht leer, wird vor dem Import eine Sicherungskopie mit dem Namen &lt;dbfilename&gt;.beforeimport.&lt;Zeitstempel&gt; erstellt.
- Der Inhalt der Datenbank wird vollständig ersetzt. Es sind nur INSERT-Befehle in die Tabellen von RailControl erlaubt.
- Schlägt der Import fehl, bleibt die Datenbank unverändert, eine Fehlermeldung wird in der Konsole und in der Log-Datei ausgegeben und RailControl startet nicht.

