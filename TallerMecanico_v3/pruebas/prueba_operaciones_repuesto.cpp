#include "../repuestos/Repuesto.hpp"
#include "../repuestos/OperacionesRepuesto.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "Estructura.h"

#include <cstdio>
#include <cstring>
#include <fstream>
#include <iostream>
#include <limits>
#include <vector>

namespace {

bool crearArchivoOrdenes(const char* ruta, bool incluirReferencia, int idRepuesto) {
    std::ofstream archivo(ruta, std::ios::binary | std::ios::trunc);
    if (!archivo.is_open()) {
        return false;
    }

    const taller_v3::ArchivoHeader header{
        incluirReferencia ? 1 : 0,
        incluirReferencia ? 2 : 1,
        incluirReferencia ? 1 : 0,
        1
    };
    archivo.write(reinterpret_cast<const char*>(&header), sizeof(header));

    if (incluirReferencia) {
        ::OrdenServicio orden{};
        orden.id = 1;
        orden.numDetalles = 1;
        orden.detalles[0].idRepuesto = idRepuesto;
        std::strcpy(orden.estado, "CERRADA");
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
    const char* rutaRepuestos = "TallerMecanico_v3/pruebas/repuestos_prueba.bin";
    const char* rutaOrdenes = "TallerMecanico_v3/pruebas/ordenes_repuesto_prueba.bin";
    std::remove(rutaRepuestos);
    std::remove(rutaOrdenes);

    bool todasCorrectas = true;
    bool correcto = taller_v3::GestorArchivos::inicializarArchivo(rutaRepuestos);
    mostrarPrueba("Inicializacion del archivo", correcto, todasCorrectas);
    if (!correcto) {
        return 1;
    }

    taller_v3::Repuesto datos("FIL-001", "Filtro de aceite", "Bosch", 25.50F, 10, 2);
    int idAsignado = 0;
    correcto = datos.estaCompleto() &&
               taller_v3::OperacionesRepuesto::registrar(rutaRepuestos, datos, idAsignado) &&
               idAsignado == 1;
    mostrarPrueba("Registro de repuesto", correcto, todasCorrectas);
    if (!correcto) {
        return 1;
    }

    taller_v3::Repuesto duplicado("FIL-001", "Filtro de aire", "Mann", 18.0F, 5, 1);
    int idDuplicado = 0;
    correcto = !taller_v3::OperacionesRepuesto::registrar(
        rutaRepuestos, duplicado, idDuplicado);
    mostrarPrueba("Codigo duplicado rechazado", correcto, todasCorrectas);

    taller_v3::Repuesto encontrado;
    correcto = taller_v3::OperacionesRepuesto::obtenerPorID(
                   rutaRepuestos, 1, encontrado) &&
               std::strcmp(encontrado.getNombre(), "Filtro de aceite") == 0;
    mostrarPrueba("Busqueda por ID", correcto, todasCorrectas);

    taller_v3::Repuesto porCodigo;
    correcto = taller_v3::OperacionesRepuesto::obtenerPorCodigo(
                   rutaRepuestos, "FIL-001", porCodigo) &&
               porCodigo.getId() == 1;
    mostrarPrueba("Busqueda por codigo", correcto, todasCorrectas);

    std::vector<taller_v3::Repuesto> resultados;
    bool hayMas = false;
    correcto = taller_v3::OperacionesRepuesto::buscarNombreParcial(
                   rutaRepuestos, "ACEITE", resultados, 5, hayMas) &&
               resultados.size() == 1 && !hayMas;
    mostrarPrueba("Busqueda parcial sin distinguir mayusculas", correcto, todasCorrectas);

    correcto = !encontrado.setPrecio(0.0F) && encontrado.getPrecio() == 25.50F &&
               !encontrado.setStock(-1) && encontrado.getStock() == 10 &&
               !encontrado.setStockMinimo(-1) && encontrado.getStockMinimo() == 2;
    mostrarPrueba("Precio y stocks invalidos rechazados sin alterar valores", correcto, todasCorrectas);

    correcto = taller_v3::OperacionesRepuesto::registrarEntradaMercancia(
                   rutaRepuestos, 1, 5) &&
               taller_v3::OperacionesRepuesto::obtenerPorID(
                   rutaRepuestos, 1, encontrado) && encontrado.getStock() == 15;
    mostrarPrueba("Entrada de mercancia aumenta el stock", correcto, todasCorrectas);

    correcto = !taller_v3::OperacionesRepuesto::registrarEntradaMercancia(
                   rutaRepuestos, 1, 0);
    mostrarPrueba("Entrada con cantidad no positiva rechazada", correcto, todasCorrectas);

    correcto = !taller_v3::OperacionesRepuesto::registrarEntradaMercancia(
                   rutaRepuestos, 1, std::numeric_limits<int>::max()) &&
               taller_v3::OperacionesRepuesto::obtenerPorID(
                   rutaRepuestos, 1, encontrado) && encontrado.getStock() == 15;
    mostrarPrueba("Desbordamiento del stock rechazado", correcto, todasCorrectas);

    correcto = taller_v3::OperacionesRepuesto::cambiarPrecio(rutaRepuestos, 1, 30.0F) &&
               taller_v3::OperacionesRepuesto::obtenerPorID(
                   rutaRepuestos, 1, encontrado) && encontrado.getPrecio() == 30.0F;
    mostrarPrueba("Cambio de precio actual", correcto, todasCorrectas);

    correcto = !taller_v3::OperacionesRepuesto::cambiarPrecio(rutaRepuestos, 1, -2.0F);
    mostrarPrueba("Precio nuevo invalido rechazado", correcto, todasCorrectas);

    correcto = crearArchivoOrdenes(rutaOrdenes, true, 1) &&
               !taller_v3::OperacionesRepuesto::eliminarLogico(
                   rutaRepuestos, 1, rutaOrdenes);
    mostrarPrueba("Baja bloqueada por detalle historico de una orden", correcto, todasCorrectas);

    correcto = crearArchivoOrdenes(rutaOrdenes, false, 1) &&
               taller_v3::OperacionesRepuesto::eliminarLogico(
                   rutaRepuestos, 1, rutaOrdenes);
    mostrarPrueba("Baja permitida cuando no hay referencias", correcto, todasCorrectas);

    correcto = taller_v3::OperacionesRepuesto::obtenerPorID(
                   rutaRepuestos, 1, encontrado) && encontrado.estaEliminado();
    mostrarPrueba("Baja logica conserva el registro", correcto, todasCorrectas);

    int activos = -1;
    correcto = taller_v3::OperacionesRepuesto::contarActivos(rutaRepuestos, activos) &&
               activos == 0;
    mostrarPrueba("Conteo de repuestos activos", correcto, todasCorrectas);

    taller_v3::Repuesto nuevo("FIL-001", "Filtro nuevo", "Bosch", 29.0F, 4, 1);
    int nuevoID = 0;
    correcto = taller_v3::OperacionesRepuesto::registrar(
                   rutaRepuestos, nuevo, nuevoID) && nuevoID == 2;
    mostrarPrueba("Codigo reutilizable e ID historico no reutilizado", correcto, todasCorrectas);

    correcto = sizeof(taller_v3::Repuesto) == 208 &&
               taller_v3::Repuesto::tamanoEnBytes() == 208;
    mostrarPrueba("Compatibilidad de tamano: 208 bytes", correcto, todasCorrectas);

    std::remove(rutaRepuestos);
    std::remove(rutaOrdenes);

    return todasCorrectas ? 0 : 1;
}
