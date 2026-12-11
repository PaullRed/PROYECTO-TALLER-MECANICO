#ifndef TALLER_V3_VEHICULOS_OPERACIONES_VEHICULO_HPP
#define TALLER_V3_VEHICULOS_OPERACIONES_VEHICULO_HPP

#include "Vehiculo.hpp"

#include <string>
#include <vector>

namespace taller_v3 {

class OperacionesVehiculo {
public:
    static bool registrar(const std::string& rutaArchivo,
                          const Vehiculo& datos,
                          int& idAsignado);

    // La consulta por ID devuelve también un registro eliminado.
    static bool obtenerPorID(const std::string& rutaArchivo,
                             int id,
                             Vehiculo& resultado);

    
    static bool obtenerPorPlaca(const std::string& rutaArchivo,
                                const std::string& placa,
                                Vehiculo& resultado);

    static bool buscarPropietarioParcial(const std::string& rutaArchivo,
                                         const std::string& fragmento,
                                         std::vector<Vehiculo>& resultados,
                                         std::size_t maxResultados,
                                         bool& hayMas);

    static bool actualizar(const std::string& rutaArchivo,
                           int id,
                           const Vehiculo& nuevosDatos);

    static bool eliminarLogico(const std::string& rutaVehiculos,
                               int id,
                               const std::string& rutaOrdenes);

    static bool listarActivos(const std::string& rutaArchivo,
                              std::vector<Vehiculo>& resultados);

    static bool contarActivos(const std::string& rutaArchivo,
                              int& cantidadActivos);
};

} // namespace taller_v3

#endif
