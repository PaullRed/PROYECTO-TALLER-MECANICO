#include "DetalleOrden.hpp"

#include <limits>

namespace taller_v3 {

DetalleOrden::DetalleOrden()
    : idRepuesto(0), cantidad(0), precioUnitario(0.0F) {}

DetalleOrden::DetalleOrden(int idRepuestoValor, int cantidadValor,
                           float precioUnitarioValor)
    : idRepuesto(idRepuestoValor), cantidad(cantidadValor),
      precioUnitario(precioUnitarioValor) {}

int DetalleOrden::getIdRepuesto() const { return idRepuesto; }
int DetalleOrden::getCantidad() const { return cantidad; }
float DetalleOrden::getPrecioUnitario() const { return precioUnitario; }

bool DetalleOrden::estaCompleto() const {
    return idRepuesto > 0 && cantidad > 0 && precioUnitario > 0.0F;
}

bool DetalleOrden::sumarCantidad(int cantidadAdicional) {
    if (cantidadAdicional <= 0 || cantidad > std::numeric_limits<int>::max() - cantidadAdicional) {
        return false;
    }
    cantidad += cantidadAdicional;
    return true;
}

std::size_t DetalleOrden::tamanoEnBytes() {
    return sizeof(DetalleOrden);
}

} // namespace taller_v3
