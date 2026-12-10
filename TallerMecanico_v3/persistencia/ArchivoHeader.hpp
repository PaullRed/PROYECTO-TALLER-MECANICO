#ifndef TALLER_V3_PERSISTENCIA_ARCHIVO_HEADER_HPP
#define TALLER_V3_PERSISTENCIA_ARCHIVO_HEADER_HPP

namespace taller_v3 {

// Debe conservar exactamente el orden y los tipos del ArchivoHeader del Proyecto 2.
struct ArchivoHeader {
    int cantidadRegistros;
    int proximoID;
    int registrosActivos;
    int version;
};

static_assert(sizeof(ArchivoHeader) == 16,
              "ArchivoHeader debe conservar los 16 bytes del Proyecto 2");

} // namespace taller_v3

#endif
