# Taller Mecánico V3 — Programación 2

## 1. Descripción

El Proyecto 3 reorganiza el sistema del Proyecto 2 con Programación Orientada a Objetos, encapsulamiento, operaciones separadas por dominio, persistencia genérica con templates y compilación incremental mediante Makefile.

No se reinicia el sistema desde cero: se conserva su funcionalidad y el formato binario de los archivos del Proyecto 2. Los registros se siguen leyendo y escribiendo byte por byte; por eso las clases persistidas mantienen los mismos tipos, orden y capacidades de los campos.

## 2. Estructura de carpetas

```text
TallerMecanico_v3/
├── taller/
├── vehiculos/
├── mecanicos/
├── repuestos/
├── ordenes/
├── persistencia/
├── interfaz/
├── utilidades/
├── mantenimiento/
├── reportes/
├── pruebas/
├── main.cpp
├── Makefile
├── README_V3.md
└── datos/
    ├── taller.bin
    ├── vehiculos.bin
    ├── mecanicos.bin
    ├── repuestos.bin
    └── ordenes.bin
```

La carpeta `datos/` debe contener los archivos binarios originales del Proyecto 2 para la prueba de compatibilidad. El programa crea la carpeta y los archivos de entidades si todavía no existen; nunca reemplaza un archivo que ya exista al inicializarlo.

## 3. Responsabilidad de cada módulo

| Módulo | Responsabilidad | Lo que no hace |
|---|---|---|
| Clases de entidades | Proteger atributos, constructores, getters, setters y reglas que dependen solo del registro | No abren archivos ni usan `cin`/`cout` |
| Operaciones por dominio | Reglas de negocio que involucran varios registros, unicidad y operaciones compuestas | No presentan menús ni calculan offsets |
| `GestorArchivos` | Leer/escribir headers y registros binarios para cualquier entidad compatible | No conoce placas, stock, mecánicos ni estados de órdenes |
| `Interfaz` | Menús, entrada de datos y presentación | No abre archivos ni modifica registros directamente |
| `Validaciones` | Validar formatos y rangos de entrada | No conoce entidades ni archivos |
| `Formatos` | Presentar fechas, moneda, texto y columnas | No conoce entidades ni archivos |
| `Mantenimiento` | Verificar integridad y crear copias de seguridad | No realiza reparaciones automáticas |
| `Reportes` | Calcular resultados y devolverlos como datos | No usa `cin` ni `cout` |
| `main.cpp` | Inicializar rutas/archivos y delegar el control a `Interfaz` | No contiene menús ni reglas de negocio |

## 4. Clases de entidad y compatibilidad binaria

Las clases tienen atributos privados y métodos públicos de acceso. Los IDs y campos de identificación que no deben modificarse después del registro no tienen setter público.

| Clase | Tamaño comprobado en el entorno de 64 bits | Layout del Proyecto 2 |
|---|---:|---|
| `Taller` | 360 bytes | 360 bytes, archivo sin header |
| `Vehiculo` | 288 bytes | 288 bytes |
| `Mecanico` | 176 bytes | 176 bytes |
| `Repuesto` | 208 bytes | 208 bytes |
| `DetalleOrden` | 12 bytes | 12 bytes |
| `OrdenServicio` | 464 bytes | 464 bytes |

Los tamaños se comprueban con `static_assert(sizeof(...))`. Las clases persistidas también se comprueban con `static_assert(std::is_trivially_copyable<...>::value)`. Las pruebas comparan además los tamaños de las clases con los `struct` antiguos de `Estructura.h` y realizan lecturas de registros creados con el layout del Proyecto 2.

En la conversión de `struct` a `class` se mantienen exactamente el orden, tipos y capacidades de los atributos. `private` y `public` controlan el acceso, pero no reemplazan ni reordenan los campos. No se agregan `std::string`, punteros dinámicos, herencia virtual ni miembros virtuales a los registros persistidos.

