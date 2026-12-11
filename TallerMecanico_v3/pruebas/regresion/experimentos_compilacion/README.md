# Experimentos de compilación exigidos en Proyecto 3

Todos los experimentos se realizaron en copias temporales. Los archivos del proyecto entregable quedaron sin esas modificaciones.

## 1. Mover un método template al `.cpp`

Se tomó `GestorArchivos::calcularPosicionRegistro<T>`, se dejó solo su declaración en el `.hpp` y se colocó su definición en `GestorArchivos.cpp`, sin instanciación explícita. Al compilar un cliente que invoca `calcularPosicionRegistro<Registro>`, la compilación de la llamada pasa, pero el enlazador falla porque no se generó la especialización concreta. Mensaje observado:

```text
undefined reference to `long taller_v3::GestorArchivos::calcularPosicionRegistro<Registro>(int)'
```

Por eso los métodos template se dejan implementados en el `.hpp`: todos los archivos que los instancian deben poder ver sus definiciones.

## 2. Agregar `std::string` a `Vehiculo`

Se agregó temporalmente un atributo `std::string observacion` a la clase persistida. Los `static_assert` rechazaron el cambio: el tamaño pasó de 288 a 320 bytes en la prueba y `std::is_trivially_copyable<Vehiculo>` dejó de cumplirse. El archivo `.bin` no podría interpretarse con el layout anterior.

## 3. Agregar un destructor definido por el usuario

Se agregó temporalmente `~Vehiculo() {}`. El tamaño no cambió, pero el destructor ya no es trivial y falló la comprobación `std::is_trivially_copyable<Vehiculo>`.

## 4. Agregar una función virtual

Se agregó temporalmente `virtual void experimentoVirtual() {}`. La clase pasó de 288 a 296 bytes y fallaron tanto la comprobación de tamaño como la de trivialidad de copia.

## 5. Intentar instanciar `Validaciones`

Se compiló `taller_v3::Validaciones v;`. La compilación falló con el mensaje `use of deleted function 'taller_v3::Validaciones::Validaciones()'`, que demuestra que la clase de utilidad no puede instanciarse.

Los mensajes completos de cada compilación se conservan en los archivos `.txt` de esta carpeta.
