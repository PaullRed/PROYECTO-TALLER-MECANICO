#include "../mantenimiento/Mantenimiento.hpp"
#include "../reportes/Reportes.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "../taller/OperacionesTaller.hpp"
#include "../vehiculos/OperacionesVehiculo.hpp"
#include "../mecanicos/OperacionesMecanico.hpp"
#include "../repuestos/OperacionesRepuesto.hpp"
#include "../ordenes/OperacionesOrden.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

namespace fs = std::filesystem;
using namespace taller_v3;

namespace {
int fallos = 0;

void comprobar(const char* descripcion, bool resultado) {
    std::cout << descripcion << ": " << (resultado ? "OK" : "FALLO") << '\n';
    if (!resultado) {
        ++fallos;
    }
}

} 

int main() {
    const fs::path base = fs::temp_directory_path() / "taller_v3_mantenimiento_reportes_test";
    std::error_code error;
    fs::remove_all(base, error);
    fs::create_directories(base / "datos", error);
    fs::create_directories(base / "respaldos", error);

    const std::string rutaTaller = (base / "datos" / "taller.bin").string();
    const std::string rutaVehiculos = (base / "datos" / "vehiculos.bin").string();
    const std::string rutaMecanicos = (base / "datos" / "mecanicos.bin").string();
    const std::string rutaRepuestos = (base / "datos" / "repuestos.bin").string();
    const std::string rutaOrdenes = (base / "datos" / "ordenes.bin").string();

    comprobar("Inicializacion del archivo del taller",
        OperacionesTaller::inicializar(
            rutaTaller, Taller("Taller Demo", "J-12345678-9", "Av. Central", "555-0101")));
    comprobar("Inicializacion de archivos de entidades",
        GestorArchivos::inicializarArchivo(rutaVehiculos) &&
        GestorArchivos::inicializarArchivo(rutaMecanicos) &&
        GestorArchivos::inicializarArchivo(rutaRepuestos) &&
        GestorArchivos::inicializarArchivo(rutaOrdenes));

    int idVehiculo = 0;
    int idMecanico = 0;
    int idRepuesto = 0;
    comprobar("Preparacion de vehiculo",
        OperacionesVehiculo::registrar(rutaVehiculos,
            Vehiculo("ABC123", "Toyota", "Corolla", 2020, 25000,
                     "Ana Perez", "12345678", "5551234"), idVehiculo));
    comprobar("Preparacion de mecanico",
        OperacionesMecanico::registrar(rutaMecanicos,
            Mecanico("Luis Gomez", "87654321", "MOTOR", "2020-01-15"), idMecanico));
    comprobar("Preparacion de repuesto",
        OperacionesRepuesto::registrar(rutaRepuestos,
            Repuesto("ACEITE1", "Aceite", "MarcaX", 10.0F, 30, 5), idRepuesto));

    int idOrden = 0;
    const bool ordenAbierta = OperacionesOrden::abrir(
        rutaOrdenes, rutaVehiculos, rutaMecanicos, idVehiculo, idMecanico,
        25100, "Mantenimiento preventivo", "2026-12-07", idOrden);
    comprobar("Apertura de orden para los reportes", ordenAbierta);
    comprobar("Agregar repuesto y cerrar orden",
        ordenAbierta &&
        OperacionesOrden::agregarRepuesto(rutaOrdenes, rutaRepuestos, idOrden, idRepuesto, 2) &&
        OperacionesOrden::cerrar(rutaOrdenes, idOrden, 20.0F, "2026-12-07"));

    HistorialVehiculo historial;
    comprobar("Reporte de historial del vehiculo",
        Reportes::historialVehiculo("ABC123", rutaVehiculos, rutaMecanicos,
                                    rutaOrdenes, historial));
    comprobar("Historial contiene una orden cerrada y total facturado correcto",
        historial.ordenes.size() == 1 &&
        historial.ordenes[0].estado == "CERRADA" &&
        historial.totalFacturadoCerradas == 40.0F);

    std::vector<FilaRepuestoUtilizado> topRepuestos;
    comprobar("Reporte de repuestos mas utilizados",
        Reportes::repuestosMasUtilizados(rutaRepuestos, rutaOrdenes, topRepuestos, 10));
    comprobar("Top repuestos conserva codigo, nombre y unidades",
        topRepuestos.size() == 1 && topRepuestos[0].codigo == "ACEITE1" &&
        topRepuestos[0].unidadesConsumidas == 2);

    std::vector<FilaFacturacionMecanico> facturacion;
    comprobar("Reporte de facturacion por mecanico",
        Reportes::facturacionPorMecanico(rutaMecanicos, rutaOrdenes, facturacion));
    comprobar("Facturacion incluye mano de obra y repuestos",
        facturacion.size() == 1 && facturacion[0].ordenesCerradas == 1 &&
        facturacion[0].totalManoObra == 20.0F &&
        facturacion[0].totalRepuestos == 20.0F &&
        facturacion[0].totalFacturado == 40.0F);

    InformeIntegridad informe;
    comprobar("Verificacion de integridad completa",
        Mantenimiento::verificarIntegridad(rutaTaller, rutaVehiculos, rutaMecanicos,
                                           rutaRepuestos, rutaOrdenes, informe));
    comprobar("Sistema integro sin problemas",
        informe.sistemaIntegro() && informe.vehiculosVerificados == 1 &&
        informe.mecanicosVerificados == 1 && informe.repuestosVerificados == 1 &&
        informe.ordenesVerificadas == 1);

    std::string rutaBackup;
    comprobar("Creacion de backup de cinco archivos",
        Mantenimiento::crearBackup((base / "respaldos").string(), rutaTaller,
                                   rutaVehiculos, rutaMecanicos, rutaRepuestos,
                                   rutaOrdenes, rutaBackup));
    comprobar("Backup contiene los cinco archivos binarios",
        fs::exists(fs::path(rutaBackup) / "taller.bin") &&
        fs::exists(fs::path(rutaBackup) / "vehiculos.bin") &&
        fs::exists(fs::path(rutaBackup) / "mecanicos.bin") &&
        fs::exists(fs::path(rutaBackup) / "repuestos.bin") &&
        fs::exists(fs::path(rutaBackup) / "ordenes.bin"));

    
    
    ArchivoHeader header{};
    bool headerLeido = GestorArchivos::leerHeader(rutaVehiculos, header);
    if (headerLeido) {
        ++header.cantidadRegistros;
        GestorArchivos::actualizarHeader(rutaVehiculos, header);
    }
    InformeIntegridad informeDanado;
    const bool lecturaDanada = Mantenimiento::verificarIntegridad(
        rutaTaller, rutaVehiculos, rutaMecanicos, rutaRepuestos, rutaOrdenes,
        informeDanado);
    comprobar("Detecta header inconsistente sin detener la revision",
        lecturaDanada && !informeDanado.problemas.empty() &&
        !informeDanado.sistemaIntegro());

    fs::remove_all(base, error);
    return fallos == 0 ? 0 : 1;
}
