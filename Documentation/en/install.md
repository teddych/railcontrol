# Installation

## Windows

RailControl for Windows can be downloaded on the [Download](https://www.railcontrol.org/index.php/en/download-en)-page. The precompiled version is not always up to date with the latest release. The newest features might therefore not yet be available. It is recommended to install the development version instead (see [Development version](#development-version)).

On Windows the archive has to be extracted in a subdirectory. For example D:\\ is not allowed, D:\\ModelRailway\\ is OK.

**Note: It is recommended to install the development version on Windows as well.**

## Debian GNU/Linux

Since Debian GNU/Linux 13 "trixie" RailControl is included in the package management of Debian. To install, execute the following command in a terminal:

```
sudo apt install railcontrol
```

**Note:** Debian-specific documentation is located in the directory
`/usr/share/doc/railcontrol`.

## Other operating systems

For all other systems no precompiled versions are available. RailControl can be compiled from the source code on any POSIX environment. See the next section [Development version](#development-version).

## Development version

If the latest development version should be used, the development version from [GitHub RailControl](https://github.com/teddych/railcontrol) has to be used. The source code is released under the [GPLv3](https://www.gnu.org/licenses/gpl-3.0.html) open source license.

The development version is tested on the following systems:

- Windows with Cygwin
- Ubuntu Linux
- macOS

RailControl should be compilable on all POSIX systems with a GCC or Clang compiler installed.

### Windows

RailControl depends on a POSIX environment. Windows does not provide this out of the box, but a POSIX environment can be added with [Cygwin](https://www.cygwin.com/). To install the required development tools as well, the following packages have to be selected additionally:

```
gcc-g++
make
git
libsqlite3-devel
zlib-devel
ImageMagick
```

After installing Cygwin, the source code can be fetched in a Cygwin terminal:

```
git clone https://github.com/teddych/railcontrol.git
```

The source code is now in the directory railcontrol. Change into this directory:

```
cd railcontrol
```

Now RailControl can be compiled:

```
make
```

Afterwards the file railcontrol.exe can be started.

Dieter has written a [detailed step-by-step guide](https://www.railcontrol.org/forum/download/file.php?id=93) (in German).

#### Updating

An update can be done as follows:

```
git pull
make
```

#### Cygwin in 32-bit

Cygwin is still available in a 32-bit variant, but it is only maintained with low priority. RailControl should still be fully functional on the 32-bit version. However, this is not generally supported by us.

### Linux or POSIX environment

On Debian-based systems the required development tools can be installed in a terminal as follows (depending on the distribution this may differ slightly):

```
sudo apt-get install g++ binutils make git libsqlite3-dev zlib1g-dev imagemagick
```

After installing the development tools, the source code can be fetched:

```
git clone https://github.com/teddych/railcontrol.git
```

The source code is now in the directory railcontrol. Change into this directory:

```
cd railcontrol
```

Now RailControl can be compiled:

```
make
```

Afterwards the file railcontrol can be started:

```
./railcontrol
```

#### Updating

An update can be done as follows:

```
git pull
make
```

### macOS

The required development tools can be installed in a terminal as follows:

```
sudo xcode-select --install
```

SQLite, zlib and ImageMagick can be installed with [Homebrew](https://brew.sh/):

```
brew install sqlite zlib imagemagick
```

After installing the development tools, the source code can be fetched:

```
git clone https://github.com/teddych/railcontrol.git
```

The source code is now in the directory railcontrol. Change into this directory:

```
cd railcontrol
```

Now RailControl can be compiled:

```
make
```

Afterwards the file railcontrol can be started:

```
./railcontrol
```

#### Updating

An update can be done as follows:

```
git pull
make
```

## Configuration-File
In the extracted archive there is a template of the configuration file (railcontrol.conf.dist). At first start of RailControl it will be copied to railcontrol.conf. Usually it is not needed to change any settings in the config file.

## Startup arguments
RailControl can be started from Windows-Explorer, from a Linux-Explorer or from the command line terminal.

If RailControl is started from the command line there are some options available:

::: {.arguments}
| Short | Long | Description |
|---|---|---|
| | `--config=ConfigFile` | Read config file with file name ConfigFile (default ConfigFile: railcontrol.conf) |
| `-d` | `--daemonize` | Daemonize RailControl: RailControl runs in the background as a daemon and the command line is available again immediately. Implies -s. |
| | `--logfile=LogFile` | Write a logfile to file LogFile (default LogFile: railcontrol.log). If no logfile is required LogFile has to be empty. |
| `-h` | `--help` | Show help with argument descriptions |
| | `--import=ImportFile` | Replace the content of the database with the content of ImportFile before starting. ImportFile has to be a file exported by RailControl. |
| `-s` | `--silent` | Omit writing to console. The logfile is written anyway. |
:::

With `--daemonize` RailControl is detached from the command line: the started process ends immediately, while RailControl continues to run in the background without console input and output. This is useful e.g. to start RailControl automatically when the computer boots. As a daemon RailControl can not be stopped with the key `q`, but via the web interface or with a signal (e.g. `kill`).

The logfile is written in any case, also with `--silent` and `--daemonize`. Only with an empty `--logfile=` no logfile is written.

## Import of a database
A database exported in the [general settings](#database) can be imported with the startup argument `--import=ImportFile`. The import is done before the data is loaded, so RailControl starts directly with the imported data.

- If no database exists, a new one is created and the data is imported.
- If the existing database is not empty, a backup with the name &lt;dbfilename&gt;.beforeimport.&lt;timestamp&gt; is created before importing.
- The content of the database is replaced completely. Only INSERT statements into the tables of RailControl are allowed.
- If the import fails, the database remains unchanged, an error message is written to the console and to the logfile and RailControl does not start.

