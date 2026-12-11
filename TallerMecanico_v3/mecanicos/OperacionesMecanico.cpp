#include "OperacionesMecanico.hpp"

#include "../persistencia/GestorArchivos.hpp"
#include "../ordenes/OrdenServicio.hpp"

#include <cstring>
#include <ctime>

namespace taller_v3 {

namespace {

bool tieneOrdenAbierta(const std::string& rutaOrdenes, int idMecanico,
                       bool& encontrada) {
    encontrada = false;

    
    
    return GestorArchivos::recorrer<OrdenServicio>(
        rutaOrdenes,
        [idMecanico, &encontrada](const OrdenServicio& orden) {
            if (orden.getIdMecanico() == idMecanico && orden.estaAbierta()) {
                encontrada = true;
            }
        }
    );
}

} 

bool OperacionesMecanico::registrar(const std::string& rutaArchivo,
                                    const Mecanico& datos,
                                    int& idAsignado) {
    if (!datos.estaCompleto()) {
        return false;
    }

    ArchivoHeader header{};
    if (!GestorArchivos::leerHeader(rutaArchivo, header)) {
        return false;
    }

    bool cedulaDuplicada = false;
    const bool recorridoCorrecto = GestorArchivos::recorrer<Mecanico>(
        rutaArchivo,
        [&datos, &cedulaDuplicada](const Mecanico& actual) {
            if (!actual.estaEliminado() &&
                std::strcmp(actual.getCedula(), datos.getCedula()) == 0) {
                cedulaDuplicada = true;
            }
        }
    );

    
    
    if (!recorridoCorrecto || cedulaDuplicada) {
        return false;
    }

    const std::time_t ahora = std::time(nullptr);
    Mecanico nuevo(
        header.proximoID,
        datos.getNombre(),
        datos.getCedula(),
        datos.getEspecialidad(),
        datos.getFechaIngreso(),
        false,
        ahora,
        ahora
    );

    if (!nuevo.estaCompleto() || !GestorArchivos::guardar(rutaArchivo, nuevo)) {
        return false;
    }

    idAsignado = nuevo.getId();
    return true;
}

bool OperacionesMecanico::obtenerPorID(const std::string& rutaArchivo,
                                      int id,
                                      Mecanico& resultado) {
    return GestorArchivos::leerPorID<Mecanico>(rutaArchivo, id, resultado);
}

bool OperacionesMecanico::obtenerPorCedula(const std::string& rutaArchivo,
                                           const std::string& cedula,
                                           Mecanico& resultado) {
    if (cedula.empty()) {
        return false;
    }

    bool encontrado = false;
    const bool recorridoCorrecto = GestorArchivos::recorrer<Mecanico>(
        rutaArchivo,
        [&cedula, &resultado, &encontrado](const Mecanico& actual) {
            if (!encontrado && !actual.estaEliminado() &&
                cedula == actual.getCedula()) {
                resultado = actual;
                encontrado = true;
            }
        }
    );

    return recorridoCorrecto && encontrado;
}

bool OperacionesMecanico::darDeBajaLogico(const std::string& rutaMecanicos,
                                          int id,
                                          const std::string& rutaOrdenes) {
    Mecanico actual;
    if (!GestorArchivos::leerPorID<Mecanico>(rutaMecanicos, id, actual) ||
        actual.estaEliminado()) {
        return false;
    }

    bool tieneOrden = false;
    
    if (!tieneOrdenAbierta(rutaOrdenes, id, tieneOrden) || tieneOrden) {
        return false;
    }

    return GestorArchivos::marcarComoEliminado<Mecanico>(rutaMecanicos, id);
}


bool OperacionesMecanico::listarTodos(const std::string& rutaArchivo,
                                      std::vector<Mecanico>& resultados) {
    resultados.clear();
    return GestorArchivos::recorrer<Mecanico>(
        rutaArchivo,
        [&resultados](const Mecanico& actual) {
            resultados.push_back(actual);
        }
    );
}

bool OperacionesMecanico::contarActivos(const std::string& rutaArchivo,
                                        int& cantidadActivos) {
    return GestorArchivos::contarActivos<Mecanico>(rutaArchivo, cantidadActivos);
}

} 
