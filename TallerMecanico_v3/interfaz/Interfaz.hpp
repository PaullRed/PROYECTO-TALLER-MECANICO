#ifndef TALLER_V3_INTERFAZ_INTERFAZ_HPP
#define TALLER_V3_INTERFAZ_INTERFAZ_HPP

#include <string>

namespace taller_v3 {

class Interfaz {
private:
    std::string rutaTaller;
    std::string rutaVehiculos;
    std::string rutaMecanicos;
    std::string rutaRepuestos;
    std::string rutaOrdenes;

    void menuPrincipal();
    void menuTaller();
    void menuVehiculos();
    void menuMecanicos();
    void menuRepuestos();
    void menuOrdenes();
    void menuReportes();
    void menuMantenimiento();

    void mostrarVehiculo(const class Vehiculo& vehiculo) const;
    void mostrarMecanico(const class Mecanico& mecanico) const;
    void mostrarRepuesto(const class Repuesto& repuesto) const;
    void mostrarOrden(const class OrdenServicio& orden) const;

public:
    Interfaz(const std::string& rutaTaller,
             const std::string& rutaVehiculos,
             const std::string& rutaMecanicos,
             const std::string& rutaRepuestos,
             const std::string& rutaOrdenes);

    // Ejecuta el ciclo principal de menus. No abre ni modifica archivos directamente.
    void ejecutar();
};

} // namespace taller_v3

#endif