**Corrección de una inconsistencia heredada:** el `README_V2.md` entregado con el Proyecto 2 indica `OrdenServicio = 448 bytes`, pero el `Estructura.h` original, `sizeof(OrdenServicio)` compilado en x64 y el archivo real (`ordenes.bin = 4656 bytes = 16 + 10 × 464`) confirman que el registro ocupa **464 bytes**. V3 conserva el layout real de 464 bytes; no se modificó el formato del archivo. La diferencia es un error de documentación del README anterior, no una conversión de datos.

### 4.1 Constructores, getters y setters

Cada entidad persistida ofrece constructor por defecto con un estado conocido y constructor con sus datos principales. Los getters son `const`. Los setters modificables devuelven `bool`: si reciben un valor inválido devuelven `false` y conservan el valor anterior.

Las entidades exponen `estaCompleto()` y `tamanoEnBytes()`. `OrdenServicio` contiene un arreglo fijo de 15 `DetalleOrden`; el precio unitario queda guardado dentro del detalle como precio histórico.

## 5. Persistencia genérica con templates

`persistencia/GestorArchivos.hpp` concentra las operaciones que antes se repetían por entidad. Su interfaz genérica requiere que el tipo `T` exponga, con nombres y firmas compatibles:

```cpp
int getId() const;
bool estaEliminado() const;
bool setEliminado(bool valor);
bool setFechaUltimaModificacion(std::time_t valor);
```

El gestor usa `getId()` para comprobar el ID al guardar, leer, sobrescribir y recorrer. Usa `estaEliminado()` para actualizar el conteo de activos. Usa `setEliminado()` y `setFechaUltimaModificacion()` al realizar una baja lógica. Además, `T` debe ser trivialmente copiable para que `read()` y `write()` sean válidos.

Operaciones principales:

- `inicializarArchivo(ruta)`, `leerHeader(ruta, header)` y `actualizarHeader(ruta, header)`.
- `calcularPosicionRegistro<T>(indiceFisico)`.
- `guardar<T>(ruta, registro)`.
- `leerPorID<T>(ruta, id, resultado)`: lectura directa; también puede devolver un registro eliminado para que decida la lógica de negocio.
- `sobrescribir<T>(ruta, registro)`.
- `marcarComoEliminado<T>(ruta, id)`.
- `contarActivos<T>(ruta, cantidad)`.
- `recorrer<T>(ruta, callback)`: recorre registros uno a uno.

Los métodos template están implementados en el `.hpp` porque el compilador necesita ver su definición cuando genera una especialización para un tipo concreto. Si solo se declara el template en un header y se implementa en un `.cpp` separado, otros archivos que lo instancien no ven el cuerpo y puede producirse un error de enlazado por una especialización no generada.

### 5.1 Archivo especial `taller.bin`

`Taller` se almacena como un único registro sin `ArchivoHeader`. Para mantener ese diseño del Proyecto 2, el gestor incluye `leerUnico<T>`, `guardarUnico<T>` y `sobrescribirUnico<T>`.

## 6. Validaciones en tres niveles

| Nivel | Qué valida | Ejemplos implementados |
|---|---|---|
| `Validaciones` | Forma del dato | Placa de 6–7 caracteres alfanuméricos; fecha ISO real `AAAA-MM-DD` |
| Setter de entidad | Sentido del dato para el registro | Año de vehículo entre 1950 y 2027; kilometraje no negativo; precio de repuesto positivo; stock no negativo |
| Operaciones de dominio | Relación con otros registros | Placa única entre vehículos activos; cédula única entre mecánicos activos; no asignar un vehículo con otra orden abierta; máximo tres órdenes abiertas por mecánico |

`Validaciones` y `Formatos` solo tienen métodos estáticos y sus constructores están eliminados, por lo que no pueden instanciarse.

## 7. Operaciones por dominio

### 7.1 Vehículos — `OperacionesVehiculo`

