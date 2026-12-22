# Instalación

## Windows

Se puede descargar RailControl para Windows de la página [Download](https://www.railcontrol.org/index.php/es/download-es). La versión precompilada no siempre corresponde a la última versión publicada. Por eso es posible que las funciones más recientes aún no estén disponibles. Se recomienda instalar en su lugar la versión de desarrollo (véase [Versión de desarrollo](#versión-de-desarrollo)).

En Windows se tiene que extraer el archivo en una subcarpeta. D:\\ no vale, D:\\Modelismo está bien.

**Nota: También en Windows se recomienda instalar la versión de desarrollo.**

## Debian GNU/Linux

Desde Debian GNU/Linux 13 "trixie", RailControl está incluido en el gestor de paquetes de Debian. Se puede instalar con el siguiente comando:

```
sudo apt install railcontrol
```

**Nota:** La documentación específica de Debian se encuentra en el directorio
`/usr/share/doc/railcontrol`.

## Otros sistemas operativos

Para todos los demás sistemas no hay versiones precompiladas disponibles. RailControl se puede compilar a partir del código fuente en cualquier entorno POSIX. Véase la siguiente sección [Versión de desarrollo](#versión-de-desarrollo).

## Versión de desarrollo

Si se quiere usar la versión de desarrollo más reciente, hay que usar la versión de desarrollo de [GitHub RailControl](https://github.com/teddych/railcontrol). El código fuente se publica bajo la licencia de código abierto [GPLv3](https://www.gnu.org/licenses/gpl-3.0.html).

La versión de desarrollo se prueba en los siguientes sistemas:

- Windows con Cygwin
- Ubuntu Linux
- macOS

RailControl debería poder compilarse en todos los sistemas POSIX que tengan instalado un compilador GCC o Clang.

### Windows

RailControl necesita un entorno POSIX. Windows no lo ofrece de serie, pero se puede añadir un entorno POSIX con [Cygwin](https://www.cygwin.com/). Para instalar también las herramientas de desarrollo necesarias, hay que seleccionar adicionalmente los siguientes paquetes:

```
gcc-g++
make
git
libsqlite3-devel
zlib-devel
ImageMagick
```

Después de instalar Cygwin, se puede obtener el código fuente en un terminal de Cygwin:

```
git clone https://github.com/teddych/railcontrol.git
```

El código fuente se encuentra ahora en la carpeta railcontrol. Hay que cambiar a esta carpeta:

```
cd railcontrol
```

Ahora se puede compilar RailControl:

```
make
```

A continuación se puede iniciar el archivo railcontrol.exe.

Dieter ha escrito una [guía detallada paso a paso](https://www.railcontrol.org/forum/download/file.php?id=93) (en alemán).

#### Actualizar

Se puede actualizar de la siguiente manera:

```
git pull
make
```

#### Cygwin de 32 bits

Cygwin todavía existe en una variante de 32 bits, pero solo se mantiene con baja prioridad. RailControl debería seguir funcionando completamente en la versión de 32 bits. Sin embargo, no le damos soporte general.

### Linux o entorno POSIX

En sistemas basados en Debian se pueden instalar las herramientas de desarrollo necesarias en un terminal de la siguiente manera (según la distribución puede variar un poco):

```
sudo apt-get install g++ binutils make git libsqlite3-dev zlib1g-dev imagemagick
```

Después de instalar las herramientas de desarrollo, se puede obtener el código fuente:

```
git clone https://github.com/teddych/railcontrol.git
```

El código fuente se encuentra ahora en la carpeta railcontrol. Hay que cambiar a esta carpeta:

```
cd railcontrol
```

Ahora se puede compilar RailControl:

```
make
```

A continuación se puede iniciar el archivo railcontrol:

```
./railcontrol
```

#### Actualizar

Se puede actualizar de la siguiente manera:

```
git pull
make
```

### macOS

Las herramientas de desarrollo necesarias se pueden instalar en un terminal de la siguiente manera:

```
sudo xcode-select --install
```

SQLite, zlib e ImageMagick se pueden instalar con [Homebrew](https://brew.sh/):

```
brew install sqlite zlib imagemagick
```

Después de instalar las herramientas de desarrollo, se puede obtener el código fuente:

```
git clone https://github.com/teddych/railcontrol.git
```

El código fuente se encuentra ahora en la carpeta railcontrol. Hay que cambiar a esta carpeta:

```
cd railcontrol
```

Ahora se puede compilar RailControl:

```
make
```

A continuación se puede iniciar el archivo railcontrol:

```
./railcontrol
```

#### Actualizar

Se puede actualizar de la siguiente manera:

```
git pull
make
```

## Fichero de la configuración
En el archivo extraído hay una plantilla de archivo de configuración (railcontrol.conf.dist). Durante el primer inicio de RailControl, la plantilla se copia a railcontrol.conf. Normalmente no es necesario cambiar nada en el archivo de configuración.

## Argumentos de inicio
RailControl puede ser iniciado de Windows-Explorer, de un Linux-Explorer o de la línea de comando.

Si RailControl está iniciado de la línea de comando hay algunas opciones disponibles:

::: {.arguments}
| Corto | Largo | Descripción |
|---|---|---|
| | `--config=ConfigFile` | Lee el archivo de configuración con el nombre ConfigFile (ConfigFile por defecto: railcontrol.conf) |
| `-d` | `--daemonize` | Ejecuta RailControl como daemon: RailControl se ejecuta en segundo plano y la línea de comando queda disponible inmediatamente. Implica -s. |
| | `--logfile=LogFile` | Escribe un archivo de registro con el nombre LogFile (LogFile por defecto: railcontrol.log). Si no se requiere un archivo de registro, LogFile tiene que estar vacío. |
| `-h` | `--help` | Muestra una ayuda en inglés |
| | `--import=ImportFile` | Reemplaza antes de iniciar el contenido de la base de datos con el contenido de ImportFile. ImportFile tiene que ser un archivo exportado por RailControl. |
| `-s` | `--silent` | Omite escribir en la consola. El archivo de registro se escribe de todos modos. |
:::

Con `--daemonize` RailControl se separa de la línea de comando: el proceso iniciado termina inmediatamente, mientras RailControl sigue ejecutándose en segundo plano sin entrada ni salida en la consola. Esto es útil p.ej. para iniciar RailControl automáticamente al arrancar el ordenador. Como daemon RailControl no se puede parar con la tecla `q`, sino a través de la interfaz web o con una señal (p.ej. `kill`).

El archivo de registro se escribe en todo caso, también con `--silent` y `--daemonize`. Solamente con un `--logfile=` vacío no se escribe ningún archivo de registro.

## Importación de una base de datos
Una base de datos exportada en las [opciones generales](#base-de-datos) se puede importar con el argumento de inicio `--import=ImportFile`. La importación se hace antes de cargar los datos, así RailControl inicia directamente con los datos importados.

- Si no existe ninguna base de datos, se crea una nueva y se importan los datos.
- Si la base de datos existente no está vacía, antes de importar se crea una copia de seguridad con el nombre &lt;dbfilename&gt;.beforeimport.&lt;timestamp&gt;.
- El contenido de la base de datos se reemplaza por completo. Sólo se permiten sentencias INSERT en las tablas de RailControl.
- Si la importación falla, la base de datos no se modifica, se escribe un mensaje de error en la consola y en el archivo de registro y RailControl no se inicia.

