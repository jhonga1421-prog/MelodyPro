# MelodyPro — CREA · TOCA · PRODUCE

Instrumento virtual VST3 (JUCE 9.0.7, C++17, CMake). **Versión 0.1.0 – Etapa 1.**

## Estado

| Funciona | Pendiente |
|---|---|
| Plugin VST3 y aplicación independiente | Muestras reales de guitarra (Etapa 2) |
| MIDI, teclado en pantalla, Pitch (±2 semitonos), Mod (vibrato), pedal | Guitarras y articulaciones (3) |
| Tono, Volumen, Panorama (automatizables) | Biblioteca y presets (4) |
| Pestañas, medidor, lectura del tempo del DAW | Generador y motor de acordes (5) |
| Ventana redimensionable, estado guardado en el proyecto | Champeta urbana (6), piano roll (7), efectos (8), optimización (9), instalador (10) |

El sonido actual es una **señal de prueba**, no una guitarra.
Los paneles marcados "ETAPA N" son informativos y no tienen controles.

## Compilar en Windows 10/11 (64 bits)

Instala una vez:
1. Visual Studio 2022 Community, carga de trabajo **Desarrollo para el escritorio con C++** (incluye CMake).
2. Git para Windows.

Después abre **x64 Native Tools Command Prompt for VS 2022**, entra en la carpeta del proyecto y ejecuta
`scripts\compilar_windows.bat`. La primera vez descarga JUCE (necesita internet; el plugin no).

Usa una ruta corta, por ejemplo `C:\dev\MelodyPro`.

### Sin instalar nada: GitHub Actions
Sube esta carpeta a un repositorio de GitHub (incluida `.github`). En la pestaña **Actions** se compila,
se prueba y queda para descargar `MelodyPro-Windows-x64`.

## Instalar
Ejecuta `scripts\instalar_windows.bat` como administrador, o copia la carpeta `MelodyPro.vst3` a
`C:\Program Files\Common Files\VST3\`.

- **Ableton Live:** Preferences > Plug-Ins > activar VST3 System Folders > Rescan.
- **FL Studio:** Options > Manage plugins > Find installed plugins.
- **Cubase:** VST Plug-in Manager; el escaneo de la carpeta es automático al abrir.

## Estructura
- `Source/Plugin` — AudioProcessor y AudioProcessorEditor
- `Source/Engine` — motor de sonido (provisional)
- `Source/UserInterface` — estilo y paneles
- `Tests` — pruebas sin DAW

Los módulos SampleEngine, GuitarEngine, MelodyGenerator, ChordEngine, MIDIEngine, PresetManager,
EffectsEngine y SoundLibrary se añadirán en su etapa, sin archivos vacíos de relleno.

## Licencias antes de vender
- **JUCE 9:** AGPLv3 (código abierto) o licencia comercial. Starter es gratuita hasta 20.000 USD anuales
  de ingresos o financiación: https://juce.com/legal/juce-9-licence/
- **VST3 SDK** (incluido en JUCE): licencia MIT desde la versión 3.8. La marca "VST" tiene normas de uso propias.
- **Muestras:** solo grabaciones propias o con licencia que permita redistribuirlas dentro de un instrumento.