- `registrar(rutaArchivo, datos, idAsignado)`.
- `obtenerPorID(rutaArchivo, id, resultado)`.
- `obtenerPorPlaca(rutaArchivo, placa, resultado)`.
- `buscarPropietarioParcial(rutaArchivo, fragmento, resultados, maxResultados, hayMas)`.
- `actualizar(rutaArchivo, id, nuevosDatos)`.
- `eliminarLogico(rutaVehiculos, id, rutaOrdenes)`.
- `listarActivos(rutaArchivo, resultados)` y `contarActivos(rutaArchivo, cantidadActivos)`.

La placa se valida en `Validaciones`; su unicidad entre los vehículos activos se comprueba recorriendo los registros en la operación de registro. La baja lógica conserva el registro y se bloquea si hay órdenes asociadas o no se puede comprobar el archivo de órdenes.

### 7.2 Mecánicos — `OperacionesMecanico`

- `registrar(rutaArchivo, datos, idAsignado)`.
- `obtenerPorID(rutaArchivo, id, resultado)` y `obtenerPorCedula(rutaArchivo, cedula, resultado)`.
- `darDeBajaLogico(rutaMecanicos, id, rutaOrdenes)`.
- `listarTodos(rutaArchivo, resultados)` y `contarActivos(rutaArchivo, cantidadActivos)`.

Las especialidades permitidas son `MOTOR`, `FRENOS`, `ELECTRICIDAD`, `SUSPENSION` y `GENERAL`. La baja se impide si tiene órdenes `ABIERTA` asignadas; las órdenes cerradas y anuladas conservan el historial.

### 7.3 Repuestos — `OperacionesRepuesto`

- `registrar(rutaArchivo, datos, idAsignado)`.
- `obtenerPorID(rutaArchivo, id, resultado)` y `obtenerPorCodigo(rutaArchivo, codigo, resultado)`.
- `buscarNombreParcial(rutaArchivo, fragmento, resultados, maxResultados, hayMas)`.
- `registrarEntradaMercancia(rutaArchivo, idRepuesto, cantidad)`.
- `cambiarPrecio(rutaArchivo, idRepuesto, nuevoPrecio)`.
- `eliminarLogico(rutaRepuestos, id, rutaOrdenes)`.
- `listarActivos(rutaArchivo, resultados)` y `contarActivos(rutaArchivo, cantidadActivos)`.

No permite la baja de un repuesto referenciado por detalles históricos de órdenes. El cambio del precio actual no modifica `precioUnitario` de los detalles ya guardados.

### 7.4 Órdenes — `OperacionesOrden` y `OrdenServicio`

- `abrir(rutaOrdenes, rutaVehiculos, rutaMecanicos, idVehiculo, idMecanico, kilometrajeIngreso, descripcionFalla, fechaActual, idOrdenAsignada)`.
- `agregarRepuesto(rutaOrdenes, rutaRepuestos, idOrden, idRepuesto, cantidad)`.
- `quitarRepuesto(rutaOrdenes, rutaRepuestos, idOrden, idRepuesto)`.
- `cerrar(rutaOrdenes, idOrden, manoObra, fechaCierre)`.
- `anular(rutaOrdenes, rutaRepuestos, idOrden)`.
- `contarAbiertasPorMecanico(rutaOrdenes, idMecanico, cantidad)`.
- `calcularTotal(orden)` y `obtenerPorID(rutaOrdenes, id, resultado)`.

Al abrir, vehículo y mecánico deben estar activos, el vehículo no debe tener otra orden abierta, el mecánico puede tener como máximo tres órdenes abiertas y el kilometraje de ingreso no puede ser inferior al anterior. Los detalles se almacenan dentro de la propia orden, con un máximo de 15 líneas. Una nueva cantidad del mismo repuesto se acumula en la línea que ya existe y conserva el precio unitario de la primera incorporación. Quitar una línea devuelve el stock; anular una orden abierta o cerrada devuelve todas las unidades al inventario.

