#include "OperacionesTaller.hpp"

#include "../persistencia/GestorArchivos.hpp"

#include <ctime>

namespace taller_v3 {

bool OperacionesTaller::inicializar(const std::string& rutaArchivo,
                                    const Taller& datosIniciales) {
    if (GestorArchivos::existeArchivo(rutaArchivo)) {
        Taller existente;
        return GestorArchivos::leerUnico(rutaArchivo, existente) &&
               existente.estaCompleto();
    }

    if (!datosIniciales.estaCompleto()) {
        return false;
    }
    return GestorArchivos::guardarUnico(rutaArchivo, datosIniciales);
}

bool OperacionesTaller::obtener(const std::string& rutaArchivo,
                                Taller& resultado) {
    Taller temporal;
    if (!GestorArchivos::leerUnico(rutaArchivo, temporal) ||
        !temporal.estaCompleto()) {
        return false;
    }
    resultado = temporal;
    return true;
}

bool OperacionesTaller::actualizar(const std::string& rutaArchivo,
                                   const Taller& nuevosDatos) {
    if (!nuevosDatos.estaCompleto()) {
        return false;
    }

    Taller actual;
    if (!obtener(rutaArchivo, actual)) {
        return false;
    }

    if (!actual.setNombre(nuevosDatos.getNombre()) ||
        !actual.setRif(nuevosDatos.getRif()) ||
        !actual.setDireccion(nuevosDatos.getDireccion()) ||
        !actual.setTelefono(nuevosDatos.getTelefono()) ||
        !actual.setFechaUltimaModificacion(std::time(nullptr)) ||
        !actual.estaCompleto()) {
        return false;
    }

    return GestorArchivos::sobrescribirUnico(rutaArchivo, actual);
}

} // namespace taller_v3
