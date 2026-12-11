#include "../vehiculos/Vehiculo.hpp"
#include "../vehiculos/OperacionesVehiculo.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "Estructura.h" 

#include <cstdio>
#include <cstring>
#include <ctime>
#include <fstream>
#include <iostream>
#include <vector>

int main() {
    using taller_v3::GestorArchivos;
    using taller_v3::OperacionesVehiculo;
    using taller_v3::Vehiculo;

    const std::string rutaVehiculos = "TallerMecanico_v3/pruebas/vehiculos_operaciones.bin";
    const std::string rutaOrdenes = "TallerMecanico_v3/pruebas/ordenes_operaciones.bin";
    std::remove(rutaVehiculos.c_str());
    std::remove(rutaOrdenes.c_str());

    if (!GestorArchivos::inicializarArchivo(rutaVehiculos) ||
        !GestorArchivos::inicializarArchivo(rutaOrdenes)) {
        std::cerr << "No se pudieron inicializar los archivos de prueba.\n";
        return 1;
    }

    Vehiculo datos("ABC123", "Toyota", "Corolla", 2020, 45000,
                   "Juan Perez", "12345678", "04141234567");
    int id1 = 0;
    if (!OperacionesVehiculo::registrar(rutaVehiculos, datos, id1) || id1 != 1) {
        std::cerr << "Fallo al registrar el primer vehículo.\n";
        return 1;
    }

    int idDuplicado = 0;
    if (OperacionesVehiculo::registrar(rutaVehiculos, datos, idDuplicado)) {
        std::cerr << "Se aceptó una placa duplicada.\n";
        return 1;
    }

    Vehiculo encontrado;
    if (!OperacionesVehiculo::obtenerPorPlaca(rutaVehiculos, "ABC123", encontrado) ||
        encontrado.getId() != 1) {
        std::cerr << "Fallo la búsqueda por placa.\n";
        return 1;
    }

    std::vector<Vehiculo> resultados;
    bool hayMas = false;
    if (!OperacionesVehiculo::buscarPropietarioParcial(
            rutaVehiculos, "JUAN", resultados, 5, hayMas) ||
        resultados.size() != 1 || hayMas) {
        std::cerr << "Fallo la búsqueda parcial por propietario.\n";
        return 1;
    }

    Vehiculo nuevosDatos("ABC123", "Toyota", "Corolla", 2022, 0,
                         "Juan Perez Actualizado", "12345678", "04140000000");
    if (!OperacionesVehiculo::actualizar(rutaVehiculos, 1, nuevosDatos) ||
        !OperacionesVehiculo::obtenerPorID(rutaVehiculos, 1, encontrado) ||
        encontrado.getAnio() != 2022 || encontrado.getKilometraje() != 45000) {
        std::cerr << "Fallo la actualización o se alteró el kilometraje.\n";
        return 1;
    }

    
    if (!OperacionesVehiculo::eliminarLogico(rutaVehiculos, 1, rutaOrdenes)) {
        std::cerr << "Fallo la baja lógica del vehículo sin órdenes.\n";
        return 1;
    }

    Vehiculo registroEliminado;
    if (!OperacionesVehiculo::obtenerPorID(rutaVehiculos, 1, registroEliminado) ||
        !registroEliminado.estaEliminado()) {
        std::cerr << "El vehículo eliminado dejó de ser recuperable por ID.\n";
        return 1;
    }

    Vehiculo datos2("XYZ789", "Ford", "Focus", 2019, 60000,
                    "Maria Lopez", "87654321", "04149999999");
    int id2 = 0;
    if (!OperacionesVehiculo::registrar(rutaVehiculos, datos2, id2) || id2 != 2) {
        std::cerr << "El siguiente ID no avanzó como se esperaba.\n";
        return 1;
    }

    ::OrdenServicio orden{};
    orden.id = 1;
    orden.idVehiculo = 2;
    std::strcpy(orden.estado, "CERRADA");
    orden.eliminado = false;
    const std::time_t ahora = std::time(nullptr);
    orden.fechaCreacion = ahora;
    orden.fechaUltimaModificacion = ahora;
    {
        std::ofstream salida(rutaOrdenes, std::ios::binary | std::ios::app);
        salida.write(reinterpret_cast<const char*>(&orden), sizeof(orden));
        if (!salida) {
            std::cerr << "No se pudo escribir la orden de prueba.\n";
            return 1;
        }
    }
    taller_v3::ArchivoHeader headerOrdenes{};
    if (!GestorArchivos::leerHeader(rutaOrdenes, headerOrdenes)) return 1;
    headerOrdenes.cantidadRegistros = 1;
    headerOrdenes.proximoID = 2;
    headerOrdenes.registrosActivos = 1;
    if (!GestorArchivos::actualizarHeader(rutaOrdenes, headerOrdenes)) return 1;

    if (OperacionesVehiculo::eliminarLogico(rutaVehiculos, 2, rutaOrdenes)) {
        std::cerr << "Se permitió eliminar un vehículo asociado a una orden.\n";
        return 1;
    }

    int activos = -1;
    if (!OperacionesVehiculo::contarActivos(rutaVehiculos, activos) || activos != 1) {
        std::cerr << "El conteo de vehículos activos no coincide.\n";
        return 1;
    }

    std::cout << "Registro de vehículo: OK\n";
    std::cout << "Placa duplicada rechazada: OK\n";
    std::cout << "Búsqueda por placa y propietario: OK\n";
    std::cout << "Actualización conserva kilometraje: OK\n";
    std::cout << "Baja lógica conserva el registro: OK\n";
    std::cout << "Baja bloqueada por orden asociada: OK\n";
    std::cout << "ID siguiente sin reutilizar el eliminado: OK\n";

    std::remove(rutaVehiculos.c_str());
    std::remove(rutaOrdenes.c_str());
    return 0;
}