`OrdenServicio` es responsable de las reglas internas del arreglo de detalles: acumular, obtener, retirar, compactar, cerrar, anular y calcular el total. `OperacionesOrden` coordina las escrituras entre `ordenes.bin`, `vehiculos.bin` y `repuestos.bin`.

### 7.5 Taller — `OperacionesTaller`

- `inicializar(rutaArchivo, datosIniciales)`.
- `obtener(rutaArchivo, resultado)`.
- `actualizar(rutaArchivo, nuevosDatos)`.

La actualización conserva `fechaCreacion` y cambia `fechaUltimaModificacion`.

## 8. Mantenimiento y reportes

### Mantenimiento

- `verificarIntegridad(rutaTaller, rutaVehiculos, rutaMecanicos, rutaRepuestos, rutaOrdenes, informe)`.
- `crearBackup(carpetaDestino, rutaTaller, rutaVehiculos, rutaMecanicos, rutaRepuestos, rutaOrdenes, rutaCarpetaCreada)`.

La verificación comprueba headers, cantidades físicas, IDs, registros activos, tamaños, datos de stock y referencias entre órdenes y entidades. Una orden abierta debe apuntar a vehículo y mecánico activos. El informe separa si la comprobación pudo completarse de si se encontraron problemas; no repara los datos. El backup copia los cinco archivos binarios byte por byte en una carpeta con fecha y hora.

### Reportes

- `historialVehiculo(placa, rutaVehiculos, rutaMecanicos, rutaOrdenes, resultado)`.
- `repuestosMasUtilizados(rutaRepuestos, rutaOrdenes, resultado, maxResultados = 10)`.
- `facturacionPorMecanico(rutaMecanicos, rutaOrdenes, resultado)`.

El historial muestra las órdenes del vehículo y suma la facturación solo de órdenes cerradas. El top de repuestos suma unidades en órdenes cerradas. La facturación por mecánico conserva los mecánicos dados de baja y separa mano de obra y repuestos.

## 9. Respuestas a las preguntas de análisis del enunciado

### 9.1 ¿Por qué los métodos template deben implementarse en el `.hpp`?

El compilador genera el código de un template cuando conoce el tipo concreto con el que se utiliza. Para hacerlo necesita ver la definición completa del método en el punto de instanciación. Si la implementación está escondida en un `.cpp`, otro módulo puede compilar la llamada, pero no tener disponible el cuerpo del template para generar esa especialización; el resultado típico es un error de enlazado por referencia indefinida.

### 9.2 Además de `std::string`, ¿qué otros cambios hacen fallar `is_trivially_copyable` y por qué?

1. **Agregar un destructor definido por el usuario**, aunque esté vacío. El destructor deja de ser trivial y el tipo deja de satisfacer la condición de trivialmente copiable.
2. **Agregar una función virtual**. La clase pasa a tener comportamiento polimórfico y normalmente un puntero interno a la tabla virtual; el layout y la representación ya no corresponden al registro binario original, y el tipo no cumple el requisito de trivialmente copiable.

También un constructor de copia o una asignación de copia definidos por el usuario pueden eliminar la trivialidad correspondiente. Si se ignoraran estas restricciones, `read()`/`write()` podrían copiar bytes que no reconstruyen correctamente recursos, punteros o estado de ejecución del objeto. Además, el tamaño o la disposición del registro podría cambiar y los archivos del Proyecto 2 dejarían de ser compatibles.

### 9.3 ¿Por qué la regla de placa única no va en el setter de `Vehiculo`?

El setter solo conoce el objeto que está modificando. Para saber si una placa ya pertenece a otro vehículo activo necesita consultar los demás registros del archivo. Esa regla involucra varios registros, por lo que pertenece a `OperacionesVehiculo::registrar()`: allí se recorre el archivo y se rechaza el registro si aparece la misma placa en otro vehículo activo.

### 9.4 Evidencia de los experimentos de compilación exigidos

Se ejecutaron en copias temporales y se guardaron los mensajes completos en `pruebas/regresion/experimentos_compilacion/`:

