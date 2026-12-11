#include "../ordenes/DetalleOrden.hpp"
#include "../ordenes/OrdenServicio.hpp"
#include "../ordenes/OperacionesOrden.hpp"
#include "../vehiculos/Vehiculo.hpp"
#include "../vehiculos/OperacionesVehiculo.hpp"
#include "../mecanicos/Mecanico.hpp"
#include "../mecanicos/OperacionesMecanico.hpp"
#include "../repuestos/Repuesto.hpp"
#include "../repuestos/OperacionesRepuesto.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "Estructura.h" 

#include <cstdio>
#include <cstring>
#include <fstream>
#include <iostream>
#include <limits>
#include <type_traits>

namespace {

void mostrarPrueba(const char* nombre, bool correcta, bool& todasCorrectas) {
    std::cout << nombre << ": " << (correcta ? "OK" : "FALLO") << '\n';
    todasCorrectas = correcta && todasCorrectas;
}

bool crearRegistroLegacyOrden(const std::string& ruta) {
    std::remove(ruta.c_str());
    const taller_v3::ArchivoHeader header{1, 2, 1, 1};
    ::OrdenServicio orden{};
    orden.id = 1;
    orden.idVehiculo = 8;
    orden.idMecanico = 3;
    std::strcpy(orden.fechaApertura, "2026-10-01");
    std::strcpy(orden.estado, "CERRADA");
    std::strcpy(orden.descripcionFalla, "Prueba de compatibilidad");
    orden.kilometrajeIngreso = 12000;
    orden.manoObra = 35.0F;
    orden.detalles[0].idRepuesto = 4;
    orden.detalles[0].cantidad = 2;
    orden.detalles[0].precioUnitario = 17.5F;
    orden.numDetalles = 1;
    orden.eliminado = false;

    std::ofstream salida(ruta, std::ios::binary | std::ios::trunc);
    if (!salida.is_open()) {
        return false;
    }
    salida.write(reinterpret_cast<const char*>(&header), sizeof(header));
    salida.write(reinterpret_cast<const char*>(&orden), sizeof(orden));
    salida.flush();
    return static_cast<bool>(salida);
}

} 

