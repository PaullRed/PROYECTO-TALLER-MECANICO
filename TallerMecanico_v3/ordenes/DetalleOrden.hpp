#ifndef TALLER_V3_ORDENES_DETALLE_ORDEN_HPP
#define TALLER_V3_ORDENES_DETALLE_ORDEN_HPP

#include <cstddef>
#include <type_traits>

namespace taller_v3 {

namespace compatibilidad_v2 {
struct DetalleOrdenLayout {
    int idRepuesto;
    int cantidad;
    float precioUnitario;
};
} // namespace compatibilidad_v2

// Una línea del detalle conserva el ID del repuesto, la cantidad utilizada
// y el precio unitario histórico aplicado en esa orden.
class DetalleOrden {
private:
    int idRepuesto;
    int cantidad;
    float precioUnitario;

public:
    DetalleOrden();
    DetalleOrden(int idRepuesto, int cantidad, float precioUnitario);

    int getIdRepuesto() const;
    int getCantidad() const;
    float getPrecioUnitario() const;

    bool estaCompleto() const;
    bool sumarCantidad(int cantidadAdicional);
    static std::size_t tamanoEnBytes();
};

static_assert(sizeof(DetalleOrden) == sizeof(compatibilidad_v2::DetalleOrdenLayout),
              "DetalleOrden debe conservar el tamano del Proyecto 2");
static_assert(sizeof(DetalleOrden) == 12,
              "DetalleOrden debe ocupar 12 bytes en el entorno documentado");
static_assert(std::is_trivially_copyable<DetalleOrden>::value,
              "DetalleOrden debe ser trivialmente copiable");

} // namespace taller_v3

#endif