- Al mover `GestorArchivos::calcularPosicionRegistro<T>` al `.cpp` sin instanciación explícita, el enlazador reporta `undefined reference` a la especialización concreta.
- Al agregar `std::string` a `Vehiculo`, los `static_assert` rechazan el nuevo tamaño (320 frente a 288 bytes en el entorno del experimento) y la clase deja de ser trivialmente copiable.
- Un destructor definido por el usuario hace fallar `std::is_trivially_copyable`.
- Una función virtual cambia el tamaño (296 frente a 288 bytes en el entorno del experimento) y también hace fallar la comprobación de trivialidad de copia.
- Intentar `Validaciones v;` produce `use of deleted function`, porque su constructor está eliminado.

Los experimentos se revirtieron; las clases del proyecto entregable conservan su diseño compatible con los `.bin`.

## 10. Compilación y ejecución

Abrir una terminal dentro de la carpeta `TallerMecanico_v3`, que contiene el `Makefile`.

### Windows con MinGW (PowerShell o terminal de VS Code)

En Windows, GNU Make suele instalarse con el nombre `mingw32-make`. Comprobar su instalación con:

```powershell
mingw32-make --version
```

Compilar:

```powershell
mingw32-make
```

Limpiar los archivos generados:

```powershell
mingw32-make clean
```

El objetivo `clean` utiliza PowerShell en Windows, por lo que no depende de tener instalado `rm` de Unix.

### Linux/macOS o entornos que tengan el comando `make`

```bash
make
make clean
```

El Makefile compila cada `.cpp` a su `.o`, genera dependencias `.d`, enlaza `taller.exe` y recompila solo lo que haya cambiado.

Para ejecutar desde esa misma carpeta:

```powershell
.\taller.exe
```

El programa usa rutas relativas `datos/*.bin`; por eso debe ejecutarse desde la carpeta del proyecto que contiene `datos/`.

## 11. Pruebas y regresión

La carpeta `pruebas/` incluye pruebas de entidades, persistencia, operaciones de cada dominio, compatibilidad binaria, reportes, integridad, backup y utilidades. Desde la carpeta externa que contiene `TallerMecanico_v3`, pueden compilarse y ejecutarse todas con `powershell -ExecutionPolicy Bypass -File .\TallerMecanico_v3\pruebas\ejecutar_pruebas.ps1`. También se puede ejecutar desde la carpeta del proyecto con `powershell -ExecutionPolicy Bypass -File .\pruebas\ejecutar_pruebas.ps1`. Las pruebas automatizadas usan archivos temporales.

Las entradas y salidas de referencia que acompañaban al Proyecto 2 y una copia de su `Estructura.h` se conservaron en `pruebas/proyecto2/`, para que las pruebas de compatibilidad no dependan de archivos externos. La comparación de los casos de uso 1 a 8 se documenta en `pruebas/regresion/INFORME_REGRESION.md`; allí también se explican las diferencias de presentación y dos cifras equivocadas de los documentos originales. Los archivos `caso_*.diff` contienen las diferencias de consola entre ejecuciones de P2 y V3, no diferencias en los resultados de negocio.

**Estado de evidencia:** todos los módulos y la aplicación completa se compilaron con `-Wall -Wextra -pedantic`; las nueve pruebas automatizadas se ejecutaron y terminaron correctamente. En el entorno Windows/MinGW del usuario se confirmó `mingw32-make clean`, `mingw32-make` y el inicio de `taller.exe`. Con los cinco `.bin` originales se verificó integridad (8 vehículos, 4 mecánicos, 12 repuestos y 10 órdenes; cero problemas), backup y los tres reportes. Además, los casos de regresión 1 a 8 se ejecutaron en copias aisladas de los mismos datos con P2 y V3; sus resultados funcionales coinciden. Las diferencias de texto de consola se enumeran y justifican en el informe de regresión.


## 12. Firmas públicas