int main() {
    using namespace taller_v3;

    const std::string base = "TallerMecanico_v3/pruebas/";
    const std::string rutaVehiculos = base + "vehiculos_orden_prueba.bin";
    const std::string rutaMecanicos = base + "mecanicos_orden_prueba.bin";
    const std::string rutaRepuestos = base + "repuestos_orden_prueba.bin";
    const std::string rutaOrdenes = base + "ordenes_prueba.bin";
    const std::string rutaLegacy = base + "orden_legacy_prueba.bin";

    std::remove(rutaVehiculos.c_str());
    std::remove(rutaMecanicos.c_str());
    std::remove(rutaRepuestos.c_str());
    std::remove(rutaOrdenes.c_str());
    std::remove(rutaLegacy.c_str());

    bool todasCorrectas = true;
    bool correcto = GestorArchivos::inicializarArchivo(rutaVehiculos) &&
                    GestorArchivos::inicializarArchivo(rutaMecanicos) &&
                    GestorArchivos::inicializarArchivo(rutaRepuestos) &&
                    GestorArchivos::inicializarArchivo(rutaOrdenes);
    mostrarPrueba("Inicializacion de archivos", correcto, todasCorrectas);
    if (!correcto) return 1;

    taller_v3::Vehiculo vehiculo1("ABC123", "Toyota", "Corolla", 2020, 45000,
                       "Juan Perez", "11111111", "04141111111");
    int idVehiculo1 = 0;
    correcto = OperacionesVehiculo::registrar(rutaVehiculos, vehiculo1, idVehiculo1) &&
               idVehiculo1 == 1;
    mostrarPrueba("Preparacion de vehiculo", correcto, todasCorrectas);

    taller_v3::Mecanico mecanico1("Carlos Perez", "22222222", "MOTOR", "2020-01-15");
    int idMecanico1 = 0;
    correcto = OperacionesMecanico::registrar(rutaMecanicos, mecanico1, idMecanico1) &&
               idMecanico1 == 1;
    mostrarPrueba("Preparacion de mecanico", correcto, todasCorrectas);

    taller_v3::Repuesto repuesto1("FIL-001", "Filtro de aceite", "Bosch", 25.0F, 10, 2);
    taller_v3::Repuesto repuesto2("ACE-002", "Aceite 10W40", "Castrol", 10.0F, 8, 2);
    int idRepuesto1 = 0;
    int idRepuesto2 = 0;
    correcto = OperacionesRepuesto::registrar(rutaRepuestos, repuesto1, idRepuesto1) &&
               OperacionesRepuesto::registrar(rutaRepuestos, repuesto2, idRepuesto2) &&
               idRepuesto1 == 1 && idRepuesto2 == 2;
    mostrarPrueba("Preparacion de repuestos", correcto, todasCorrectas);

    int idOrden = 0;
    correcto = OperacionesOrden::abrir(rutaOrdenes, rutaVehiculos, rutaMecanicos,
                                      1, 1, 46000, "Mantenimiento general",
                                      "2026-12-01", idOrden) && idOrden == 1;
    mostrarPrueba("Apertura de orden y actualizacion de kilometraje", correcto, todasCorrectas);

    taller_v3::Vehiculo vehiculoActual;
    correcto = OperacionesVehiculo::obtenerPorID(rutaVehiculos, 1, vehiculoActual) &&
               vehiculoActual.getKilometraje() == 46000;
    mostrarPrueba("Kilometraje del vehiculo actualizado", correcto, todasCorrectas);

    int idOrdenDuplicada = 0;
    correcto = !OperacionesOrden::abrir(rutaOrdenes, rutaVehiculos, rutaMecanicos,
                                       1, 1, 47000, "Segunda orden no permitida",
                                       "2026-12-02", idOrdenDuplicada);
    mostrarPrueba("Un vehiculo con orden ABIERTA no puede abrir otra", correcto, todasCorrectas);

    correcto = !OperacionesOrden::abrir(rutaOrdenes, rutaVehiculos, rutaMecanicos,
                                       1, 1, 45999, "Kilometraje menor",
                                       "2026-12-02", idOrdenDuplicada);
    mostrarPrueba("Kilometraje de ingreso menor rechazado", correcto, todasCorrectas);

    correcto = !OperacionesOrden::agregarRepuesto(rutaOrdenes, rutaRepuestos, 1, 1, 0) &&
               !OperacionesOrden::agregarRepuesto(rutaOrdenes, rutaRepuestos, 1, 1, 11);
    mostrarPrueba("Cantidad no positiva o stock insuficiente rechazados", correcto, todasCorrectas);

    correcto = OperacionesOrden::agregarRepuesto(rutaOrdenes, rutaRepuestos, 1, 1, 2) &&
               OperacionesOrden::agregarRepuesto(rutaOrdenes, rutaRepuestos, 1, 1, 1);
    taller_v3::Repuesto repuestoActual;
    taller_v3::OrdenServicio ordenActual;
    taller_v3::DetalleOrden detalleActual;
    correcto = correcto &&
               OperacionesRepuesto::obtenerPorID(rutaRepuestos, 1, repuestoActual) &&
               repuestoActual.getStock() == 7 &&
               OperacionesOrden::obtenerPorID(rutaOrdenes, 1, ordenActual) &&
               ordenActual.getNumDetalles() == 1 &&
               ordenActual.obtenerDetalle(0, detalleActual) &&
               detalleActual.getCantidad() == 3 &&
               detalleActual.getPrecioUnitario() == 25.0F;
    mostrarPrueba("Agregar repuesto descuenta stock y acumula la misma linea", correcto, todasCorrectas);

    correcto = OperacionesRepuesto::cambiarPrecio(rutaRepuestos, 1, 30.0F) &&
               OperacionesOrden::agregarRepuesto(rutaOrdenes, rutaRepuestos, 1, 1, 1) &&
               OperacionesOrden::obtenerPorID(rutaOrdenes, 1, ordenActual) &&
               ordenActual.obtenerDetalle(0, detalleActual) &&
               detalleActual.getCantidad() == 4 &&
               detalleActual.getPrecioUnitario() == 25.0F;
    mostrarPrueba("El detalle conserva el precio historico al cambiar el precio actual", correcto, todasCorrectas);

    correcto = OperacionesOrden::agregarRepuesto(rutaOrdenes, rutaRepuestos, 1, 2, 1) &&
               OperacionesOrden::obtenerPorID(rutaOrdenes, 1, ordenActual) &&
               ordenActual.getNumDetalles() == 2 &&
               OperacionesOrden::calcularTotal(ordenActual) == 110.0F;
    mostrarPrueba("Detalle adicional y calculo del total", correcto, todasCorrectas);

    correcto = OperacionesOrden::quitarRepuesto(rutaOrdenes, rutaRepuestos, 1, 2) &&
               OperacionesRepuesto::obtenerPorID(rutaRepuestos, 2, repuestoActual) &&
               repuestoActual.getStock() == 8 &&
               OperacionesOrden::obtenerPorID(rutaOrdenes, 1, ordenActual) &&
               ordenActual.getNumDetalles() == 1;
    mostrarPrueba("Quitar linea devuelve unidades al inventario", correcto, todasCorrectas);

    correcto = !OperacionesOrden::cerrar(rutaOrdenes, 1, -1.0F, "2026-12-03") &&
               !OperacionesOrden::cerrar(rutaOrdenes, 1, 10.0F, "2026-02-30") &&
               OperacionesOrden::cerrar(rutaOrdenes, 1, 20.0F, "2026-12-03");
    mostrarPrueba("Cierre rechaza datos invalidos y acepta los validos", correcto, todasCorrectas);

    correcto = !OperacionesOrden::agregarRepuesto(rutaOrdenes, rutaRepuestos, 1, 1, 1) &&
               !OperacionesOrden::quitarRepuesto(rutaOrdenes, rutaRepuestos, 1, 1) &&
               OperacionesOrden::obtenerPorID(rutaOrdenes, 1, ordenActual) &&
               ordenActual.estaCerrada();
    mostrarPrueba("Orden cerrada no permite modificar sus lineas", correcto, todasCorrectas);

    correcto = OperacionesOrden::anular(rutaOrdenes, rutaRepuestos, 1) &&
               OperacionesOrden::obtenerPorID(rutaOrdenes, 1, ordenActual) &&
               ordenActual.estaAnulada() &&
               OperacionesRepuesto::obtenerPorID(rutaRepuestos, 1, repuestoActual) &&
               repuestoActual.getStock() == 10;
    mostrarPrueba("Anular orden cerrada devuelve el stock y conserva historial", correcto, todasCorrectas);

    correcto = !OperacionesOrden::anular(rutaOrdenes, rutaRepuestos, 1);
    mostrarPrueba("Una orden ANULADA no puede anularse nuevamente", correcto, todasCorrectas);

    
    taller_v3::Vehiculo vehiculo2("DEF234", "Ford", "Focus", 2019, 30000,
                                  "Maria Lopez", "33333333", "04142222222");
    taller_v3::Vehiculo vehiculo3("GHI345", "Chevrolet", "Aveo", 2018, 25000,
                                  "Pedro Diaz", "44444444", "04143333333");
    taller_v3::Vehiculo vehiculo4("JKL456", "Nissan", "Sentra", 2021, 20000,
                                  "Ana Ruiz", "55555555", "04144444444");
    taller_v3::Vehiculo vehiculo5("MNO567", "Honda", "Civic", 2022, 15000,
                                  "Luis Mora", "66666666", "04145555555");
    int idVehiculo2 = 0, idVehiculo3 = 0, idVehiculo4 = 0, idVehiculo5 = 0;
    correcto = OperacionesVehiculo::registrar(rutaVehiculos, vehiculo2, idVehiculo2) &&
               OperacionesVehiculo::registrar(rutaVehiculos, vehiculo3, idVehiculo3) &&
               OperacionesVehiculo::registrar(rutaVehiculos, vehiculo4, idVehiculo4) &&
               OperacionesVehiculo::registrar(rutaVehiculos, vehiculo5, idVehiculo5);
    mostrarPrueba("Preparacion de vehiculos para limite del mecanico", correcto, todasCorrectas);

    int idOrden2 = 0, idOrden3 = 0, idOrden4 = 0, idOrden5 = 0;
    correcto = correcto &&
               OperacionesOrden::abrir(rutaOrdenes, rutaVehiculos, rutaMecanicos,
                                       idVehiculo2, 1, 31000, "Servicio dos", "2026-12-04", idOrden2) &&
               OperacionesOrden::abrir(rutaOrdenes, rutaVehiculos, rutaMecanicos,
                                       idVehiculo3, 1, 26000, "Servicio tres", "2026-12-04", idOrden3) &&
               OperacionesOrden::abrir(rutaOrdenes, rutaVehiculos, rutaMecanicos,
                                       idVehiculo4, 1, 21000, "Servicio cuatro", "2026-12-04", idOrden4) &&
               idOrden2 == 2 && idOrden3 == 3 && idOrden4 == 4;
    mostrarPrueba("Un mecanico puede tener hasta tres ordenes ABIERTAS", correcto, todasCorrectas);

    correcto = !OperacionesOrden::abrir(rutaOrdenes, rutaVehiculos, rutaMecanicos,
                                        idVehiculo5, 1, 16000, "Servicio cinco", "2026-12-04", idOrden5);
    mostrarPrueba("Cuarta orden ABIERTA del mismo mecanico rechazada", correcto, todasCorrectas);

    correcto = OperacionesOrden::cerrar(rutaOrdenes, idOrden2, 10.0F, "2026-12-05") &&
               OperacionesOrden::abrir(rutaOrdenes, rutaVehiculos, rutaMecanicos,
                                       idVehiculo5, 1, 16000, "Servicio cinco", "2026-12-05", idOrden5) &&
               idOrden5 == 5;
    mostrarPrueba("Cerrar una orden libera capacidad para asignar otra", correcto, todasCorrectas);

    correcto = OperacionesOrden::agregarRepuesto(rutaOrdenes, rutaRepuestos, idOrden3, 1, 2) &&
               OperacionesOrden::anular(rutaOrdenes, rutaRepuestos, idOrden3) &&
               OperacionesRepuesto::obtenerPorID(rutaRepuestos, 1, repuestoActual) &&
               repuestoActual.getStock() == 10;
    mostrarPrueba("Anular orden ABIERTA devuelve los repuestos al inventario", correcto, todasCorrectas);

    taller_v3::OrdenServicio ordenLimite(99, 9, 9, "2026-12-05", "Prueba limite de detalles", 1000);
    bool limiteCorrecto = ordenLimite.estaCompleto();
    for (int id = 1; id <= taller_v3::OrdenServicio::MAX_DETALLES; ++id) {
        limiteCorrecto = limiteCorrecto && ordenLimite.agregarDetalle(id, 1, 1.0F);
    }
    limiteCorrecto = limiteCorrecto && ordenLimite.getNumDetalles() == 15 &&
                     !ordenLimite.agregarDetalle(16, 1, 1.0F);
    mostrarPrueba("Limite maximo de 15 detalles", limiteCorrecto, todasCorrectas);

    int cantidadQuitada = 0;
    correcto = ordenLimite.quitarDetalle(8, cantidadQuitada) && cantidadQuitada == 1 &&
               ordenLimite.getNumDetalles() == 14;
    mostrarPrueba("Quitar detalle compacta el arreglo sin dejar huecos", correcto, todasCorrectas);

    correcto = crearRegistroLegacyOrden(rutaLegacy);
    taller_v3::OrdenServicio ordenLegacy;
    correcto = correcto && GestorArchivos::leerPorID<taller_v3::OrdenServicio>(rutaLegacy, 1, ordenLegacy) &&
               ordenLegacy.getIdVehiculo() == 8 && ordenLegacy.getIdMecanico() == 3 &&
               ordenLegacy.getNumDetalles() == 1 &&
               ordenLegacy.obtenerDetalle(0, detalleActual) &&
               detalleActual.getIdRepuesto() == 4 &&
               detalleActual.getPrecioUnitario() == 17.5F;
    mostrarPrueba("Lectura de registro binario con layout del Proyecto 2", correcto, todasCorrectas);

    correcto = sizeof(taller_v3::DetalleOrden) == 12 && taller_v3::DetalleOrden::tamanoEnBytes() == 12 &&
               sizeof(taller_v3::OrdenServicio) == 464 && taller_v3::OrdenServicio::tamanoEnBytes() == 464 &&
               std::is_trivially_copyable<taller_v3::OrdenServicio>::value &&
               std::is_trivially_copyable<taller_v3::DetalleOrden>::value;
    mostrarPrueba("Compatibilidad binaria: Detalle 12 bytes y Orden 464 bytes", correcto, todasCorrectas);

    std::remove(rutaVehiculos.c_str());
    std::remove(rutaMecanicos.c_str());
    std::remove(rutaRepuestos.c_str());
    std::remove(rutaOrdenes.c_str());
    std::remove(rutaLegacy.c_str());

    return todasCorrectas ? 0 : 1;
}
