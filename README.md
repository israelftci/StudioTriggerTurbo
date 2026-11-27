# Studio Trigger Turbo

Plugin que convierte audio en mensajes MIDI de batería. Escucha la señal de una pista, por
ejemplo un bombo o una caja grabados, y cada golpe que pasa el umbral se convierte en una
nota MIDI con el canal y el número de nota que se elijan. Sirve para disparar samplers,
baterías electrónicas y sintetizadores desde audio ya grabado.

Trabaja en mono o en estéreo y no tiene interfaz propia: usa la ventana genérica del host,
así que todos los controles aparecen con nombre y valor como cualquier otro parámetro.

![Studio Trigger Turbo abierto en Ardour](recursos/StudioTriggerTurbo.png)

Autoría:

- Creado por Israel Torres para Aliento Studio.
- Contacto: alientostd@gmail.com
- Sitio: https://alientostudio.com
- Versión: 1.0.0
- Formatos: VST3 y CLAP en Linux, Windows y macOS.

## Los controles

- **Open Threshold (dB)**: nivel que tiene que pasar la señal para disparar una nota, de
  menos 60 a 6 dB. Su valor por omisión es menos 17.
- **Close Threshold (dB)**: nivel por debajo del cual el disparador se vuelve a armar, de
  menos 60 a 6 dB. Su valor por omisión es menos 18.
- **Retrigger Interval (ms)**: tiempo mínimo entre dos notas, de 0 a 200 milisegundos. Su
  valor por omisión es 30. Evita notas repetidas por un solo golpe.
- **Original Signal Mix (%)**: mezcla de la señal original con la salida del plugin, de 0 a
  100. Su valor por omisión es 0, para dejar pasar solo las notas.
- **MIDI Channel**: canal MIDI de las notas generadas, de 1 a 16. Su valor por omisión es 10,
  que es el canal de percusión general.
- **MIDI Note**: número de nota MIDI que se genera, de 0 a 127. Su valor por omisión es 69.
- **Peak Detection Interval (ms)**: ventana de detección de picos, de 1 a 7 milisegundos. Su
  valor por omisión es 1.
- **Trigger Align (ms)**: adelanto o atraso del disparo respecto al golpe, de menos 5 a más 5
  milisegundos. Su valor por omisión es 1. Sirve para compensar el retardo del sampler.
- **Multiplier**: cantidad de notas que se envían por cada golpe, de 1 a 3. Su valor por
  omisión es 1.
- **Min Velocity**: velocidad mínima de las notas generadas, de 0 a 127. Su valor por omisión
  es 0.
- **Max Velocity**: velocidad máxima de las notas generadas, de 0 a 127. Su valor por omisión
  es 127.

Los valores se guardan en la sesión del host y se pueden automatizar. En la interfaz los
números se muestran enteros; los cálculos internos trabajan en precisión doble.

## Cómo está organizado el código

El proyecto está partido en un núcleo de audio y una envoltura por formato. El núcleo no
incluye cabeceras de ningún formato y las envolturas no hacen el análisis de la señal.

- `StudioTriggerTurbo.h`: declaración de la clase, parámetros y estado del disparador.
- `StudioTriggerTurboProc.cpp`: análisis de la señal y generación de la información de
  disparo.
- `StudioTriggerTurboVST3.cpp`: envoltura de VST3 y salida de eventos MIDI.
- `StudioTriggerTurboCLAP.cpp`: envoltura de CLAP y salida de eventos MIDI.
- `CMakeLists.txt`: construcción de los dos formatos según el sistema.
- `LICENSE`: texto de la licencia.

## Dependencias que hay que instalar

El repositorio trae solo el código. Cada persona consigue sus dependencias por su cuenta.

- **SDK de VST3**, versión 3.8.1.
- **Cabecera de CLAP**, versión 1.2.10.
- **CMake**, versión 3.25 o superior.
- **Compilador de C++17**: GCC o Clang en Linux, MSVC en Windows, Clang de Xcode en macOS.

No se requiere ninguna otra biblioteca. El plugin no usa frameworks de interfaz ni
dependencias de audio de terceros.

## Dónde se acomodan las dependencias

El archivo de construcción busca las dependencias en una carpeta llamada `Dependencias`
que debe quedar al lado de la carpeta donde está el código, es decir, un nivel arriba. Si
se trabaja con la estructura completa del proyecto, la distribución queda así:

```
NombreDelProyecto/
├── Codigo Fuente/
│   └── recursos/         (imágenes que usa este README)
├── Dependencias/
│   ├── clap/             (cabecera de CLAP, versión 1.2.10)
│   ├── vst3sdk/          (SDK de VST3, versión 3.8.1)
│   └── build/            (carpeta de compilación, se crea sola)
└── Binarios/             (aquí quedan los archivos ya compilados)
```

Si se clona el repositorio tal cual, conviene crear una carpeta contenedora, clonar dentro
de ella con el nombre `Codigo Fuente` y crear `Dependencias` como carpeta hermana. Así
queda la misma estructura y no hay que tocar nada del código:

