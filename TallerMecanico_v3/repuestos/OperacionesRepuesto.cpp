#include "OperacionesRepuesto.hpp"

#include "../persistencia/GestorArchivos.hpp"
#include "../ordenes/OrdenServicio.hpp"
#include "../ordenes/DetalleOrden.hpp"
#include "../utilidades/Formatos.hpp"

#include <cstring>
#include <ctime>
#include <limits>
#include <string>

namespace taller_v3 {

namespace {

bool apareceEnOrdenes(const std::string& rutaOrdenes,
                      int idRepuesto,
                      bool& aparece) {
    aparece = false;
    bool estructuraValida = true;

    
    
    const bool lecturaCorrecta = GestorArchivos::recorrer<OrdenServicio>(
        rutaOrdenes,
        [idRepuesto, &aparece, &estructuraValida](const OrdenServicio& orden) {
            if (orden.getNumDetalles() < 0 ||
                orden.getNumDetalles() > OrdenServicio::MAX_DETALLES) {
                estructuraValida = false;
                return;
            }

            for (int indice = 0; indice < orden.getNumDetalles(); ++indice) {
                DetalleOrden detalle;
                if (!orden.obtenerDetalle(indice, detalle) || !detalle.estaCompleto()) {
                    estructuraValida = false;
                    return;
                }
                if (detalle.getIdRepuesto() == idRepuesto) {
                    aparece = true;
                }
            }
        }
    );

    return lecturaCorrecta && estructuraValida;
}

} 

bool OperacionesRepuesto::registrar(const std::string& rutaArchivo,
                                    const Repuesto& datos,
                                    int& idAsignado) {
    if (!datos.estaCompleto()) {
        return false;
    }

    ArchivoHeader header{};
    if (!GestorArchivos::leerHeader(rutaArchivo, header)) {
        return false;
    }

    bool codigoDuplicado = false;
    const bool recorridoCorrecto = GestorArchivos::recorrer<Repuesto>(
        rutaArchivo,
        [&datos, &codigoDuplicado](const Repuesto& actual) {
            if (!actual.estaEliminado() &&
                std::strcmp(actual.getCodigo(), datos.getCodigo()) == 0) {
                codigoDuplicado = true;
            }
        }
    );

    if (!recorridoCorrecto || codigoDuplicado) {
        return false;
    }

    const std::time_t ahora = std::time(nullptr);
    Repuesto nuevo(
        header.proximoID,
        datos.getCodigo(),
        datos.getNombre(),
        datos.getMarca(),
        datos.getPrecio(),
        datos.getStock(),
        datos.getStockMinimo(),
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

bool OperacionesRepuesto::obtenerPorID(const std::string& rutaArchivo,
                                       int id,
                                       Repuesto& resultado) {
    return GestorArchivos::leerPorID<Repuesto>(rutaArchivo, id, resultado);
}

bool OperacionesRepuesto::obtenerPorCodigo(const std::string& rutaArchivo,
                                           const std::string& codigo,
                                           Repuesto& resultado) {
    if (codigo.empty()) {
        return false;
    }

    bool encontrado = false;
    const bool recorridoCorrecto = GestorArchivos::recorrer<Repuesto>(
        rutaArchivo,
        [&codigo, &resultado, &encontrado](const Repuesto& actual) {
            if (!encontrado && !actual.estaEliminado() &&
                codigo == actual.getCodigo()) {
                resultado = actual;
                encontrado = true;
            }
        }
    );

    return recorridoCorrecto && encontrado;
}

bool OperacionesRepuesto::buscarNombreParcial(
    const std::string& rutaArchivo,
    const std::string& fragmento,
    std::vector<Repuesto>& resultados,
    std::size_t maxResultados,
    bool& hayMas) {
    resultados.clear();
    hayMas = false;

    if (fragmento.empty() || maxResultados == 0) {
        return false;
    }

    const std::string filtro = Formatos::normalizarComparacion(fragmento);
    return GestorArchivos::recorrer<Repuesto>(
        rutaArchivo,
        [&resultados, &hayMas, maxResultados, &filtro](const Repuesto& actual) {
            if (actual.estaEliminado()) {
                return;
            }

            const std::string nombre = Formatos::normalizarComparacion(actual.getNombre());
            if (nombre.find(filtro) == std::string::npos) {
                return;
            }

            if (resultados.size() < maxResultados) {
                resultados.push_back(actual);
            } else {
                hayMas = true;
            }
        }
    );
}

bool OperacionesRepuesto::registrarEntradaMercancia(const std::string& rutaArchivo,
                                                     int idRepuesto,
                                                     int cantidad) {
    if (cantidad <= 0) {
        return false;
    }

    Repuesto actual;
    if (!GestorArchivos::leerPorID<Repuesto>(rutaArchivo, idRepuesto, actual) ||
        actual.estaEliminado() ||
        actual.getStock() > std::numeric_limits<int>::max() - cantidad) {
        return false;
    }

    if (!actual.setStock(actual.getStock() + cantidad) ||
        !actual.setFechaUltimaModificacion(std::time(nullptr))) {
        return false;
    }

    return GestorArchivos::sobrescribir(rutaArchivo, actual);
}

bool OperacionesRepuesto::cambiarPrecio(const std::string& rutaArchivo,
                                        int idRepuesto,
                                        float nuevoPrecio) {
    Repuesto actual;
    if (!GestorArchivos::leerPorID<Repuesto>(rutaArchivo, idRepuesto, actual) ||
        actual.estaEliminado()) {
        return false;
    }

    if (!actual.setPrecio(nuevoPrecio) ||
        !actual.setFechaUltimaModificacion(std::time(nullptr))) {
        return false;
    }

    return GestorArchivos::sobrescribir(rutaArchivo, actual);
}

bool OperacionesRepuesto::eliminarLogico(const std::string& rutaRepuestos,
                                         int id,
                                         const std::string& rutaOrdenes) {
    Repuesto actual;
    if (!GestorArchivos::leerPorID<Repuesto>(rutaRepuestos, id, actual) ||
        actual.estaEliminado()) {
        return false;
    }

    bool aparece = false;
    
    if (!apareceEnOrdenes(rutaOrdenes, id, aparece) || aparece) {
        return false;
    }

    return GestorArchivos::marcarComoEliminado<Repuesto>(rutaRepuestos, id);
}


bool OperacionesRepuesto::listarActivos(const std::string& rutaArchivo,
                                        std::vector<Repuesto>& resultados) {
    resultados.clear();
    return GestorArchivos::recorrer<Repuesto>(
        rutaArchivo,
        [&resultados](const Repuesto& actual) {
            if (!actual.estaEliminado()) {
                resultados.push_back(actual);
            }
        }
    );
}

bool OperacionesRepuesto::contarActivos(const std::string& rutaArchivo,
                                        int& cantidadActivos) {
    return GestorArchivos::contarActivos<Repuesto>(rutaArchivo, cantidadActivos);
}

} 
