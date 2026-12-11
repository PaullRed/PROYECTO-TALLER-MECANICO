#include "../taller/Taller.hpp"
#include "../taller/OperacionesTaller.hpp"
#include "../persistencia/GestorArchivos.hpp"

#include <cstdio>
#include <cstring>
#include <ctime>
#include <fstream>
#include <iostream>
#include <type_traits>

namespace {
struct TallerProyecto2 {
    char nombre[100];
    char rif[20];
    char direccion[200];
    char telefono[20];
    std::time_t fechaCreacion;
    std::time_t fechaUltimaModificacion;
};

bool escribirTallerProyecto2(const char* ruta) {
    TallerProyecto2 antiguo{};
    std::strcpy(antiguo.nombre, "Taller de compatibilidad");
    std::strcpy(antiguo.rif, "J-12345678-9");
    std::strcpy(antiguo.direccion, "Av. Principal");
    std::strcpy(antiguo.telefono, "0414-1234567");
    antiguo.fechaCreacion = 1700000000;
    antiguo.fechaUltimaModificacion = 1700000100;

    std::ofstream archivo(ruta, std::ios::binary | std::ios::trunc);
    if (!archivo.is_open()) return false;
    archivo.write(reinterpret_cast<const char*>(&antiguo), sizeof(antiguo));
    return static_cast<bool>(archivo);
}

void mostrar(const char* nombre, bool ok) {
    std::cout << nombre << ": " << (ok ? "OK" : "FALLO") << '\n';
}
}

int main() {
    static_assert(sizeof(TallerProyecto2) == 360, "Layout anterior inesperado");
    static_assert(std::is_trivially_copyable<TallerProyecto2>::value,
                  "Layout anterior debe ser trivialmente copiable");

    const std::string ruta = "TallerMecanico_v3/pruebas/taller_prueba.bin";
    const std::string rutaAntigua = "TallerMecanico_v3/pruebas/taller_v2_prueba.bin";
    std::remove(ruta.c_str());
    std::remove(rutaAntigua.c_str());

    taller_v3::Taller inicial("Autoservicio El Lago", "J-12345678-9",
                              "Av. Universidad", "0414-1234567");
    mostrar("Objeto completo y compatible", inicial.estaCompleto() &&
            sizeof(taller_v3::Taller) == 360 &&
            std::is_trivially_copyable<taller_v3::Taller>::value);

    const bool inicializado = taller_v3::OperacionesTaller::inicializar(ruta, inicial);
    mostrar("Inicializacion de taller.bin", inicializado);

    taller_v3::Taller leido;
    bool lectura = taller_v3::OperacionesTaller::obtener(ruta, leido);
    mostrar("Lectura del taller", lectura &&
            std::strcmp(leido.getNombre(), "Autoservicio El Lago") == 0);

    const std::time_t fechaCreacionOriginal = leido.getFechaCreacion();
    taller_v3::Taller datosNuevos("Autoservicio El Lago", "J-87654321-0",
                                  "Calle 10, local 2", "0424-7654321");
    bool actualizacion = taller_v3::OperacionesTaller::actualizar(ruta, datosNuevos);
    taller_v3::Taller actualizado;
    bool lecturaActualizada = taller_v3::OperacionesTaller::obtener(ruta, actualizado);
    mostrar("Actualizacion conserva fecha de creacion", actualizacion &&
            lecturaActualizada &&
            actualizado.getFechaCreacion() == fechaCreacionOriginal &&
            std::strcmp(actualizado.getRif(), "J-87654321-0") == 0);

    taller_v3::Taller intentoReinicializar("Otro taller", "J-11111111-1",
                                           "Otra direccion", "0412-0000000");
    bool noSobrescribe = taller_v3::OperacionesTaller::inicializar(ruta, intentoReinicializar);
    taller_v3::Taller despuesDeReinicializar;
    bool mantieneDatos = taller_v3::OperacionesTaller::obtener(ruta, despuesDeReinicializar);
    mostrar("Inicializacion no sobrescribe datos existentes", noSobrescribe &&
            mantieneDatos &&
            std::strcmp(despuesDeReinicializar.getNombre(), "Autoservicio El Lago") == 0);

    const std::string rifAnterior = actualizado.getRif();
    bool rifInvalido = !actualizado.setRif("") &&
                       std::strcmp(actualizado.getRif(), rifAnterior.c_str()) == 0;
    mostrar("RIF vacio rechazado sin alterar el valor", rifInvalido);

    bool archivoV2 = escribirTallerProyecto2(rutaAntigua.c_str());
    taller_v3::Taller leidoDesdeV2;
    bool compatibilidad = archivoV2 &&
        taller_v3::GestorArchivos::leerUnico(rutaAntigua, leidoDesdeV2) &&
        std::strcmp(leidoDesdeV2.getNombre(), "Taller de compatibilidad") == 0 &&
        leidoDesdeV2.getFechaCreacion() == static_cast<std::time_t>(1700000000);
    mostrar("Lectura byte a byte del layout del Proyecto 2", compatibilidad);

    std::cout << "Compatibilidad binaria: Taller " << sizeof(taller_v3::Taller)
              << " bytes: " << (sizeof(taller_v3::Taller) == 360 ? "OK" : "FALLO")
              << '\n';

    std::remove(ruta.c_str());
    std::remove(rutaAntigua.c_str());

    return (inicializado && lectura && actualizacion && lecturaActualizada &&
            noSobrescribe && mantieneDatos && rifInvalido && compatibilidad) ? 0 : 1;
}