Las declaraciones siguientes resumen la API pública implementada. Todas pertenecen al espacio de nombres `taller_v3`; las declaraciones completas y sus includes están en los `.hpp` de cada carpeta.

### 12.1 Clases de entidad

```cpp
// Taller
Taller();
Taller(const char* nombre, const char* rif, const char* direccion, const char* telefono);
Taller(const char* nombre, const char* rif, const char* direccion,
       const char* telefono, std::time_t fechaCreacion,
       std::time_t fechaUltimaModificacion);
const char* getNombre() const;
const char* getRif() const;
const char* getDireccion() const;
const char* getTelefono() const;
std::time_t getFechaCreacion() const;
std::time_t getFechaUltimaModificacion() const;
bool setNombre(const char* valor);
bool setRif(const char* valor);
bool setDireccion(const char* valor);
bool setTelefono(const char* valor);
bool setFechaUltimaModificacion(std::time_t valor);
bool estaCompleto() const;
static std::size_t tamanoEnBytes();

// Vehiculo
Vehiculo();
Vehiculo(const char* placa, const char* marca, const char* modelo,
         int anio, int kilometraje, const char* nombrePropietario,
         const char* cedulaPropietario, const char* telefonoPropietario);
Vehiculo(int id, const char* placa, const char* marca, const char* modelo,
         int anio, int kilometraje, const char* nombrePropietario,
         const char* cedulaPropietario, const char* telefonoPropietario,
         bool eliminado, std::time_t fechaCreacion,
         std::time_t fechaUltimaModificacion);
int getId() const;
const char* getPlaca() const;
const char* getMarca() const;
const char* getModelo() const;
int getAnio() const;
int getKilometraje() const;
const char* getNombrePropietario() const;
const char* getCedulaPropietario() const;
const char* getTelefonoPropietario() const;
bool estaEliminado() const;
std::time_t getFechaCreacion() const;
std::time_t getFechaUltimaModificacion() const;
bool setMarca(const char* valor);
bool setModelo(const char* valor);
bool setAnio(int valor);
bool setKilometraje(int valor);
bool setNombrePropietario(const char* valor);
bool setCedulaPropietario(const char* valor);
bool setTelefonoPropietario(const char* valor);
bool setEliminado(bool valor);
bool setFechaUltimaModificacion(std::time_t valor);
bool estaCompleto() const;
static std::size_t tamanoEnBytes();

// Mecanico
Mecanico();
Mecanico(const char* nombre, const char* cedula,
         const char* especialidad, const char* fechaIngreso);
Mecanico(int id, const char* nombre, const char* cedula,
         const char* especialidad, const char* fechaIngreso,
         bool eliminado, std::time_t fechaCreacion,
         std::time_t fechaUltimaModificacion);
int getId() const;
const char* getNombre() const;
const char* getCedula() const;
const char* getEspecialidad() const;
const char* getFechaIngreso() const;
bool estaEliminado() const;
std::time_t getFechaCreacion() const;
std::time_t getFechaUltimaModificacion() const;
bool setNombre(const char* valor);
bool setEspecialidad(const char* valor);
bool setEliminado(bool valor);
bool setFechaUltimaModificacion(std::time_t valor);
bool estaCompleto() const;
static bool especialidadValida(const char* especialidad);
static std::size_t tamanoEnBytes();

// Repuesto
Repuesto();
Repuesto(const char* codigo, const char* nombre, const char* marca,
         float precio, int stock, int stockMinimo);
Repuesto(int id, const char* codigo, const char* nombre, const char* marca,
         float precio, int stock, int stockMinimo, bool eliminado,
         std::time_t fechaCreacion, std::time_t fechaUltimaModificacion);
int getId() const;
const char* getCodigo() const;
const char* getNombre() const;
const char* getMarca() const;
float getPrecio() const;
int getStock() const;
int getStockMinimo() const;
bool estaEliminado() const;
std::time_t getFechaCreacion() const;
std::time_t getFechaUltimaModificacion() const;
bool setNombre(const char* valor);
bool setMarca(const char* valor);
bool setPrecio(float valor);
bool setStock(int valor);
bool setStockMinimo(int valor);
bool setEliminado(bool valor);
bool setFechaUltimaModificacion(std::time_t valor);
bool estaCompleto() const;
static std::size_t tamanoEnBytes();

// DetalleOrden
DetalleOrden();
DetalleOrden(int idRepuesto, int cantidad, float precioUnitario);
int getIdRepuesto() const;
int getCantidad() const;
float getPrecioUnitario() const;
bool estaCompleto() const;
bool sumarCantidad(int cantidadAdicional);
static std::size_t tamanoEnBytes();

// OrdenServicio
OrdenServicio();
OrdenServicio(int id, int idVehiculo, int idMecanico,
              const char* fechaApertura, const char* descripcionFalla,
              int kilometrajeIngreso);
int getId() const;
int getIdVehiculo() const;
int getIdMecanico() const;
const char* getFechaApertura() const;
const char* getFechaCierre() const;
const char* getEstado() const;
const char* getDescripcionFalla() const;
int getKilometrajeIngreso() const;
float getManoObra() const;
int getNumDetalles() const;
bool estaEliminado() const;
std::time_t getFechaCreacion() const;
std::time_t getFechaUltimaModificacion() const;
bool estaAbierta() const;
bool estaCerrada() const;
bool estaAnulada() const;
bool agregarDetalle(int idRepuesto, int cantidad, float precioUnitario);
bool obtenerDetalle(int indice, DetalleOrden& resultado) const;
bool quitarDetalle(int idRepuesto, int& cantidadDevuelta);
float calcularTotal() const;
bool cerrar(float manoObra, const char* fechaCierre);
bool anular();
bool setEstado(const char* valor);
bool setManoObra(float valor);
bool setEliminado(bool valor);
bool setFechaUltimaModificacion(std::time_t valor);
bool estaCompleto() const;
static std::size_t tamanoEnBytes();
```

