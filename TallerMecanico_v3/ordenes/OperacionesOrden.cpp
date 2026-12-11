#include "OperacionesOrden.hpp"

#include "../persistencia/GestorArchivos.hpp"
#include "../vehiculos/OperacionesVehiculo.hpp"
#include "../mecanicos/OperacionesMecanico.hpp"
#include "../repuestos/OperacionesRepuesto.hpp"
#include "../vehiculos/Vehiculo.hpp"
#include "../mecanicos/Mecanico.hpp"
#include "../repuestos/Repuesto.hpp"
#include "../utilidades/Validaciones.hpp"

#include <ctime>
#include <limits>

namespace taller_v3 {

namespace {

bool contarOrdenesAbiertas(const std::string& rutaOrdenes,
                           int idVehiculo,
                           int idMecanico,
                           bool& vehiculoTieneOrden,
                           int& ordenesDelMecanico) {
    vehiculoTieneOrden = false;
    ordenesDelMecanico = 0;

    return GestorArchivos::recorrer<OrdenServicio>(
        rutaOrdenes,
        [idVehiculo, idMecanico, &vehiculoTieneOrden,
         &ordenesDelMecanico](const OrdenServicio& orden) {
            if (!orden.estaAbierta()) {
                return;
            }
            if (orden.getIdVehiculo() == idVehiculo) {
                vehiculoTieneOrden = true;
            }
            if (orden.getIdMecanico() == idMecanico) {
                ++ordenesDelMecanico;
            }
        }
    );
}

bool rollbackStocks(const std::string& rutaRepuestos,
                    const Repuesto repuestosOriginales[],
                    int cantidad) {
    bool correcto = true;
    for (int indice = 0; indice < cantidad; ++indice) {
        if (!GestorArchivos::sobrescribir(rutaRepuestos, repuestosOriginales[indice])) {
            correcto = false;
        }
    }
    return correcto;
}

} // namespace

bool OperacionesOrden::abrir(const std::string& rutaOrdenes,
                             const std::string& rutaVehiculos,
                             const std::string& rutaMecanicos,
                             int idVehiculo,
                             int idMecanico,
                             int kilometrajeIngreso,
                             const char* descripcionFalla,
                             const char* fechaActual,
                             int& idOrdenAsignada) {
    if (idVehiculo <= 0 || idMecanico <= 0 || kilometrajeIngreso < 0 ||
        (fechaActual == nullptr || !Validaciones::fechaISOValida(fechaActual)) || descripcionFalla == nullptr ||
        descripcionFalla[0] == '\0') {
        return false;
    }

    Vehiculo vehiculo;
    if (!OperacionesVehiculo::obtenerPorID(rutaVehiculos, idVehiculo, vehiculo) ||
        vehiculo.estaEliminado() || kilometrajeIngreso < vehiculo.getKilometraje()) {
        return false;
    }

    Mecanico mecanico;
    if (!OperacionesMecanico::obtenerPorID(rutaMecanicos, idMecanico, mecanico) ||
        mecanico.estaEliminado()) {
        return false;
    }

    ArchivoHeader headerOrdenes{};
    if (!GestorArchivos::leerHeader(rutaOrdenes, headerOrdenes)) {
        return false;
    }

    bool vehiculoTieneOrden = false;
    int ordenesDelMecanico = 0;
    if (!contarOrdenesAbiertas(rutaOrdenes, idVehiculo, idMecanico,
                               vehiculoTieneOrden, ordenesDelMecanico) ||
        vehiculoTieneOrden || ordenesDelMecanico >= 3) {
        return false;
    }

    OrdenServicio nuevaOrden(headerOrdenes.proximoID, idVehiculo, idMecanico,
                             fechaActual, descripcionFalla, kilometrajeIngreso);
    if (!nuevaOrden.estaCompleto()) {
        return false;
    }

    // Todas las validaciones se completan antes de la primera escritura.
    // Si falla guardar la orden, se intenta restaurar el kilometraje anterior.
    const int kilometrajeAnterior = vehiculo.getKilometraje();
    if (!vehiculo.setKilometraje(kilometrajeIngreso) ||
        !vehiculo.setFechaUltimaModificacion(std::time(nullptr)) ||
        !GestorArchivos::sobrescribir(rutaVehiculos, vehiculo)) {
        return false;
    }

    if (!GestorArchivos::guardar(rutaOrdenes, nuevaOrden)) {
        vehiculo.setKilometraje(kilometrajeAnterior);
        vehiculo.setFechaUltimaModificacion(std::time(nullptr));
        GestorArchivos::sobrescribir(rutaVehiculos, vehiculo);
        return false;
    }

    idOrdenAsignada = nuevaOrden.getId();
    return true;
}

bool OperacionesOrden::agregarRepuesto(const std::string& rutaOrdenes,
                                       const std::string& rutaRepuestos,
                                       int idOrden,
                                       int idRepuesto,
                                       int cantidad) {
    if (cantidad <= 0) {
        return false;
    }

    OrdenServicio orden;
    Repuesto repuesto;
    if (!GestorArchivos::leerPorID<OrdenServicio>(rutaOrdenes, idOrden, orden) ||
        !orden.estaAbierta() ||
        !GestorArchivos::leerPorID<Repuesto>(rutaRepuestos, idRepuesto, repuesto) ||
        repuesto.estaEliminado() || repuesto.getStock() < cantidad) {
        return false;
    }

    const Repuesto repuestoOriginal = repuesto;
    if (!orden.agregarDetalle(idRepuesto, cantidad, repuesto.getPrecio()) ||
        !repuesto.setStock(repuesto.getStock() - cantidad) ||
        !repuesto.setFechaUltimaModificacion(std::time(nullptr))) {
        return false;
    }

    if (!GestorArchivos::sobrescribir(rutaRepuestos, repuesto)) {
        return false;
    }

    if (!GestorArchivos::sobrescribir(rutaOrdenes, orden)) {
        GestorArchivos::sobrescribir(rutaRepuestos, repuestoOriginal);
        return false;
    }
    return true;
}

bool OperacionesOrden::quitarRepuesto(const std::string& rutaOrdenes,
                                      const std::string& rutaRepuestos,
                                      int idOrden,
                                      int idRepuesto) {
    OrdenServicio orden;
    Repuesto repuesto;
    if (!GestorArchivos::leerPorID<OrdenServicio>(rutaOrdenes, idOrden, orden) ||
        !orden.estaAbierta() ||
        !GestorArchivos::leerPorID<Repuesto>(rutaRepuestos, idRepuesto, repuesto) ||
        repuesto.estaEliminado()) {
        return false;
    }

    const Repuesto repuestoOriginal = repuesto;
    int cantidadDevuelta = 0;
    if (!orden.quitarDetalle(idRepuesto, cantidadDevuelta) ||
        repuesto.getStock() > std::numeric_limits<int>::max() - cantidadDevuelta ||
        !repuesto.setStock(repuesto.getStock() + cantidadDevuelta) ||
        !repuesto.setFechaUltimaModificacion(std::time(nullptr))) {
        return false;
    }

    if (!GestorArchivos::sobrescribir(rutaRepuestos, repuesto)) {
        return false;
    }
    if (!GestorArchivos::sobrescribir(rutaOrdenes, orden)) {
        GestorArchivos::sobrescribir(rutaRepuestos, repuestoOriginal);
        return false;
    }
    return true;
}

bool OperacionesOrden::cerrar(const std::string& rutaOrdenes,
                              int idOrden,
                              float manoObra,
                              const char* fechaCierre) {
    OrdenServicio orden;
    if (!GestorArchivos::leerPorID<OrdenServicio>(rutaOrdenes, idOrden, orden) ||
        !orden.cerrar(manoObra, fechaCierre)) {
        return false;
    }
    return GestorArchivos::sobrescribir(rutaOrdenes, orden);
}

bool OperacionesOrden::anular(const std::string& rutaOrdenes,
                              const std::string& rutaRepuestos,
                              int idOrden) {
    OrdenServicio orden;
    if (!GestorArchivos::leerPorID<OrdenServicio>(rutaOrdenes, idOrden, orden) ||
        orden.estaAnulada() || orden.getNumDetalles() < 0 ||
        orden.getNumDetalles() > OrdenServicio::MAX_DETALLES) {
        return false;
    }

    Repuesto repuestosOriginales[OrdenServicio::MAX_DETALLES];
    Repuesto repuestosActualizados[OrdenServicio::MAX_DETALLES];
    int cantidadRepuestos = 0;

    // Primero se validan todas las líneas y todos los stocks. No se escribe
    // ningún archivo hasta haber comprobado el detalle completo.
    for (int indice = 0; indice < orden.getNumDetalles(); ++indice) {
        DetalleOrden detalle;
        if (!orden.obtenerDetalle(indice, detalle) || !detalle.estaCompleto()) {
            return false;
        }

        Repuesto repuesto;
        if (!GestorArchivos::leerPorID<Repuesto>(rutaRepuestos,
                                                detalle.getIdRepuesto(), repuesto) ||
            repuesto.estaEliminado() ||
            repuesto.getStock() > std::numeric_limits<int>::max() - detalle.getCantidad()) {
            return false;
        }

        repuestosOriginales[cantidadRepuestos] = repuesto;
        if (!repuesto.setStock(repuesto.getStock() + detalle.getCantidad()) ||
            !repuesto.setFechaUltimaModificacion(std::time(nullptr))) {
            return false;
        }
        repuestosActualizados[cantidadRepuestos] = repuesto;
        ++cantidadRepuestos;
    }

    // Se devuelven las unidades. Si alguna escritura falla, se restauran
    // los repuestos que ya fueron actualizados.
    for (int indice = 0; indice < cantidadRepuestos; ++indice) {
        if (!GestorArchivos::sobrescribir(rutaRepuestos,
                                          repuestosActualizados[indice])) {
            rollbackStocks(rutaRepuestos, repuestosOriginales, indice);
            return false;
        }
    }

    if (!orden.anular() || !GestorArchivos::sobrescribir(rutaOrdenes, orden)) {
        rollbackStocks(rutaRepuestos, repuestosOriginales, cantidadRepuestos);
        return false;
    }
    return true;
}

bool OperacionesOrden::contarAbiertasPorMecanico(const std::string& rutaOrdenes,
                                                  int idMecanico,
                                                  int& cantidad) {
    cantidad = 0;
    if (idMecanico <= 0) {
        return false;
    }
    return GestorArchivos::recorrer<OrdenServicio>(
        rutaOrdenes,
        [idMecanico, &cantidad](const OrdenServicio& orden) {
            if (orden.getIdMecanico() == idMecanico && orden.estaAbierta()) {
                ++cantidad;
            }
        }
    );
}

float OperacionesOrden::calcularTotal(const OrdenServicio& orden) {
    return orden.calcularTotal();
}

bool OperacionesOrden::obtenerPorID(const std::string& rutaOrdenes,
                                    int id,
                                    OrdenServicio& resultado) {
    return GestorArchivos::leerPorID<OrdenServicio>(rutaOrdenes, id, resultado);
}

} // namespace taller_v3
