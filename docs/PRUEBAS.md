# Pruebas de la Etapa 1

## Hechas (Linux x86_64, GCC 13)
- Compilación VST3 y Standalone.
- MelodyProTests: audio a 44,1/48/96/192 kHz con búferes de 1, 32, 512 y 4096; límite de salida;
  note off; panorama; teclado; Pitch/Mod; guardar y restaurar estado.
- pluginval 1.0.4, nivel 8: SUCCESS.
- Capturas de la interfaz a 1648x928 y 824x464.

## NO hechas todavía
- Compilación en Windows.
- Ableton Live, FL Studio, Cubase.
- Medición de consumo de CPU y latencia.

## Lista para probar en cada DAW
1. El plugin aparece como instrumento y abre su ventana.
2. Suena con un clip MIDI y con teclado MIDI.
3. Volumen, Tono y Panorama se pueden automatizar.
4. Guardar, cerrar y reabrir el proyecto conserva los valores.
5. Cambiar el tempo actualiza el indicador superior.
6. Cambiar el tamaño del búfer no produce cortes ni notas colgadas.
