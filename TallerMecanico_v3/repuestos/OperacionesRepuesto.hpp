#ifndef TALLER_V3_REPUESTOS_OPERACIONES_REPUESTO_HPP
#define TALLER_V3_REPUESTOS_OPERACIONES_REPUESTO_HPP

#include "Repuesto.hpp"

#include <string>
#include <vector>

namespace taller_v3 {

class OperacionesRepuesto {
public:
    static bool registrar(const std::string& rutaArchivo,
                          const Repuesto& datos,
                          int& idAsignado);

    
    static bool obtenerPorID(const std::string& rutaArchivo,
                             int id,
                             Repuesto& resultado);

    
    static bool obtenerPorCodigo(const std::string& rutaArchivo,
                                 const std::string& codigo,
                                 Repuesto& resultado);

    static bool buscarNombreParcial(const std::string& rutaArchivo,
                                    const std::string& fragmento,
                                    std::vector<Repuesto>& resultados,
                                    std::size_t maxResultados,
                                    bool& hayMas);

    static bool registrarEntradaMercancia(const std::string& rutaArchivo,
                                          int idRepuesto,
                                          int cantidad);

    static bool cambiarPrecio(const std::string& rutaArchivo,
                              int idRepuesto,
                              float nuevoPrecio);

    
    static bool eliminarLogico(const std::string& rutaRepuestos,
                               int id,
                               const std::string& rutaOrdenes);

    static bool listarActivos(const std::string& rutaArchivo,
                              std::vector<Repuesto>& resultados);

    static bool contarActivos(const std::string& rutaArchivo,
                              int& cantidadActivos);
};

} 

#endif
