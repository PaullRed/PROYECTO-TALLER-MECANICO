# Informe de regresión — Proyecto 2 frente a Proyecto 3

## Alcance y método

Se ejecutaron las entradas `entrada_1a.txt` a `entrada_8.txt` que acompañaban al Proyecto 2, respetando las fases de reinicio (`1a/1b`, `3a/3b/3c`, `4a/4b`, `5a/5b` y `7a/7b`). Cada caso se ejecutó en carpetas aisladas para que una prueba no contaminara a otra. P2 y P3 recibieron las mismas entradas y copias independientes de los mismos archivos iniciales.

Para comparar las dos versiones en el entorno de revisión Linux, P2 se compiló desde sus fuentes originales. Como `Mantenimiento.cpp` de P2 incluye `<direct.h>` y usa `_mkdir`, se proporcionó un adaptador temporal externo que reenvía `_mkdir` a `mkdir`; no se modificaron los archivos fuente del Proyecto 2. P3 se compiló desde sus fuentes con C++17. El usuario también confirmó en Windows/MinGW la compilación de P3, el arranque del menú y las nueve pruebas automatizadas.

Los archivos `capturas/caso_*_proyecto2.txt` y `capturas/caso_*_proyecto3.txt` contienen las salidas reales de consola. Los correspondientes `diffs/caso_*.diff` contienen la comparación textual unificada (`diff -u`). Los archivos originales de entrada y las descripciones de resultado del Proyecto 2 se conservan sin editar en `../proyecto2/`.

## Resultado funcional por caso

| Caso | Resultado observado en P2 y P3 | Estado |
|---|---|---|
| 1a–1b | Se registran 3 vehículos, 2 mecánicos y 4 repuestos; al reiniciar aparecen con IDs correlativos y sus datos. | Coincidente |
| 2 | Se registran 6 vehículos, se da de baja el ID 3 y se consulta el ID 5 y el ID 3 eliminado. Ambos mantienen los IDs y los datos esperados. | Coincidente, con diferencias de presentación anotadas |
| 3a–3c | La orden persiste entre ejecuciones; se acumula el mismo repuesto, se retira una línea devolviendo stock y se cierra con 3 líneas activas, precios históricos y mano de obra de 50.00. | Coincidente |
| 4a–4b | Se guardan y recuperan 15 líneas de detalle en la orden tras reiniciar. | Coincidente |
| 5a–5b | La anulación de la orden cerrada devuelve las unidades al inventario; la orden permanece en el historial como ANULADA. | Coincidente |
| 6 | No se da de baja al mecánico con orden abierta; al cerrar la orden se permite la baja; su historial permanece visible y no se puede asignar a una nueva orden. | Coincidente |
| 7a–7b | El backup contiene los cinco binarios; al restaurar solo `vehiculos.bin`, ambas versiones detectan la referencia de la orden #11 al vehículo ID 9 inexistente. | Coincidente, con diferencias de presentación anotadas |
| 8 | Historial, top 10 de repuestos y facturación por mecánico muestran los mismos registros, estados, cantidades y valores. | Coincidente, con diferencias de presentación anotadas |

Para los casos 3 y 4 se mantuvieron los registros base de vehículos/mecánicos/repuestos y se preparó `ordenes.bin` vacío para que el caso comenzara con una orden nueva, tal como describen las salidas de referencia. Para el caso 4 se añadieron los cuatro repuestos de prueba del caso 1a, dejando 16 repuestos activos para poder cargar 15 líneas distintas.

## Diferencias textuales identificadas y justificadas

Los diffs no son vacíos porque el Proyecto 3 reorganiza la clase `Interfaz` y mejora el detalle de presentación. Las diferencias observadas son de interfaz, no de los resultados de negocio:

1. Cambian textos de menús, rótulos y preguntas (`Fecha actual` / `Fecha de apertura`, `Desea guardar` / `Guardar`, entre otros).
2. P3 muestra más información en algunos listados (estado `[ACTIVO]` o `[BAJA]`, kilometraje con unidad, y en ciertos detalles cédula/teléfono).
3. P3 presenta importes con símbolo `$` en las líneas de órdenes e incluye una columna `Total` en facturación por mecánico; los importes y subtotales coinciden con P2.
4. P3 agrega la opción `Datos del taller` al menú principal para administrar la clase `Taller` exigida en esta fase.
5. En el caso 2, P2 imprime el desplazamiento calculado; P3 no lo muestra en pantalla, pero `OperacionesVehiculo::obtenerPorID` utiliza `GestorArchivos::leerPorID`, que calcula la posición y ejecuta `seekg` para lectura directa.
6. En el caso 7, P2 rotula el estado como `SISTEMA CON ERRORES` y P3 como `REQUIERE REVISION`; ambos detectan exactamente un problema: la orden #11 referencia el vehículo ID 9 inexistente.

Se corrigió una pérdida visual detectada durante esta revisión: el detalle de orden de P3 recortaba a 24 caracteres el nombre de ciertos repuestos. La interfaz ahora muestra el nombre completo.

## Dos inconsistencias de los documentos de Proyecto 2

### Desplazamiento del vehículo ID 5

El archivo `pruebas/salida_2.txt` del Proyecto 2 indica `1472 bytes (16 + 4 * 364)`. Sin embargo, el `Estructura.h` original y la compilación real de P2 dan `sizeof(Vehiculo) = 288`. Al ejecutar `entrada_2.txt`, el propio ejecutable P2 imprime `1168 bytes`, que es el cálculo correcto:

`16 + (5 - 1) * 288 = 1168 bytes`.

P3 no imprime ese offset en la pantalla, pero realiza la lectura directa mediante el gestor genérico. Se conserva `salida_2.txt` original sin modificar y esta corrección se documenta aquí.

### Tamaño de OrdenServicio

La tabla del `README_V2.md` original indica 448 bytes. El `Estructura.h` original compilado en x64 produce `sizeof(OrdenServicio) = 464`; además, el archivo real tiene 4656 bytes, que corresponde a `16 + 10 * 464`. P3 mantiene 464 bytes y puede leer las 10 órdenes del archivo original sin conversión. La cifra 448 es una inconsistencia del README anterior.

## Archivos binarios originales incluidos

Los archivos de `datos/` se copiaron del RAR entregado por el usuario. Los dos juegos de binarios que aparecían en la raíz del proyecto y en la subcarpeta V3 tenían los mismos SHA-256. Los tamaños y headers observados fueron:

| Archivo | Tamaño físico | Registros | Tamaño por registro | Cálculo |
|---|---:|---:|---:|---:|
| `vehiculos.bin` | 2320 bytes | 8 | 288 bytes | 16 + 8 × 288 = 2320 |
| `mecanicos.bin` | 720 bytes | 4 | 176 bytes | 16 + 4 × 176 = 720 |
| `repuestos.bin` | 2512 bytes | 12 | 208 bytes | 16 + 12 × 208 = 2512 |
| `ordenes.bin` | 4656 bytes | 10 | 464 bytes | 16 + 10 × 464 = 4656 |
| `taller.bin` | 360 bytes | 1 | 360 bytes | registro único sin header |

La comprobación de integridad que ejecutó el usuario sobre los datos reales informó 8 vehículos, 4 mecánicos, 12 repuestos, 10 órdenes y 0 problemas. También se probaron los tres reportes y se creó un backup de los cinco archivos.

## Pruebas automatizadas

El usuario ejecutó `pruebas/ejecutar_pruebas.ps1`: terminaron correctamente las nueve suites (entidad Vehiculo, GestorArchivos, operaciones de Vehiculo, Mecanico, Repuesto y Orden, Taller, mantenimiento/reportes y utilidades). En Windows se confirmó `mingw32-make clean`, `mingw32-make` y ejecución de `taller.exe`, sin errores ni advertencias.

**Conclusión:** se conservan los datos reales y sus layouts binarios, y los ocho casos de uso de regresión producen los mismos resultados funcionales en P2 y P3. Las diferencias de texto están detalladas arriba y respaldadas por los archivos `diff` incluidos.
