#include "../mecanicos/Mecanico.hpp"
#include "../mecanicos/OperacionesMecanico.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "Estructura.h"

#include <cstdio>
#include <cstring>
#include <fstream>
#include <iostream>

namespace {

bool crearArchivoOrdenes(const char* ruta, bool incluirOrdenAbierta, int idMecanico) {
    std::ofstream archivo(ruta, std::ios::binary | std::ios::trunc);
    if (!archivo.is_open()) {
        return false;
    }

    const taller_v3::ArchivoHeader header{
        incluirOrdenAbierta ? 1 : 0,
        incluirOrdenAbierta ? 2 : 1,
        incluirOrdenAbierta ? 1 : 0,
        1
    };
    archivo.write(reinterpret_cast<const char*>(&header), sizeof(header));

    if (incluirOrdenAbierta) {
        ::OrdenServicio orden{};
        orden.id = 1;
        orden.idMecanico = idMecanico;
        std::strcpy(orden.estado, "ABIERTA");
        archivo.write(reinterpret_cast<const char*>(&orden), sizeof(orden));
    }

    archivo.flush();
    return static_cast<bool>(archivo);
}

void mostrarPrueba(const char* nombre, bool correcta, bool& todasCorrectas) {
    std::cout << nombre << ": " << (correcta ? "OK" : "FALLO") << '\n';
    todasCorrectas = correcta && todasCorrectas;
}

} 

int main() {
    const char* rutaMecanicos = "TallerMecanico_v3/pruebas/mecanicos_prueba.bin";
    const char* rutaOrdenes = "TallerMecanico_v3/pruebas/ordenes_mecanico_prueba.bin";
    std::remove(rutaMecanicos);
    std::remove(rutaOrdenes);

    bool todasCorrectas = true;
    bool correcto = taller_v3::GestorArchivos::inicializarArchivo(rutaMecanicos);
    mostrarPrueba("Inicializacion del archivo", correcto, todasCorrectas);
    if (!correcto) {
        return 1;
    }

    taller_v3::Mecanico datos("Ana Torres", "12345678", "MOTOR", "2024-02-29");
    int idAsignado = 0;
    correcto = datos.estaCompleto() &&
               taller_v3::OperacionesMecanico::registrar(rutaMecanicos, datos, idAsignado) &&
               idAsignado == 1;
    mostrarPrueba("Registro de mecanico", correcto, todasCorrectas);
    if (!correcto) {
        return 1;
    }

    taller_v3::Mecanico duplicado("Luis Perez", "12345678", "FRENOS", "2023-06-10");
    int idDuplicado = 0;
    correcto = !taller_v3::OperacionesMecanico::registrar(
        rutaMecanicos, duplicado, idDuplicado);
    mostrarPrueba("Cedula duplicada rechazada", correcto, todasCorrectas);

    taller_v3::Mecanico encontrado;
    correcto = taller_v3::OperacionesMecanico::obtenerPorID(
                   rutaMecanicos, 1, encontrado) &&
               std::strcmp(encontrado.getNombre(), "Ana Torres") == 0;
    mostrarPrueba("Busqueda por ID", correcto, todasCorrectas);

    taller_v3::Mecanico porCedula;
    correcto = taller_v3::OperacionesMecanico::obtenerPorCedula(
                   rutaMecanicos, "12345678", porCedula) &&
               porCedula.getId() == 1;
    mostrarPrueba("Busqueda por cedula", correcto, todasCorrectas);

    correcto = !encontrado.setEspecialidad("MECANICA") &&
               std::strcmp(encontrado.getEspecialidad(), "MOTOR") == 0;
    mostrarPrueba("Especialidad invalida rechazada sin alterar el valor", correcto, todasCorrectas);

    taller_v3::Mecanico fechaInvalida("Mario Diaz", "87654321", "GENERAL", "2024-02-30");
    correcto = !fechaInvalida.estaCompleto();
    mostrarPrueba("Fecha de ingreso inexistente rechazada", correcto, todasCorrectas);

    correcto = crearArchivoOrdenes(rutaOrdenes, true, 1) &&
               !taller_v3::OperacionesMecanico::darDeBajaLogico(
                   rutaMecanicos, 1, rutaOrdenes);
    mostrarPrueba("Baja bloqueada por orden ABIERTA", correcto, todasCorrectas);

    correcto = crearArchivoOrdenes(rutaOrdenes, false, 1) &&
               taller_v3::OperacionesMecanico::darDeBajaLogico(
                   rutaMecanicos, 1, rutaOrdenes);
    mostrarPrueba("Baja permitida sin ordenes abiertas", correcto, todasCorrectas);

    correcto = taller_v3::OperacionesMecanico::obtenerPorID(
                   rutaMecanicos, 1, encontrado) && encontrado.estaEliminado();
    mostrarPrueba("Baja logica conserva el registro", correcto, todasCorrectas);

    int activos = -1;
    correcto = taller_v3::OperacionesMecanico::contarActivos(rutaMecanicos, activos) &&
               activos == 0;
    mostrarPrueba("Conteo de mecanicos activos", correcto, todasCorrectas);

    
    
    taller_v3::Mecanico nuevo("Ana Torres", "12345678", "MOTOR", "2025-01-15");
    int nuevoID = 0;
    correcto = taller_v3::OperacionesMecanico::registrar(
                   rutaMecanicos, nuevo, nuevoID) && nuevoID == 2;
    mostrarPrueba("Cedula reutilizable e ID historico no reutilizado", correcto, todasCorrectas);

    correcto = sizeof(taller_v3::Mecanico) == 176 &&
               taller_v3::Mecanico::tamanoEnBytes() == 176;
    mostrarPrueba("Compatibilidad de tamano: 176 bytes", correcto, todasCorrectas);

    std::remove(rutaMecanicos);
    std::remove(rutaOrdenes);

    return todasCorrectas ? 0 : 1;
}
