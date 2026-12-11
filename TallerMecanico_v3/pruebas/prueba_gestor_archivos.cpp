#include "../vehiculos/Vehiculo.hpp"
#include "../persistencia/GestorArchivos.hpp"

#include <cstdio>
#include <ctime>
#include <iostream>

int main() {
    using taller_v3::GestorArchivos;
    using taller_v3::Vehiculo;

    const std::string ruta = "TallerMecanico_v3/pruebas/vehiculos_prueba.bin";
    std::remove(ruta.c_str());

    if (!GestorArchivos::inicializarArchivo(ruta)) {
        std::cerr << "No se pudo inicializar el archivo de prueba.\n";
        return 1;
    }

    taller_v3::ArchivoHeader header{};
    if (!GestorArchivos::leerHeader(ruta, header)) {
        std::cerr << "No se pudo leer el header.\n";
        return 1;
    }

    const std::time_t ahora = std::time(nullptr);
    Vehiculo nuevo(
        header.proximoID, "ABC123", "Toyota", "Corolla", 2020, 45000,
        "Juan Perez", "12345678", "04141234567", false, ahora, ahora
    );

    if (!nuevo.estaCompleto() || !GestorArchivos::guardar(ruta, nuevo)) {
        std::cerr << "No se pudo guardar el vehiculo.\n";
        return 1;
    }

    Vehiculo leido;
    if (!GestorArchivos::leerPorID(ruta, 1, leido)) {
        std::cerr << "No se pudo leer el vehiculo por ID.\n";
        return 1;
    }

    if (!leido.setKilometraje(46000) ||
        !leido.setFechaUltimaModificacion(std::time(nullptr)) ||
        !GestorArchivos::sobrescribir(ruta, leido)) {
        std::cerr << "No se pudo sobrescribir el vehiculo.\n";
        return 1;
    }

    if (!GestorArchivos::marcarComoEliminado<Vehiculo>(ruta, 1)) {
        std::cerr << "No se pudo marcar el vehiculo como eliminado.\n";
        return 1;
    }

    int activos = -1;
    if (!GestorArchivos::contarActivos<Vehiculo>(ruta, activos)) {
        std::cerr << "No se pudo contar los registros activos.\n";
        return 1;
    }

    Vehiculo eliminado;
    if (!GestorArchivos::leerPorID(ruta, 1, eliminado) || !eliminado.estaEliminado()) {
        std::cerr << "El registro eliminado no se pudo recuperar por ID.\n";
        return 1;
    }

    int recorridos = 0;
    const bool recorridoCorrecto = GestorArchivos::recorrer<Vehiculo>(
        ruta, [&recorridos](const Vehiculo&) { ++recorridos; }
    );

    std::cout << "Registros totales: 1\n";
    std::cout << "Registros activos: " << activos << '\n';
    std::cout << "Registro eliminado recuperable por ID: "
              << (eliminado.estaEliminado() ? "SI" : "NO") << '\n';
    std::cout << "Recorrido correcto: " << (recorridoCorrecto ? "SI" : "NO") << '\n';
    std::cout << "Registros recorridos: " << recorridos << '\n';

    std::remove(ruta.c_str());
    return (activos == 0 && recorridoCorrecto && recorridos == 1) ? 0 : 1;
}