Los constructores completos para reconstruir registros con ID, estado y fechas también se listan aquí; no tienen setters públicos para modificar ID, identificadores y fecha de creación después del registro.

### 12.2 Operaciones por dominio

```cpp
// OperacionesVehiculo
static bool registrar(const std::string&, const Vehiculo&, int&);
static bool obtenerPorID(const std::string&, int, Vehiculo&);
static bool obtenerPorPlaca(const std::string&, const std::string&, Vehiculo&);
static bool buscarPropietarioParcial(const std::string&, const std::string&,
                                     std::vector<Vehiculo>&, std::size_t, bool&);
static bool actualizar(const std::string&, int, const Vehiculo&);
static bool eliminarLogico(const std::string&, int, const std::string&);
static bool listarActivos(const std::string&, std::vector<Vehiculo>&);
static bool contarActivos(const std::string&, int&);

// OperacionesMecanico
static bool registrar(const std::string&, const Mecanico&, int&);
static bool obtenerPorID(const std::string&, int, Mecanico&);
static bool obtenerPorCedula(const std::string&, const std::string&, Mecanico&);
static bool darDeBajaLogico(const std::string&, int, const std::string&);
static bool listarTodos(const std::string&, std::vector<Mecanico>&);
static bool contarActivos(const std::string&, int&);

// OperacionesRepuesto
static bool registrar(const std::string&, const Repuesto&, int&);
static bool obtenerPorID(const std::string&, int, Repuesto&);
static bool obtenerPorCodigo(const std::string&, const std::string&, Repuesto&);
static bool buscarNombreParcial(const std::string&, const std::string&,
                                std::vector<Repuesto>&, std::size_t, bool&);
static bool registrarEntradaMercancia(const std::string&, int, int);
static bool cambiarPrecio(const std::string&, int, float);
static bool eliminarLogico(const std::string&, int, const std::string&);
static bool listarActivos(const std::string&, std::vector<Repuesto>&);
static bool contarActivos(const std::string&, int&);

// OperacionesOrden
static bool abrir(const std::string&, const std::string&, const std::string&,
                  int, int, int, const char*, const char*, int&);
static bool agregarRepuesto(const std::string&, const std::string&, int, int, int);
static bool quitarRepuesto(const std::string&, const std::string&, int, int);
static bool cerrar(const std::string&, int, float, const char*);
static bool anular(const std::string&, const std::string&, int);
static bool contarAbiertasPorMecanico(const std::string&, int, int&);
static float calcularTotal(const OrdenServicio&);
static bool obtenerPorID(const std::string&, int, OrdenServicio&);

// OperacionesTaller
static bool inicializar(const std::string&, const Taller&);
static bool obtener(const std::string&, Taller&);
static bool actualizar(const std::string&, const Taller&);
```

