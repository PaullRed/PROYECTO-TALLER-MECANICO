#ifndef TALLER_V3_TALLER_OPERACIONES_TALLER_HPP
#define TALLER_V3_TALLER_OPERACIONES_TALLER_HPP

#include "Taller.hpp"

#include <string>

namespace taller_v3 {

class OperacionesTaller {
public:
    // Crea taller.bin si no existe. Si ya existe, comprueba que sea legible
    // sin sobrescribir los datos guardados anteriormente.
    static bool inicializar(const std::string& rutaArchivo,
                            const Taller& datosIniciales);

    static bool obtener(const std::string& rutaArchivo, Taller& resultado);

    // Actualiza los datos editables, preservando la fecha original de creación.
    static bool actualizar(const std::string& rutaArchivo,
                           const Taller& nuevosDatos);
};

} // namespace taller_v3

#endif
