#include "Mantenimiento.hpp"

#include "../persistencia/GestorArchivos.hpp"
#include "../taller/Taller.hpp"
#include "../vehiculos/Vehiculo.hpp"
#include "../vehiculos/OperacionesVehiculo.hpp"
#include "../mecanicos/Mecanico.hpp"
#include "../mecanicos/OperacionesMecanico.hpp"
#include "../repuestos/Repuesto.hpp"
#include "../repuestos/OperacionesRepuesto.hpp"
#include "../ordenes/OrdenServicio.hpp"

#include <chrono>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>

namespace taller_v3 {
namespace {

std::string nombreArchivo(const std::string& ruta) {
    return std::filesystem::path(ruta).filename().string();
}

template <typename T, typename Contador, typename Validador>
bool verificarArchivoEntidad(const std::string& ruta,
                             InformeIntegridad& informe,
                             Contador& totalVerificado,
                             Validador validarRegistro) {
    const std::string nombre = nombreArchivo(ruta);
    std::ifstream archivo(ruta, std::ios::binary | std::ios::ate);
    if (!archivo.is_open()) {
        informe.problemas.push_back(nombre + ": no se pudo abrir el archivo");
        return false;
    }

    const std::streamoff tamanoArchivo = archivo.tellg();
    if (tamanoArchivo < static_cast<std::streamoff>(sizeof(ArchivoHeader))) {
        informe.problemas.push_back(nombre + ": archivo mas pequeno que su header");
        return false;
    }

    archivo.seekg(0, std::ios::beg);
    ArchivoHeader header{};
    archivo.read(reinterpret_cast<char*>(&header), sizeof(header));
    if (!archivo) {
        informe.problemas.push_back(nombre + ": no se pudo leer el header completo");
        return false;
    }

    const std::streamoff bytesRegistros =
        tamanoArchivo - static_cast<std::streamoff>(sizeof(ArchivoHeader));
    const std::streamoff tamanoRegistro = static_cast<std::streamoff>(sizeof(T));
    const std::streamoff cantidadFisica = bytesRegistros / tamanoRegistro;

    bool lecturaCompleta = true;
    int activosFisicos = 0;

    if (bytesRegistros % tamanoRegistro != 0) {
        informe.problemas.push_back(nombre + ": contiene bytes sobrantes de un registro incompleto");
        lecturaCompleta = false;
    }
    if (header.cantidadRegistros != cantidadFisica) {
        informe.problemas.push_back(nombre + ": cantidadRegistros no coincide con los registros fisicos");
    }
    if (header.proximoID != cantidadFisica + 1) {
        informe.problemas.push_back(nombre + ": proximoID no coincide con la secuencia historica");
    }
    if (header.version <= 0) {
        informe.problemas.push_back(nombre + ": version de header invalida");
    }

    // Si queda un fragmento incompleto al final, se leen solo los registros completos.
    for (std::streamoff indice = 0; indice < cantidadFisica; ++indice) {
        T registro{};
        const std::streamoff posicion =
            static_cast<std::streamoff>(sizeof(ArchivoHeader)) + indice * tamanoRegistro;
        archivo.clear();
        archivo.seekg(posicion, std::ios::beg);
        archivo.read(reinterpret_cast<char*>(&registro), sizeof(T));
        if (!archivo) {
            informe.problemas.push_back(nombre + ": fallo al leer el registro " +
                                        std::to_string(indice + 1));
            lecturaCompleta = false;
            break;
        }

        if (registro.getId() != indice + 1) {
            informe.problemas.push_back(nombre + ": ID inesperado en el registro fisico " +
                                        std::to_string(indice + 1));
        }
        if (!registro.estaEliminado()) {
            ++activosFisicos;
        }
        validarRegistro(registro, static_cast<int>(indice + 1), informe);
        ++totalVerificado;
    }

    if (header.registrosActivos != activosFisicos) {
        informe.problemas.push_back(nombre + ": registrosActivos no coincide con el conteo real");
    }

    return lecturaCompleta;
}

std::string marcaTemporal() {
    const auto ahora = std::chrono::system_clock::now();
    const std::time_t tiempo = std::chrono::system_clock::to_time_t(ahora);
    std::tm tmLocal{};
#ifdef _WIN32
    localtime_s(&tmLocal, &tiempo);
#else
    localtime_r(&tiempo, &tmLocal);
#endif
    std::ostringstream salida;
    salida << std::put_time(&tmLocal, "%Y-%m-%d_%H-%M-%S");
    return salida.str();
}

bool copiarArchivo(const std::string& origen,
                   const std::filesystem::path& destino) {
    std::error_code error;
    if (!std::filesystem::is_regular_file(origen, error) || error) {
        return false;
    }
    std::filesystem::copy_file(origen, destino,
                               std::filesystem::copy_options::none, error);
    return !error;
}

} // namespace

bool InformeIntegridad::sistemaIntegro() const {
    return comprobacionCompleta && problemas.empty();
}

bool Mantenimiento::verificarIntegridad(const std::string& rutaTaller,
                                        const std::string& rutaVehiculos,
                                        const std::string& rutaMecanicos,
                                        const std::string& rutaRepuestos,
                                        const std::string& rutaOrdenes,
                                        InformeIntegridad& informe) {
    informe = InformeIntegridad{};
    bool lecturaCompleta = true;

    Taller taller;
    if (!GestorArchivos::leerUnico(rutaTaller, taller)) {
        informe.problemas.push_back(nombreArchivo(rutaTaller) + ": registro unico ausente o de tamano incorrecto");
        lecturaCompleta = false;
    } else if (!taller.estaCompleto()) {
        informe.problemas.push_back(nombreArchivo(rutaTaller) + ": datos obligatorios incompletos");
    }

    lecturaCompleta = verificarArchivoEntidad<Vehiculo>(
        rutaVehiculos, informe, informe.vehiculosVerificados,
        [](const Vehiculo& vehiculo, int id, InformeIntegridad& resultado) {
            if (!vehiculo.estaCompleto()) {
                resultado.problemas.push_back("vehiculos.bin: registro " +
                    std::to_string(id) + " incompleto o con datos invalidos");
            }
        }) && lecturaCompleta;

    lecturaCompleta = verificarArchivoEntidad<Mecanico>(
        rutaMecanicos, informe, informe.mecanicosVerificados,
        [](const Mecanico& mecanico, int id, InformeIntegridad& resultado) {
            if (!mecanico.estaCompleto()) {
                resultado.problemas.push_back("mecanicos.bin: registro " +
                    std::to_string(id) + " incompleto o con datos invalidos");
            }
        }) && lecturaCompleta;

    lecturaCompleta = verificarArchivoEntidad<Repuesto>(
        rutaRepuestos, informe, informe.repuestosVerificados,
        [](const Repuesto& repuesto, int id, InformeIntegridad& resultado) {
            if (!repuesto.estaCompleto()) {
                resultado.problemas.push_back("repuestos.bin: registro " +
                    std::to_string(id) + " incompleto o con datos invalidos");
            }
            if (repuesto.getStock() < 0) {
                resultado.problemas.push_back("repuestos.bin: stock negativo en repuesto ID " +
                    std::to_string(id));
            }
        }) && lecturaCompleta;

    lecturaCompleta = verificarArchivoEntidad<OrdenServicio>(
        rutaOrdenes, informe, informe.ordenesVerificadas,
        [](const OrdenServicio& orden, int id, InformeIntegridad& resultado) {
            if (orden.getNumDetalles() < 0 ||
                orden.getNumDetalles() > OrdenServicio::MAX_DETALLES) {
                resultado.problemas.push_back("ordenes.bin: numero de detalles invalido en orden ID " +
                    std::to_string(id));
                return;
            }
            if (!orden.estaCompleto()) {
                resultado.problemas.push_back("ordenes.bin: orden ID " +
                    std::to_string(id) + " incompleta o con estado invalido");
            }
            for (int indice = 0; indice < orden.getNumDetalles(); ++indice) {
                DetalleOrden detalle;
                if (!orden.obtenerDetalle(indice, detalle) || !detalle.estaCompleto()) {
                    resultado.problemas.push_back("ordenes.bin: detalle invalido en orden ID " +
                        std::to_string(id));
                    break;
                }
            }
        }) && lecturaCompleta;

    // Integridad referencial: las ordenes conservan sus IDs historicos. Una
    // referencia a un registro dado de baja sigue existiendo, pero una orden
    // ABIERTA requiere vehiculo y mecanico activos.
    const bool referenciasLeidas = GestorArchivos::recorrer<OrdenServicio>(
        rutaOrdenes,
        [&rutaVehiculos, &rutaMecanicos, &rutaRepuestos, &informe](const OrdenServicio& orden) {
            Vehiculo vehiculo;
            if (!OperacionesVehiculo::obtenerPorID(rutaVehiculos, orden.getIdVehiculo(), vehiculo)) {
                informe.problemas.push_back("Orden #" + std::to_string(orden.getId()) +
                    " apunta a un vehiculo inexistente (ID " + std::to_string(orden.getIdVehiculo()) + ")");
            } else if (orden.estaAbierta() && vehiculo.estaEliminado()) {
                informe.problemas.push_back("Orden ABIERTA #" + std::to_string(orden.getId()) +
                    " apunta a un vehiculo dado de baja");
            }

            Mecanico mecanico;
            if (!OperacionesMecanico::obtenerPorID(rutaMecanicos, orden.getIdMecanico(), mecanico)) {
                informe.problemas.push_back("Orden #" + std::to_string(orden.getId()) +
                    " apunta a un mecanico inexistente (ID " + std::to_string(orden.getIdMecanico()) + ")");
            } else if (orden.estaAbierta() && mecanico.estaEliminado()) {
                informe.problemas.push_back("Orden ABIERTA #" + std::to_string(orden.getId()) +
                    " apunta a un mecanico dado de baja");
            }

            if (orden.getNumDetalles() < 0 ||
                orden.getNumDetalles() > OrdenServicio::MAX_DETALLES) {
                return;
            }
            for (int indice = 0; indice < orden.getNumDetalles(); ++indice) {
                DetalleOrden detalle;
                Repuesto repuesto;
                if (!orden.obtenerDetalle(indice, detalle) ||
                    !OperacionesRepuesto::obtenerPorID(rutaRepuestos,
                                                       detalle.getIdRepuesto(), repuesto)) {
                    informe.problemas.push_back("Orden #" + std::to_string(orden.getId()) +
                        " contiene un detalle que apunta a un repuesto inexistente");
                }
            }
        });

    if (!referenciasLeidas) {
        informe.problemas.push_back("ordenes.bin: no se pudieron comprobar todas las referencias");
        lecturaCompleta = false;
    }

    informe.comprobacionCompleta = lecturaCompleta;
    return lecturaCompleta;
}

bool Mantenimiento::crearBackup(const std::string& carpetaDestino,
                                const std::string& rutaTaller,
                                const std::string& rutaVehiculos,
                                const std::string& rutaMecanicos,
                                const std::string& rutaRepuestos,
                                const std::string& rutaOrdenes,
                                std::string& rutaCarpetaCreada) {
    namespace fs = std::filesystem;
    std::error_code error;
    fs::create_directories(carpetaDestino, error);
    if (error) {
        return false;
    }

    const fs::path base(carpetaDestino);
    const std::string marca = marcaTemporal();
    fs::path carpetaBackup = base / ("backup_" + marca);
    unsigned int sufijo = 1;
    while (fs::exists(carpetaBackup, error) && !error) {
        carpetaBackup = base / ("backup_" + marca + "_" + std::to_string(sufijo++));
    }
    if (error || !fs::create_directory(carpetaBackup, error) || error) {
        return false;
    }

    const std::string archivos[] = {
        rutaTaller, rutaVehiculos, rutaMecanicos, rutaRepuestos, rutaOrdenes
    };

    for (const std::string& origen : archivos) {
        const fs::path destino = carpetaBackup / fs::path(origen).filename();
        if (!copiarArchivo(origen, destino)) {
            std::error_code ignorado;
            fs::remove_all(carpetaBackup, ignorado);
            return false;
        }
    }

    rutaCarpetaCreada = carpetaBackup.string();
    return true;
}

} // namespace taller_v3
