#ifndef TALLER_V3_ORDENES_OPERACIONES_ORDEN_HPP
#define TALLER_V3_ORDENES_OPERACIONES_ORDEN_HPP

#include "OrdenServicio.hpp"

#include <string>

namespace taller_v3 {

class OperacionesOrden {
public:
    static bool abrir(const std::string& rutaOrdenes,
                      const std::string& rutaVehiculos,
                      const std::string& rutaMecanicos,
                      int idVehiculo,
                      int idMecanico,
                      int kilometrajeIngreso,
                      const char* descripcionFalla,
                      const char* fechaActual,
                      int& idOrdenAsignada);

    static bool agregarRepuesto(const std::string& rutaOrdenes,
                                const std::string& rutaRepuestos,
                                int idOrden,
                                int idRepuesto,
                                int cantidad);

    static bool quitarRepuesto(const std::string& rutaOrdenes,
                               const std::string& rutaRepuestos,
                               int idOrden,
                               int idRepuesto);

    static bool cerrar(const std::string& rutaOrdenes,
                       int idOrden,
                       float manoObra,
                       const char* fechaCierre);

    static bool anular(const std::string& rutaOrdenes,
                       const std::string& rutaRepuestos,
                       int idOrden);

    static bool contarAbiertasPorMecanico(const std::string& rutaOrdenes,
                                          int idMecanico,
                                          int& cantidad);

    static float calcularTotal(const OrdenServicio& orden);

    // Devuelve también órdenes anuladas: su información sigue siendo histórica.
    static bool obtenerPorID(const std::string& rutaOrdenes,
                             int id,
                             OrdenServicio& resultado);
};

} // namespace taller_v3

#endif