```
mkdir StudioTriggerTurbo
cd StudioTriggerTurbo
git clone https://github.com/israelftci/StudioTriggerTurbo.git "Codigo Fuente"
mkdir Dependencias
```

De la cabecera de CLAP se necesita la carpeta `include` completa dentro de
`Dependencias/clap`. Del SDK de VST3 se necesita el contenido completo del SDK dentro de
`Dependencias/vst3sdk`, sin recortar carpetas.

## Compilación en Linux

Con las dependencias ya colocadas, desde la carpeta del proyecto:

```
cmake -S "Codigo Fuente" -B Dependencias/build -DCMAKE_BUILD_TYPE=Release
cmake --build Dependencias/build -j4
```

La compilación produce dos archivos:

- El paquete `Studio Trigger Turbo.vst3` dentro de `Dependencias/build`.
- El archivo `Studio Trigger Turbo.clap` dentro de `Dependencias/build/CLAP`.

Si no aparecen a la vista, se localizan con:

```
find Dependencias/build -name "*.vst3" -o -name "*.clap"
```

## Compilación en Windows

El mismo archivo de construcción detecta Windows y usa el archivo de entrada y los
parámetros de MSVC. Con el compilador de Visual Studio instalado, desde la carpeta del
proyecto:

```
cmake -S "Codigo Fuente" -B Dependencias/build -G "Visual Studio 17 2022" -A x64
cmake --build Dependencias/build --config Release -j4
```

Se generan el paquete de VST3 y el archivo de CLAP, ambos de 64 bits.

## Compilación en macOS

En macOS se construyen los dos formatos que entrega el proyecto, con el mismo comando que
en Linux usando el generador por omisión. El proyecto no incluye Audio Unit.

## Instalación

Linux:

- Copiar la carpeta `Studio Trigger Turbo.vst3` a `~/.vst3`.
- Copiar el archivo `Studio Trigger Turbo.clap` a `~/.clap`.

Windows:

- Copiar la carpeta `Studio Trigger Turbo.vst3` a `C:\Program Files\Common Files\VST3`.
- Copiar el archivo `Studio Trigger Turbo.clap` a `C:\Program Files\Common Files\CLAP`.

macOS:

- Copiar la carpeta `Studio Trigger Turbo.vst3` a `/Library/Audio/Plug-Ins/VST3`.
- Copiar el archivo `Studio Trigger Turbo.clap` a `/Library/Audio/Plug-Ins/CLAP`.

## Uso

En el host se agrega en la pista del audio que se quiere convertir, desde el menú de
plugins. Aparece con el nombre Studio Trigger Turbo en la categoría de efectos. La pista
tiene que enviar su salida MIDI al instrumento o al sampler que va a recibir las notas; en
muchos hosts conviene cargarlo como efecto de una pista que tenga también un instrumento,
o enrutar la salida MIDI a otra pista. El valor se puede arrastrar o escribir a mano con
doble clic sobre el número. La imagen del inicio muestra la ventana del plugin abierta en
Ardour.

Orden recomendado para empezar:

1. Elegir el canal MIDI y el número de nota del sonido que se quiera disparar.
2. Reproducir el audio y ajustar Open Threshold hasta que cada golpe genere una nota y el
   ruido de fondo no dispare nada.
3. Separar Close Threshold un poco del umbral de apertura para que no se generen notas
   dobles.
4. Subir Retrigger Interval si todavía aparecen notas repetidas en un solo golpe.
5. Ajustar Trigger Align para que el sonido disparado caiga alineado con el original.
6. Fijar Min Velocity y Max Velocity si se quiere controlar la dinámica de las notas.

## Uso del código, créditos y forks

El código se puede usar, estudiar, modificar y redistribuir. No es de uso libre sin
condiciones: se pide mantener la autoría.

- **Crédito obligatorio.** Cualquier uso del código, del plugin o de una versión modificada
  debe indicar que el trabajo original es de Israel Torres para Aliento Studio.
- **Producciones.** Si el plugin se usa en una producción musical, audiovisual, en vivo o
  de cualquier otro tipo, se debe hacer referencia al plugin y a su autor en los créditos
  de esa producción, en el lugar donde se acreditan las herramientas utilizadas.
- **Forks y derivados.** Toda versión modificada, derivada o fork debe mostrar en una
  ventana visible, dentro del propio plugin, la autoría inicial con este texto como base:

  ```
  Basado en Studio Trigger Turbo
  Creado por Israel Torres para Aliento Studio
  ```

  Esa ventana debe quedar a la vista del usuario, no escondida en un archivo de texto ni en
  un comentario del código.
- **Nombre y datos de autoría.** No se deben borrar ni alterar los datos de autoría que ya
  están en el código. Si se agregan modificaciones, se agrega el crédito de quien las hizo
  y se conserva el original.
- **Licencia.** El proyecto se publica bajo la GNU General Public License, versión 3. El
  texto completo está en el archivo `LICENSE`, y sus condiciones se aplican junto con los
  créditos descritos arriba.

Cualquier duda sobre estos términos se consulta antes de publicar una versión modificada.
