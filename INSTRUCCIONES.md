# Taller Mecánico V3 — instrucciones de entrega y uso

## 1. Contenido de la entrega

Esta carpeta `TallerMecanico_v3/` es el Proyecto 3 completo. Incluye las clases, operaciones por dominio, persistencia genérica, interfaz, Makefile, documentación, pruebas y copias de los cinco archivos binarios originales del Proyecto 2.

Conserva por separado la carpeta original del Proyecto 2 como respaldo. No es necesario copiar sus fuentes antiguas (`.h`, `.cpp` ni `README_V2.md`) dentro de esta entrega. La copia de `Estructura.h` que sí se conserva en `pruebas/proyecto2/` se utiliza como referencia para las pruebas de compatibilidad binaria.

No elimines ni reemplaces los archivos de `datos/`. No ejecutes programas de poblamiento sobre estos datos. Las pruebas automatizadas usan archivos temporales o archivos dentro de `pruebas/`.

## 2. Compilar y ejecutar en Windows

Abre PowerShell dentro de `TallerMecanico_v3/`:

```powershell
mingw32-make clean
mingw32-make
.\taller.exe
```

Si tu instalación reconoce `make`, también puedes usar `make clean` y `make`. El objetivo `clean` de este Makefile usa PowerShell en Windows para eliminar los objetos, dependencias y ejecutables generados.

En Linux/macOS:

```bash
make clean
make
./taller.exe
```

El programa utiliza rutas relativas `datos/*.bin`; ejecútalo desde esta carpeta para que encuentre los archivos de datos correctos.

## 3. Ejecutar las nueve pruebas automatizadas

Desde la carpeta `TallerMecanico_v3/`:

```powershell
powershell -ExecutionPolicy Bypass -File .\pruebas\ejecutar_pruebas.ps1
```

También puedes ejecutar el mismo script desde la carpeta que contiene `TallerMecanico_v3/`:

```powershell
powershell -ExecutionPolicy Bypass -File .\TallerMecanico_v3\pruebas\ejecutar_pruebas.ps1
```

El script compila y ejecuta las pruebas de entidades, `GestorArchivos`, operaciones de vehículos, mecánicos, repuestos, órdenes, taller, mantenimiento/reportes y utilidades. Los ejecutables de prueba se generan dentro de `pruebas/` y pueden eliminarse con `mingw32-make clean`.

## 4. Organización de módulos

- `taller/`: clase `Taller` y operaciones de los datos generales.
- `vehiculos/`: clase `Vehiculo` y operaciones del dominio.
- `mecanicos/`: clase `Mecanico` y operaciones del dominio.
- `repuestos/`: clase `Repuesto` y operaciones del inventario.
- `ordenes/`: clases `OrdenServicio`, `DetalleOrden` y operaciones compuestas.
- `persistencia/`: `ArchivoHeader` y `GestorArchivos` con templates.
- `interfaz/`: menús, entrada de datos y presentación.
- `utilidades/`: validaciones de datos y formatos de presentación.
- `mantenimiento/`: verificación de integridad y backup.
- `reportes/`: historial de vehículo, repuestos más utilizados y facturación por mecánico.
- `main.cpp`: inicialización y delegación del control a `Interfaz`.

## 5. Datos y compatibilidad

`datos/` contiene `taller.bin`, `vehiculos.bin`, `mecanicos.bin`, `repuestos.bin` y `ordenes.bin`, copiados del Proyecto 2. `datos/CHECKSUMS_SHA256.txt` registra sus huellas. Las entradas/salidas de referencia y la estructura original se conservan en `pruebas/proyecto2/`; el informe, capturas, diferencias y experimentos están en `pruebas/regresion/`.

No cambies el orden, los tipos ni el tamaño de los atributos persistidos. No agregues `std::string`, punteros dinámicos, destructores definidos por el usuario ni funciones virtuales a las entidades que se guardan byte por byte.