### 12.3 Utilidades, mantenimiento, reportes e interfaz

```cpp
// Validaciones
static bool textoObligatorio(const std::string&, std::size_t);
static bool placaValida(const std::string&);
static bool fechaISOValida(const std::string&);
static bool enteroEnRango(int, int, int);
static bool precioPositivo(float);

// Formatos
static std::string fechaHoraLegible(std::time_t);
static std::string moneda(float);
static std::string normalizarComparacion(const std::string&);
static std::string alinearIzquierda(const std::string&, std::size_t);
static std::string alinearDerecha(const std::string&, std::size_t);

// InformeIntegridad
bool sistemaIntegro() const;

// Mantenimiento
static bool verificarIntegridad(const std::string&, const std::string&,
                                const std::string&, const std::string&,
                                const std::string&, InformeIntegridad&);
static bool crearBackup(const std::string&, const std::string&,
                        const std::string&, const std::string&,
                        const std::string&, const std::string&, std::string&);

// Reportes
static bool historialVehiculo(const std::string&, const std::string&,
                              const std::string&, const std::string&,
                              HistorialVehiculo&);
static bool repuestosMasUtilizados(const std::string&, const std::string&,
                                   std::vector<FilaRepuestoUtilizado>&,
                                   std::size_t);
static bool facturacionPorMecanico(const std::string&, const std::string&,
                                   std::vector<FilaFacturacionMecanico>&);

// Interfaz
Interfaz(const std::string&, const std::string&, const std::string&,
         const std::string&, const std::string&);
void ejecutar();
```

Los parámetros sin nombre en este resumen conservan exactamente el orden y tipo que aparecen en los `.hpp`. Para una llamada concreta o para ver los nombres descriptivos de parámetros, debe consultarse la declaración completa del módulo correspondiente.

### 12.4 Persistencia genérica

`GestorArchivos` es una clase formada por métodos estáticos. Sus templates se implementan dentro de `persistencia/GestorArchivos.hpp`:

```cpp
static bool existeArchivo(const std::string& ruta);
static bool inicializarArchivo(const std::string& ruta);
static bool leerHeader(const std::string& ruta, ArchivoHeader& header);
static bool actualizarHeader(const std::string& ruta, const ArchivoHeader& header);
template <typename T> static std::streamoff calcularPosicionRegistro(int indiceFisico);
template <typename T> static bool guardar(const std::string& ruta, const T& registro);
template <typename T> static bool leerPorID(const std::string& ruta, int id, T& resultado);
template <typename T> static bool sobrescribir(const std::string& ruta, const T& registro);
template <typename T> static bool marcarComoEliminado(const std::string& ruta, int id);
template <typename T> static bool contarActivos(const std::string& ruta, int& cantidad);
template <typename T, typename Funcion> static bool recorrer(const std::string& ruta, Funcion procesar);
template <typename T, typename Funcion> static bool recorrerRegistros(const std::string& ruta, Funcion procesar);
template <typename T> static bool leerUnico(const std::string& ruta, T& resultado);
template <typename T> static bool guardarUnico(const std::string& ruta, const T& registro);
template <typename T> static bool sobrescribirUnico(const std::string& ruta, const T& registro);
```
