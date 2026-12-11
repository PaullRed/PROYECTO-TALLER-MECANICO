#include "OrdenServicio.hpp"
#include "../utilidades/Validaciones.hpp"

#include <cmath>
#include <cstring>
#include <ctime>

namespace taller_v3 {

bool OrdenServicio::copiarTexto(char* destino, std::size_t capacidad,
                                const char* origen, bool permitirVacio) {
    if (destino == nullptr || origen == nullptr || capacidad == 0) {
        return false;
    }

    const std::size_t longitud = std::strlen(origen);
    if ((!permitirVacio && longitud == 0) || longitud >= capacidad) {
        return false;
    }

    std::memcpy(destino, origen, longitud + 1);
    return true;
}

bool OrdenServicio::fechaValida(const char* fecha) {
    return fecha != nullptr && Validaciones::fechaISOValida(fecha);
}

OrdenServicio::OrdenServicio()
    : id(0), idVehiculo(0), idMecanico(0), kilometrajeIngreso(0),
      manoObra(0.0F), numDetalles(0), eliminado(false),
      fechaCreacion(0), fechaUltimaModificacion(0) {
    fechaApertura[0] = '\0';
    fechaCierre[0] = '\0';
    estado[0] = '\0';
    descripcionFalla[0] = '\0';
}

OrdenServicio::OrdenServicio(int idValor, int idVehiculoValor, int idMecanicoValor,
                             const char* fechaAperturaValor,
                             const char* descripcionFallaValor,
                             int kilometrajeIngresoValor)
    : OrdenServicio() {
    if (idValor <= 0 || idVehiculoValor <= 0 || idMecanicoValor <= 0 ||
        kilometrajeIngresoValor < 0 || !fechaValida(fechaAperturaValor) ||
        !copiarTexto(descripcionFalla, sizeof(descripcionFalla), descripcionFallaValor)) {
        return;
    }

    id = idValor;
    idVehiculo = idVehiculoValor;
    idMecanico = idMecanicoValor;
    copiarTexto(fechaApertura, sizeof(fechaApertura), fechaAperturaValor);
    copiarTexto(estado, sizeof(estado), "ABIERTA");
    kilometrajeIngreso = kilometrajeIngresoValor;
    fechaCreacion = std::time(nullptr);
    fechaUltimaModificacion = fechaCreacion;
}

int OrdenServicio::getId() const { return id; }
int OrdenServicio::getIdVehiculo() const { return idVehiculo; }
int OrdenServicio::getIdMecanico() const { return idMecanico; }
const char* OrdenServicio::getFechaApertura() const { return fechaApertura; }
const char* OrdenServicio::getFechaCierre() const { return fechaCierre; }
const char* OrdenServicio::getEstado() const { return estado; }
const char* OrdenServicio::getDescripcionFalla() const { return descripcionFalla; }
int OrdenServicio::getKilometrajeIngreso() const { return kilometrajeIngreso; }
float OrdenServicio::getManoObra() const { return manoObra; }
int OrdenServicio::getNumDetalles() const { return numDetalles; }
bool OrdenServicio::estaEliminado() const { return eliminado; }
std::time_t OrdenServicio::getFechaCreacion() const { return fechaCreacion; }
std::time_t OrdenServicio::getFechaUltimaModificacion() const {
    return fechaUltimaModificacion;
}

bool OrdenServicio::estaAbierta() const { return std::strcmp(estado, "ABIERTA") == 0; }
bool OrdenServicio::estaCerrada() const { return std::strcmp(estado, "CERRADA") == 0; }
bool OrdenServicio::estaAnulada() const { return std::strcmp(estado, "ANULADA") == 0; }

bool OrdenServicio::agregarDetalle(int idRepuesto, int cantidad, float precioUnitario) {
    if (!estaAbierta() || idRepuesto <= 0 || cantidad <= 0 ||
        !std::isfinite(precioUnitario) || precioUnitario <= 0.0F ||
        numDetalles < 0 || numDetalles > MAX_DETALLES) {
        return false;
    }

    for (int indice = 0; indice < numDetalles; ++indice) {
        if (detalles[indice].getIdRepuesto() == idRepuesto) {
            if (!detalles[indice].sumarCantidad(cantidad)) {
                return false;
            }
            fechaUltimaModificacion = std::time(nullptr);
            return true;
        }
    }

    if (numDetalles >= MAX_DETALLES) {
        return false;
    }

    detalles[numDetalles] = DetalleOrden(idRepuesto, cantidad, precioUnitario);
    if (!detalles[numDetalles].estaCompleto()) {
        detalles[numDetalles] = DetalleOrden();
        return false;
    }

    ++numDetalles;
    fechaUltimaModificacion = std::time(nullptr);
    return true;
}

bool OrdenServicio::obtenerDetalle(int indice, DetalleOrden& resultado) const {
    if (indice < 0 || indice >= numDetalles || numDetalles > MAX_DETALLES) {
        return false;
    }
    resultado = detalles[indice];
    return true;
}

bool OrdenServicio::quitarDetalle(int idRepuesto, int& cantidadDevuelta) {
    if (!estaAbierta() || idRepuesto <= 0 || numDetalles < 0 ||
        numDetalles > MAX_DETALLES) {
        return false;
    }

    for (int indice = 0; indice < numDetalles; ++indice) {
        if (detalles[indice].getIdRepuesto() == idRepuesto) {
            cantidadDevuelta = detalles[indice].getCantidad();
            for (int mover = indice; mover < numDetalles - 1; ++mover) {
                detalles[mover] = detalles[mover + 1];
            }
            --numDetalles;
            detalles[numDetalles] = DetalleOrden();
            fechaUltimaModificacion = std::time(nullptr);
            return true;
        }
    }
    return false;
}

float OrdenServicio::calcularTotal() const {
    if (numDetalles < 0 || numDetalles > MAX_DETALLES) {
        return 0.0F;
    }

    float total = manoObra;
    for (int indice = 0; indice < numDetalles; ++indice) {
        total += static_cast<float>(detalles[indice].getCantidad()) *
                 detalles[indice].getPrecioUnitario();
    }
    return total;
}

bool OrdenServicio::cerrar(float manoObraValor, const char* fechaCierreValor) {
    if (!estaAbierta() || !std::isfinite(manoObraValor) || manoObraValor < 0.0F ||
        (numDetalles == 0 && manoObraValor <= 0.0F) || !fechaValida(fechaCierreValor)) {
        return false;
    }

    if (!copiarTexto(fechaCierre, sizeof(fechaCierre), fechaCierreValor) ||
        !setManoObra(manoObraValor) || !cambiarEstado("CERRADA")) {
        return false;
    }
    fechaUltimaModificacion = std::time(nullptr);
    return true;
}

bool OrdenServicio::anular() {
    if (estaAnulada()) {
        return false;
    }
    if (!cambiarEstado("ANULADA")) {
        return false;
    }
    fechaUltimaModificacion = std::time(nullptr);
    return true;
}

bool OrdenServicio::cambiarEstado(const char* nuevoEstado) {
    if (nuevoEstado == nullptr ||
        (std::strcmp(nuevoEstado, "ABIERTA") != 0 &&
         std::strcmp(nuevoEstado, "CERRADA") != 0 &&
         std::strcmp(nuevoEstado, "ANULADA") != 0)) {
        return false;
    }
    return copiarTexto(estado, sizeof(estado), nuevoEstado);
}

bool OrdenServicio::setEstado(const char* valor) {
    return cambiarEstado(valor);
}

bool OrdenServicio::setManoObra(float valor) {
    if (!std::isfinite(valor) || valor < 0.0F) {
        return false;
    }
    manoObra = valor;
    return true;
}

bool OrdenServicio::setEliminado(bool valor) {
    // Las órdenes no se eliminan en este sistema; solo se anulan.
    if (valor) {
        return false;
    }
    eliminado = false;
    return true;
}

bool OrdenServicio::setFechaUltimaModificacion(std::time_t valor) {
    if (valor <= 0) {
        return false;
    }
    fechaUltimaModificacion = valor;
    return true;
}

bool OrdenServicio::estaCompleto() const {
    if (id <= 0 || idVehiculo <= 0 || idMecanico <= 0 ||
        !fechaValida(fechaApertura) || descripcionFalla[0] == '\0' ||
        kilometrajeIngreso < 0 || !std::isfinite(manoObra) || manoObra < 0.0F ||
        numDetalles < 0 || numDetalles > MAX_DETALLES ||
        !(estaAbierta() || estaCerrada() || estaAnulada())) {
        return false;
    }

    if (estaCerrada() && !fechaValida(fechaCierre)) {
        return false;
    }
    if (estaAbierta() && fechaCierre[0] != '\0') {
        return false;
    }

    for (int indice = 0; indice < numDetalles; ++indice) {
        if (!detalles[indice].estaCompleto()) {
            return false;
        }
    }
    return true;
}

std::size_t OrdenServicio::tamanoEnBytes() {
    return sizeof(OrdenServicio);
}

} // namespace taller_v3
