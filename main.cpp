#include "persistencia/GestorArchivos.hpp"
#include "taller/Taller.hpp"
#include "taller/OperacionesTaller.hpp"
#include "interfaz/Interfaz.hpp"

#include <filesystem>
#include <iostream>
#include <string>

namespace {

const std::string RUTA_TALLER = "datos/taller.bin";
const std::string RUTA_VEHICULOS = "datos/vehiculos.bin";
const std::string RUTA_MECANICOS = "datos/mecanicos.bin";
const std::string RUTA_REPUESTOS = "datos/repuestos.bin";
const std::string RUTA_ORDENES = "datos/ordenes.bin";

bool inicializarSistema() {
    std::error_code error;
    std::filesystem::create_directories("datos", error);
    if (error) {
        std::cerr << "No se pudo preparar la carpeta datos/: "
                  << error.message() << '\n';
        return false;
    }

    const taller_v3::Taller datosIniciales(
        "Autoservicio El Lago",
        "J-12345678-9",
        "Av. 5 de Julio, Maracaibo",
        "0412-1234567"
    );

    if (!taller_v3::OperacionesTaller::inicializar(RUTA_TALLER, datosIniciales)) {
        std::cerr << "No se pudo inicializar o leer taller.bin.\n";
        return false;
    }

    if (!taller_v3::GestorArchivos::inicializarArchivo(RUTA_VEHICULOS) ||
        !taller_v3::GestorArchivos::inicializarArchivo(RUTA_MECANICOS) ||
        !taller_v3::GestorArchivos::inicializarArchivo(RUTA_REPUESTOS) ||
        !taller_v3::GestorArchivos::inicializarArchivo(RUTA_ORDENES)) {
        std::cerr << "No se pudo inicializar uno o mas archivos de entidades.\n";
        return false;
    }

    return true;
}

} // namespace

int main() {
    if (!inicializarSistema()) {
        return 1;
    }

    taller_v3::Interfaz interfaz(
        RUTA_TALLER,
        RUTA_VEHICULOS,
        RUTA_MECANICOS,
        RUTA_REPUESTOS,
        RUTA_ORDENES
    );
    interfaz.ejecutar();
    return 0;
}
