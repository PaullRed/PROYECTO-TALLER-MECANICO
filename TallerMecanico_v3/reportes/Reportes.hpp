#ifndef TALLER_V3_REPORTES_REPORTES_HPP
#define TALLER_V3_REPORTES_REPORTES_HPP

#include "../vehiculos/Vehiculo.hpp"

#include <cstddef>
#include <string>
#include <vector>

namespace taller_v3 {

struct FilaHistorialOrden {
    int idOrden = 0;
    std::string fechaApertura;
    std::string nombreMecanico;
    std::string estado;
    float total = 0.0F;
};

struct HistorialVehiculo {
    Vehiculo vehiculo;
    std::vector<FilaHistorialOrden> ordenes;
    float totalFacturadoCerradas = 0.0F;
};

struct FilaRepuestoUtilizado {
    int idRepuesto = 0;
    std::string codigo;
    std::string nombre;
    long long unidadesConsumidas = 0;
};

struct FilaFacturacionMecanico {
    int idMecanico = 0;
    std::string nombre;
    bool mecanicoDadoDeBaja = false;
    int ordenesCerradas = 0;
    float totalManoObra = 0.0F;
    float totalRepuestos = 0.0F;
    float totalFacturado = 0.0F;
};

// Los reportes calculan y entregan datos estructurados. La presentacion en
// consola corresponde a Interfaz, no a este modulo.
class Reportes {
public:
    static bool historialVehiculo(const std::string& placa,
                                  const std::string& rutaVehiculos,
                                  const std::string& rutaMecanicos,
                                  const std::string& rutaOrdenes,
                                  HistorialVehiculo& resultado);

    static bool repuestosMasUtilizados(const std::string& rutaRepuestos,
                                       const std::string& rutaOrdenes,
                                       std::vector<FilaRepuestoUtilizado>& resultado,
                                       std::size_t maxResultados = 10);

    static bool facturacionPorMecanico(const std::string& rutaMecanicos,
                                       const std::string& rutaOrdenes,
                                       std::vector<FilaFacturacionMecanico>& resultado);
};

} // namespace taller_v3

#endif
