#ifndef TALLER_V3_MECANICOS_OPERACIONES_MECANICO_HPP
#define TALLER_V3_MECANICOS_OPERACIONES_MECANICO_HPP

#include "Mecanico.hpp"

#include <string>
#include <vector>

namespace taller_v3 {

class OperacionesMecanico {
public:
    static bool registrar(const std::string& rutaArchivo,
                          const Mecanico& datos,
                          int& idAsignado);

    
    static bool obtenerPorID(const std::string& rutaArchivo,
                             int id,
                             Mecanico& resultado);

    
    static bool obtenerPorCedula(const std::string& rutaArchivo,
                                 const std::string& cedula,
                                 Mecanico& resultado);

    
    static bool darDeBajaLogico(const std::string& rutaMecanicos,
                                int id,
                                const std::string& rutaOrdenes);

    static bool listarTodos(const std::string& rutaArchivo,
                            std::vector<Mecanico>& resultados);

    static bool contarActivos(const std::string& rutaArchivo,
                              int& cantidadActivos);
};

} 

#endif
