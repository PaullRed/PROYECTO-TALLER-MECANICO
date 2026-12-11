#include "OperacionesVehiculo.hpp"

#include "../persistencia/GestorArchivos.hpp"
#include "../ordenes/OrdenServicio.hpp"
#include "../utilidades/Validaciones.hpp"
#include "../utilidades/Formatos.hpp"

#include <cstring>
#include <ctime>
#include <string>

namespace taller_v3 {
namespace {

bool existeOrdenAsociada(const std::string& rutaOrdenes,
                         int idVehiculo,
                         bool& existe) {
    existe = false;


    return GestorArchivos::recorrer<OrdenServicio>(
        rutaOrdenes,
        [idVehiculo, &existe](const OrdenServicio& orden) {
            if (orden.getIdVehiculo() == idVehiculo) {
                existe = true;
            }
        }
    );
}

} // namespace

bool OperacionesVehiculo::registrar(const std::string& rutaArchivo,
                                    const Vehiculo& datos,
                                    int& idAsignado) {
    if (!datos.estaCompleto() ||
        !Validaciones::placaValida(datos.getPlaca())) {
        return false;
    }

    ArchivoHeader header{};
    if (!GestorArchivos::leerHeader(rutaArchivo, header)) {
        return false;
    }

    bool placaDuplicada = false;
    const bool recorridoCorrecto = GestorArchivos::recorrer<Vehiculo>(
        rutaArchivo,
        [&datos, &placaDuplicada](const Vehiculo& actual) {
            if (!actual.estaEliminado() &&
                std::strcmp(actual.getPlaca(), datos.getPlaca()) == 0) {
                placaDuplicada = true;
            }
        }
    );

    if (!recorridoCorrecto || placaDuplicada) {
        return false;
    }

    const std::time_t ahora = std::time(nullptr);
    Vehiculo nuevo(
        header.proximoID,
        datos.getPlaca(),
        datos.getMarca(),
        datos.getModelo(),
        datos.getAnio(),
        datos.getKilometraje(),
        datos.getNombrePropietario(),
        datos.getCedulaPropietario(),
        datos.getTelefonoPropietario(),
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

bool OperacionesVehiculo::obtenerPorID(const std::string& rutaArchivo,
                                       int id,
                                       Vehiculo& resultado) {
    return GestorArchivos::leerPorID<Vehiculo>(rutaArchivo, id, resultado);
}

bool OperacionesVehiculo::obtenerPorPlaca(const std::string& rutaArchivo,
                                          const std::string& placa,
                                          Vehiculo& resultado) {
    if (placa.empty()) {
        return false;
    }

    bool encontrado = false;
    const bool recorridoCorrecto = GestorArchivos::recorrer<Vehiculo>(
        rutaArchivo,
        [&placa, &resultado, &encontrado](const Vehiculo& actual) {
            if (!encontrado && !actual.estaEliminado() &&
                placa == actual.getPlaca()) {
                resultado = actual;
                encontrado = true;
            }
        }
    );

    return recorridoCorrecto && encontrado;
}

bool OperacionesVehiculo::buscarPropietarioParcial(
    const std::string& rutaArchivo,
    const std::string& fragmento,
    std::vector<Vehiculo>& resultados,
    std::size_t maxResultados,
    bool& hayMas) {
    resultados.clear();
    hayMas = false;

    if (fragmento.empty() || maxResultados == 0) {
        return false;
    }

    const std::string filtro = Formatos::normalizarComparacion(fragmento);
    return GestorArchivos::recorrer<Vehiculo>(
        rutaArchivo,
        [&resultados, &hayMas, maxResultados, &filtro](const Vehiculo& actual) {
            if (actual.estaEliminado()) {
                return;
            }

            const std::string nombre = Formatos::normalizarComparacion(actual.getNombrePropietario());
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

bool OperacionesVehiculo::actualizar(const std::string& rutaArchivo,
                                     int id,
                                     const Vehiculo& nuevosDatos) {
    Vehiculo actual;
    if (!GestorArchivos::leerPorID<Vehiculo>(rutaArchivo, id, actual) ||
        actual.estaEliminado()) {
        return false;
    }

   
    if (!actual.setMarca(nuevosDatos.getMarca()) ||
        !actual.setModelo(nuevosDatos.getModelo()) ||
        !actual.setAnio(nuevosDatos.getAnio()) ||
        !actual.setNombrePropietario(nuevosDatos.getNombrePropietario()) ||
        !actual.setCedulaPropietario(nuevosDatos.getCedulaPropietario()) ||
        !actual.setTelefonoPropietario(nuevosDatos.getTelefonoPropietario()) ||
        !actual.setFechaUltimaModificacion(std::time(nullptr))) {
        return false;
    }

    return GestorArchivos::sobrescribir(rutaArchivo, actual);
}

bool OperacionesVehiculo::eliminarLogico(const std::string& rutaVehiculos,
                                         int id,
                                         const std::string& rutaOrdenes) {
    Vehiculo actual;
    if (!GestorArchivos::leerPorID<Vehiculo>(rutaVehiculos, id, actual) ||
        actual.estaEliminado()) {
        return false;
    }

    bool tieneOrden = false;
    
    if (!existeOrdenAsociada(rutaOrdenes, id, tieneOrden) || tieneOrden) {
        return false;
    }

    return GestorArchivos::marcarComoEliminado<Vehiculo>(rutaVehiculos, id);
}


bool OperacionesVehiculo::listarActivos(const std::string& rutaArchivo,
                                        std::vector<Vehiculo>& resultados) {
    resultados.clear();
    return GestorArchivos::recorrer<Vehiculo>(
        rutaArchivo,
        [&resultados](const Vehiculo& actual) {
            if (!actual.estaEliminado()) {
                resultados.push_back(actual);
            }
        }
    );
}

bool OperacionesVehiculo::contarActivos(const std::string& rutaArchivo,
                                        int& cantidadActivos) {
    return GestorArchivos::contarActivos<Vehiculo>(rutaArchivo, cantidadActivos);
}

} // namespace taller_v3
