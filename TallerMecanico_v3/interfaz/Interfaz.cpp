#include "Interfaz.hpp"

#include "../taller/Taller.hpp"
#include "../taller/OperacionesTaller.hpp"
#include "../vehiculos/Vehiculo.hpp"
#include "../vehiculos/OperacionesVehiculo.hpp"
#include "../mecanicos/Mecanico.hpp"
#include "../mecanicos/OperacionesMecanico.hpp"
#include "../repuestos/Repuesto.hpp"
#include "../repuestos/OperacionesRepuesto.hpp"
#include "../ordenes/DetalleOrden.hpp"
#include "../ordenes/OrdenServicio.hpp"
#include "../ordenes/OperacionesOrden.hpp"
#include "../reportes/Reportes.hpp"
#include "../mantenimiento/Mantenimiento.hpp"
#include "../utilidades/Formatos.hpp"

#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

namespace taller_v3 {
namespace {

bool leerEntero(const std::string& mensaje, int& valor) {
    std::cout << mensaje;
    if (std::cin >> valor) {
        return true;
    }
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Entrada invalida. Debe introducir un numero entero.\n";
    return false;
}

bool leerReal(const std::string& mensaje, float& valor) {
    std::cout << mensaje;
    if (std::cin >> valor) {
        return true;
    }
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Entrada invalida. Debe introducir un numero.\n";
    return false;
}

std::string leerTexto(const std::string& mensaje) {
    std::cout << mensaje;
    std::string valor;
    std::getline(std::cin >> std::ws, valor);
    return valor;
}

bool confirmar(const std::string& mensaje) {
    const std::string respuesta = leerTexto(mensaje + " (S/N): ");
    return respuesta == "S" || respuesta == "s" ||
           respuesta == "SI" || respuesta == "si";
}

void separador() {
    std::cout << "------------------------------------------------------------\n";
}

} // namespace

Interfaz::Interfaz(const std::string& rutaTallerValor,
                   const std::string& rutaVehiculosValor,
                   const std::string& rutaMecanicosValor,
                   const std::string& rutaRepuestosValor,
                   const std::string& rutaOrdenesValor)
    : rutaTaller(rutaTallerValor),
      rutaVehiculos(rutaVehiculosValor),
      rutaMecanicos(rutaMecanicosValor),
      rutaRepuestos(rutaRepuestosValor),
      rutaOrdenes(rutaOrdenesValor) {}

void Interfaz::ejecutar() {
    menuPrincipal();
}

void Interfaz::menuPrincipal() {
    int opcion = -1;
    do {
        Taller taller;
        const bool tallerLeido = OperacionesTaller::obtener(rutaTaller, taller);

        std::cout << "\n============================================================\n";
        std::cout << "              SISTEMA DE GESTION DE TALLER\n";
        if (tallerLeido) {
            std::cout << "              " << taller.getNombre() << "\n";
        }
        std::cout << "============================================================\n";
        std::cout << "1. Gestion de vehiculos\n";
        std::cout << "2. Gestion de mecanicos\n";
        std::cout << "3. Inventario de repuestos\n";
        std::cout << "4. Ordenes de servicio\n";
        std::cout << "5. Reportes\n";
        std::cout << "6. Mantenimiento del sistema\n";
        std::cout << "7. Datos del taller\n";
        std::cout << "0. Salir\n";

        if (!leerEntero("Seleccione una opcion: ", opcion)) {
            opcion = -1;
            continue;
        }

        switch (opcion) {
            case 1: menuVehiculos(); break;
            case 2: menuMecanicos(); break;
            case 3: menuRepuestos(); break;
            case 4: menuOrdenes(); break;
            case 5: menuReportes(); break;
            case 6: menuMantenimiento(); break;
            case 7: menuTaller(); break;
            case 0: std::cout << "\nSaliendo del sistema...\n"; break;
            default: std::cout << "Opcion no valida.\n"; break;
        }
    } while (opcion != 0);
}

void Interfaz::mostrarVehiculo(const Vehiculo& vehiculo) const {
    std::cout << "ID: " << vehiculo.getId()
              << (vehiculo.estaEliminado() ? " [ELIMINADO]" : " [ACTIVO]") << '\n'
              << "Placa: " << vehiculo.getPlaca() << '\n'
              << "Marca: " << vehiculo.getMarca() << '\n'
              << "Modelo: " << vehiculo.getModelo() << '\n'
              << "Anio: " << vehiculo.getAnio() << '\n'
              << "Kilometraje: " << vehiculo.getKilometraje() << " km\n"
              << "Propietario: " << vehiculo.getNombrePropietario() << '\n'
              << "Cedula: " << vehiculo.getCedulaPropietario() << '\n'
              << "Telefono: " << vehiculo.getTelefonoPropietario() << '\n';
}

void Interfaz::mostrarMecanico(const Mecanico& mecanico) const {
    int ordenesAbiertas = 0;
    const bool conteoCorrecto = OperacionesOrden::contarAbiertasPorMecanico(
        rutaOrdenes, mecanico.getId(), ordenesAbiertas);
    std::cout << "ID: " << mecanico.getId()
              << (mecanico.estaEliminado() ? " [BAJA]" : " [ACTIVO]") << '\n'
              << "Nombre: " << mecanico.getNombre() << '\n'
              << "Cedula: " << mecanico.getCedula() << '\n'
              << "Especialidad: " << mecanico.getEspecialidad() << '\n'
              << "Fecha de ingreso: " << mecanico.getFechaIngreso() << '\n';
    if (conteoCorrecto) {
        std::cout << "Ordenes ABIERTAS: " << ordenesAbiertas << '\n';
    } else {
        std::cout << "Ordenes ABIERTAS: no disponible (no se pudo leer ordenes.bin)\n";
    }
}

void Interfaz::mostrarRepuesto(const Repuesto& repuesto) const {
    std::cout << "ID: " << repuesto.getId()
              << (repuesto.estaEliminado() ? " [ELIMINADO]" : " [ACTIVO]") << '\n'
              << "Codigo: " << repuesto.getCodigo() << '\n'
              << "Nombre: " << repuesto.getNombre() << '\n'
              << "Marca: " << repuesto.getMarca() << '\n'
              << "Precio actual: $" << Formatos::moneda(repuesto.getPrecio()) << '\n'
              << "Stock: " << repuesto.getStock()
              << " (minimo: " << repuesto.getStockMinimo() << ")";
    if (repuesto.getStock() <= repuesto.getStockMinimo()) {
        std::cout << " [BAJO STOCK]";
    }
    std::cout << '\n';
}

void Interfaz::mostrarOrden(const OrdenServicio& orden) const {
    Vehiculo vehiculo;
    Mecanico mecanico;
    const bool vehiculoExiste = OperacionesVehiculo::obtenerPorID(
        rutaVehiculos, orden.getIdVehiculo(), vehiculo);
    const bool mecanicoExiste = OperacionesMecanico::obtenerPorID(
        rutaMecanicos, orden.getIdMecanico(), mecanico);

    std::cout << "\n============================================================\n";
    std::cout << "                    ORDEN #" << orden.getId() << '\n';
    std::cout << "============================================================\n";
    std::cout << "Estado: " << orden.getEstado() << '\n'
              << "Apertura: " << orden.getFechaApertura() << '\n';
    if (orden.getFechaCierre()[0] != '\0') {
        std::cout << "Cierre: " << orden.getFechaCierre() << '\n';
    }

    if (vehiculoExiste) {
        std::cout << "Vehiculo: " << vehiculo.getPlaca() << " - "
                  << vehiculo.getMarca() << ' ' << vehiculo.getModelo()
                  << " (" << orden.getKilometrajeIngreso() << " km)\n"
                  << "Propietario: " << vehiculo.getNombrePropietario() << '\n';
    } else {
        std::cout << "Vehiculo: referencia no encontrada\n";
    }

    if (mecanicoExiste) {
        std::cout << "Mecanico: " << mecanico.getNombre() << " ("
                  << mecanico.getEspecialidad()
                  << (mecanico.estaEliminado() ? ", BAJA)\n" : ")\n");
    } else {
        std::cout << "Mecanico: referencia no encontrada\n";
    }

    std::cout << "Falla: " << orden.getDescripcionFalla() << '\n';
    separador();
    std::cout << std::left << std::setw(12) << "Codigo"
              << std::setw(25) << "Repuesto"
              << std::right << std::setw(6) << "Cant"
              << std::setw(12) << "P.Unit"
              << std::setw(12) << "Subtotal" << '\n';
    separador();

    float costoRepuestos = 0.0F;
    for (int indice = 0; indice < orden.getNumDetalles(); ++indice) {
        DetalleOrden detalle;
        if (!orden.obtenerDetalle(indice, detalle)) {
            continue;
        }
        Repuesto repuesto;
        const bool repuestoExiste = OperacionesRepuesto::obtenerPorID(
            rutaRepuestos, detalle.getIdRepuesto(), repuesto);
        const std::string codigo = repuestoExiste ? repuesto.getCodigo() : "?";
        const std::string nombre = repuestoExiste ? repuesto.getNombre() : "No encontrado";
        const float subtotal = static_cast<float>(detalle.getCantidad()) *
                               detalle.getPrecioUnitario();
        costoRepuestos += subtotal;

        std::cout << std::left << std::setw(12) << codigo.substr(0, 11)
                  << std::setw(25) << nombre
                  << std::right << std::setw(6) << detalle.getCantidad()
                  << std::setw(12) << Formatos::moneda(detalle.getPrecioUnitario())
                  << std::setw(12) << Formatos::moneda(subtotal) << '\n';
    }
    separador();
    std::cout << std::right << std::setw(47) << "Repuestos: $"
              << Formatos::moneda(costoRepuestos) << '\n'
              << std::setw(47) << "Mano de obra: $"
              << Formatos::moneda(orden.getManoObra()) << '\n'
              << std::setw(47) << "TOTAL: $"
              << Formatos::moneda(orden.calcularTotal()) << '\n';
    std::cout << "============================================================\n";
}

void Interfaz::menuVehiculos() {
    int opcion = -1;
    do {
        std::cout << "\n--- GESTION DE VEHICULOS ---\n"
                  << "1. Registrar vehiculo\n"
                  << "2. Buscar vehiculo por ID, placa o propietario\n"
                  << "3. Actualizar vehiculo\n"
                  << "4. Eliminar vehiculo (baja logica)\n"
                  << "5. Listar vehiculos activos\n"
                  << "0. Volver\n";
        if (!leerEntero("Seleccione una opcion: ", opcion)) { opcion = -1; continue; }

        if (opcion == 1) {
            const std::string placa = leerTexto("Placa (6-7 caracteres alfanumericos): ");
            const std::string marca = leerTexto("Marca: ");
            const std::string modelo = leerTexto("Modelo: ");
            int anio = 0, kilometraje = 0;
            if (!leerEntero("Anio: ", anio) || !leerEntero("Kilometraje: ", kilometraje)) continue;
            const std::string propietario = leerTexto("Nombre del propietario: ");
            const std::string cedula = leerTexto("Cedula del propietario: ");
            const std::string telefono = leerTexto("Telefono del propietario: ");

            Vehiculo datos(placa.c_str(), marca.c_str(), modelo.c_str(), anio,
                           kilometraje, propietario.c_str(), cedula.c_str(), telefono.c_str());
            int id = 0;
            if (confirmar("Guardar vehiculo") &&
                OperacionesVehiculo::registrar(rutaVehiculos, datos, id)) {
                std::cout << "Vehiculo registrado con ID " << id << ".\n";
            } else {
                std::cout << "No se registro. Revise los datos o la placa duplicada.\n";
            }
        } else if (opcion == 2) {
            int tipo = 0;
            if (!leerEntero("Buscar por 1.ID  2.Placa  3.Propietario parcial: ", tipo)) continue;
            if (tipo == 1) {
                int id = 0;
                if (!leerEntero("ID: ", id)) continue;
                Vehiculo encontrado;
                if (OperacionesVehiculo::obtenerPorID(rutaVehiculos, id, encontrado)) {
                    mostrarVehiculo(encontrado);
                } else {
                    std::cout << "Vehiculo no encontrado.\n";
                }
            } else if (tipo == 2) {
                const std::string placa = leerTexto("Placa: ");
                Vehiculo encontrado;
                if (OperacionesVehiculo::obtenerPorPlaca(rutaVehiculos, placa, encontrado)) {
                    mostrarVehiculo(encontrado);
                } else {
                    std::cout << "Vehiculo activo no encontrado.\n";
                }
            } else if (tipo == 3) {
                const std::string fragmento = leerTexto("Parte del nombre del propietario: ");
                std::vector<Vehiculo> encontrados;
                bool hayMas = false;
                if (OperacionesVehiculo::buscarPropietarioParcial(
                        rutaVehiculos, fragmento, encontrados, 20, hayMas)) {
                    for (const Vehiculo& vehiculo : encontrados) {
                        separador();
                        mostrarVehiculo(vehiculo);
                    }
                    if (encontrados.empty()) std::cout << "Sin coincidencias.\n";
                    if (hayMas) std::cout << "Hay mas resultados que el limite mostrado.\n";
                } else {
                    std::cout << "No se pudo realizar la busqueda.\n";
                }
            } else {
                std::cout << "Tipo de busqueda no valido.\n";
            }
        } else if (opcion == 3) {
            int id = 0;
            if (!leerEntero("ID del vehiculo a actualizar: ", id)) continue;
            Vehiculo actual;
            if (!OperacionesVehiculo::obtenerPorID(rutaVehiculos, id, actual) ||
                actual.estaEliminado()) {
                std::cout << "Vehiculo no encontrado o eliminado.\n";
                continue;
            }
            const std::string marca = leerTexto("Nueva marca: ");
            const std::string modelo = leerTexto("Nuevo modelo: ");
            int anio = 0;
            if (!leerEntero("Nuevo anio: ", anio)) continue;
            const std::string propietario = leerTexto("Nuevo propietario: ");
            const std::string cedula = leerTexto("Nueva cedula: ");
            const std::string telefono = leerTexto("Nuevo telefono: ");
            Vehiculo nuevos(actual.getPlaca(), marca.c_str(), modelo.c_str(), anio,
                            actual.getKilometraje(), propietario.c_str(),
                            cedula.c_str(), telefono.c_str());
            if (OperacionesVehiculo::actualizar(rutaVehiculos, id, nuevos)) {
                std::cout << "Vehiculo actualizado.\n";
            } else {
                std::cout << "No se pudo actualizar; verifique los datos.\n";
            }
        } else if (opcion == 4) {
            int id = 0;
            if (!leerEntero("ID del vehiculo a eliminar: ", id)) continue;
            if (OperacionesVehiculo::eliminarLogico(rutaVehiculos, id, rutaOrdenes)) {
                std::cout << "Baja logica realizada.\n";
            } else {
                std::cout << "No se puede eliminar: no existe, ya esta inactivo, hay ordenes asociadas o no se pudo verificar el historial.\n";
            }
        } else if (opcion == 5) {
            std::vector<Vehiculo> vehiculos;
            if (OperacionesVehiculo::listarActivos(rutaVehiculos, vehiculos)) {
                for (const Vehiculo& vehiculo : vehiculos) {
                    separador();
                    mostrarVehiculo(vehiculo);
                }
                std::cout << "Vehiculos activos: " << vehiculos.size() << '\n';
            } else {
                std::cout << "No se pudo leer el archivo de vehiculos.\n";
            }
        }
    } while (opcion != 0);
}

void Interfaz::menuMecanicos() {
    int opcion = -1;
    do {
        std::cout << "\n--- GESTION DE MECANICOS ---\n"
                  << "1. Registrar mecanico\n"
                  << "2. Buscar mecanico por ID\n"
                  << "3. Dar de baja mecanico\n"
                  << "4. Listar todos los mecanicos\n"
                  << "0. Volver\n";
        if (!leerEntero("Seleccione una opcion: ", opcion)) { opcion = -1; continue; }

        if (opcion == 1) {
            const std::string nombre = leerTexto("Nombre completo: ");
            const std::string cedula = leerTexto("Cedula: ");
            const std::string especialidad = leerTexto("Especialidad (MOTOR, FRENOS, ELECTRICIDAD, SUSPENSION, GENERAL): ");
            const std::string fecha = leerTexto("Fecha de ingreso (AAAA-MM-DD): ");
            Mecanico datos(nombre.c_str(), cedula.c_str(), especialidad.c_str(), fecha.c_str());
            int id = 0;
            if (OperacionesMecanico::registrar(rutaMecanicos, datos, id)) {
                std::cout << "Mecanico registrado con ID " << id << ".\n";
            } else {
                std::cout << "No se registro. Revise especialidad, fecha o cedula duplicada.\n";
            }
        } else if (opcion == 2) {
            int id = 0;
            if (!leerEntero("ID del mecanico: ", id)) continue;
            Mecanico mecanico;
            if (OperacionesMecanico::obtenerPorID(rutaMecanicos, id, mecanico)) {
                mostrarMecanico(mecanico);
            } else {
                std::cout << "Mecanico no encontrado.\n";
            }
        } else if (opcion == 3) {
            int id = 0;
            if (!leerEntero("ID del mecanico a dar de baja: ", id)) continue;
            if (OperacionesMecanico::darDeBajaLogico(rutaMecanicos, id, rutaOrdenes)) {
                std::cout << "Mecanico dado de baja.\n";
            } else {
                std::cout << "No se puede dar de baja: no existe, ya esta inactivo, tiene ordenes ABIERTAS o no se pudo verificar el archivo.\n";
            }
        } else if (opcion == 4) {
            std::vector<Mecanico> mecanicos;
            if (OperacionesMecanico::listarTodos(rutaMecanicos, mecanicos)) {
                for (const Mecanico& mecanico : mecanicos) {
                    separador();
                    mostrarMecanico(mecanico);
                }
                std::cout << "Registros historicos de mecanicos: " << mecanicos.size() << '\n';
            } else {
                std::cout << "No se pudo leer el archivo de mecanicos.\n";
            }
        }
    } while (opcion != 0);
}

void Interfaz::menuRepuestos() {
    int opcion = -1;
    do {
        std::cout << "\n--- INVENTARIO DE REPUESTOS ---\n"
                  << "1. Registrar repuesto\n"
                  << "2. Buscar repuesto por ID, codigo o nombre\n"
                  << "3. Registrar entrada de mercancia\n"
                  << "4. Cambiar precio\n"
                  << "5. Eliminar repuesto\n"
                  << "6. Listar repuestos activos\n"
                  << "0. Volver\n";
        if (!leerEntero("Seleccione una opcion: ", opcion)) { opcion = -1; continue; }

        if (opcion == 1) {
            const std::string codigo = leerTexto("Codigo: ");
            const std::string nombre = leerTexto("Nombre: ");
            const std::string marca = leerTexto("Marca: ");
            float precio = 0.0F;
            int stock = 0, minimo = 0;
            if (!leerReal("Precio: ", precio) || !leerEntero("Stock inicial: ", stock) ||
                !leerEntero("Stock minimo: ", minimo)) continue;
            Repuesto datos(codigo.c_str(), nombre.c_str(), marca.c_str(), precio, stock, minimo);
            int id = 0;
            if (OperacionesRepuesto::registrar(rutaRepuestos, datos, id)) {
                std::cout << "Repuesto registrado con ID " << id << ".\n";
            } else {
                std::cout << "No se registro. Revise los datos o el codigo duplicado.\n";
            }
        } else if (opcion == 2) {
            int tipo = 0;
            if (!leerEntero("Buscar por 1.ID  2.Codigo  3.Nombre parcial: ", tipo)) continue;
            if (tipo == 1) {
                int id = 0;
                if (!leerEntero("ID: ", id)) continue;
                Repuesto repuesto;
                if (OperacionesRepuesto::obtenerPorID(rutaRepuestos, id, repuesto)) {
                    mostrarRepuesto(repuesto);
                } else {
                    std::cout << "Repuesto no encontrado.\n";
                }
            } else if (tipo == 2) {
                const std::string codigo = leerTexto("Codigo: ");
                Repuesto repuesto;
                if (OperacionesRepuesto::obtenerPorCodigo(rutaRepuestos, codigo, repuesto)) {
                    mostrarRepuesto(repuesto);
                } else {
                    std::cout << "Repuesto activo no encontrado.\n";
                }
            } else if (tipo == 3) {
                const std::string fragmento = leerTexto("Parte del nombre: ");
                std::vector<Repuesto> resultados;
                bool hayMas = false;
                if (OperacionesRepuesto::buscarNombreParcial(
                        rutaRepuestos, fragmento, resultados, 20, hayMas)) {
                    for (const Repuesto& repuesto : resultados) {
                        separador();
                        mostrarRepuesto(repuesto);
                    }
                    if (resultados.empty()) std::cout << "Sin coincidencias.\n";
                    if (hayMas) std::cout << "Hay mas resultados que el limite mostrado.\n";
                } else {
                    std::cout << "No se pudo realizar la busqueda.\n";
                }
            } else {
                std::cout << "Tipo de busqueda no valido.\n";
            }
        } else if (opcion == 3) {
            int id = 0, cantidad = 0;
            if (!leerEntero("ID del repuesto: ", id) ||
                !leerEntero("Cantidad que ingresa: ", cantidad)) continue;
            if (OperacionesRepuesto::registrarEntradaMercancia(rutaRepuestos, id, cantidad)) {
                std::cout << "Entrada de mercancia registrada.\n";
            } else {
                std::cout << "No se pudo registrar la entrada.\n";
            }
        } else if (opcion == 4) {
            int id = 0;
            float precio = 0.0F;
            if (!leerEntero("ID del repuesto: ", id) || !leerReal("Nuevo precio: ", precio)) continue;
            if (OperacionesRepuesto::cambiarPrecio(rutaRepuestos, id, precio)) {
                std::cout << "Precio actualizado. Los precios historicos de las ordenes no cambian.\n";
            } else {
                std::cout << "No se pudo cambiar el precio.\n";
            }
        } else if (opcion == 5) {
            int id = 0;
            if (!leerEntero("ID del repuesto a eliminar: ", id)) continue;
            if (OperacionesRepuesto::eliminarLogico(rutaRepuestos, id, rutaOrdenes)) {
                std::cout << "Repuesto dado de baja.\n";
            } else {
                std::cout << "No se puede dar de baja: no existe, ya esta inactivo o aparece en el historial de ordenes.\n";
            }
        } else if (opcion == 6) {
            std::vector<Repuesto> repuestos;
            if (OperacionesRepuesto::listarActivos(rutaRepuestos, repuestos)) {
                for (const Repuesto& repuesto : repuestos) {
                    separador();
                    mostrarRepuesto(repuesto);
                }
                std::cout << "Repuestos activos: " << repuestos.size() << '\n';
            } else {
                std::cout << "No se pudo leer el inventario.\n";
            }
        }
    } while (opcion != 0);
}

void Interfaz::menuOrdenes() {
    int opcion = -1;
    do {
        std::cout << "\n--- ORDENES DE SERVICIO ---\n"
                  << "1. Abrir orden\n"
                  << "2. Agregar repuesto\n"
                  << "3. Quitar repuesto\n"
                  << "4. Cerrar orden\n"
                  << "5. Anular orden\n"
                  << "6. Ver detalle de orden\n"
                  << "0. Volver\n";
        if (!leerEntero("Seleccione una opcion: ", opcion)) { opcion = -1; continue; }

        if (opcion == 1) {
            int idVehiculo = 0, idMecanico = 0, kilometraje = 0;
            if (!leerEntero("ID del vehiculo: ", idVehiculo) ||
                !leerEntero("ID del mecanico: ", idMecanico) ||
                !leerEntero("Kilometraje de ingreso: ", kilometraje)) continue;
            const std::string falla = leerTexto("Descripcion de la falla: ");
            const std::string fecha = leerTexto("Fecha de apertura (AAAA-MM-DD): ");
            int idOrden = 0;
            if (OperacionesOrden::abrir(rutaOrdenes, rutaVehiculos, rutaMecanicos,
                                        idVehiculo, idMecanico, kilometraje,
                                        falla.c_str(), fecha.c_str(), idOrden)) {
                std::cout << "Orden abierta con ID #" << idOrden << ".\n";
            } else {
                std::cout << "No se pudo abrir la orden. Verifique vehiculo, mecanico, kilometraje y limites de ordenes abiertas.\n";
            }
        } else if (opcion == 2) {
            int idOrden = 0, idRepuesto = 0, cantidad = 0;
            if (!leerEntero("ID de la orden: ", idOrden) ||
                !leerEntero("ID del repuesto: ", idRepuesto) ||
                !leerEntero("Cantidad: ", cantidad)) continue;
            if (OperacionesOrden::agregarRepuesto(rutaOrdenes, rutaRepuestos,
                                                  idOrden, idRepuesto, cantidad)) {
                std::cout << "Repuesto agregado; stock descontado.\n";
            } else {
                std::cout << "No se pudo agregar. Revise estado de la orden, stock y limite de detalles.\n";
            }
        } else if (opcion == 3) {
            int idOrden = 0, idRepuesto = 0;
            if (!leerEntero("ID de la orden: ", idOrden) ||
                !leerEntero("ID del repuesto que desea quitar: ", idRepuesto)) continue;
            if (OperacionesOrden::quitarRepuesto(rutaOrdenes, rutaRepuestos,
                                                 idOrden, idRepuesto)) {
                std::cout << "Linea retirada y unidades devueltas al inventario.\n";
            } else {
                std::cout << "No se pudo quitar la linea.\n";
            }
        } else if (opcion == 4) {
            int idOrden = 0;
            float manoObra = 0.0F;
            if (!leerEntero("ID de la orden: ", idOrden) ||
                !leerReal("Costo de mano de obra: ", manoObra)) continue;
            const std::string fecha = leerTexto("Fecha de cierre (AAAA-MM-DD): ");
            if (OperacionesOrden::cerrar(rutaOrdenes, idOrden, manoObra, fecha.c_str())) {
                std::cout << "Orden cerrada.\n";
            } else {
                std::cout << "No se pudo cerrar: verifique el estado, la fecha, mano de obra y detalles.\n";
            }
        } else if (opcion == 5) {
            int idOrden = 0;
            if (!leerEntero("ID de la orden a anular: ", idOrden)) continue;
            if (OperacionesOrden::anular(rutaOrdenes, rutaRepuestos, idOrden)) {
                std::cout << "Orden anulada y existencias devueltas; el historial se conserva.\n";
            } else {
                std::cout << "No se pudo anular la orden.\n";
            }
        } else if (opcion == 6) {
            int idOrden = 0;
            if (!leerEntero("ID de la orden: ", idOrden)) continue;
            OrdenServicio orden;
            if (OperacionesOrden::obtenerPorID(rutaOrdenes, idOrden, orden)) {
                mostrarOrden(orden);
            } else {
                std::cout << "Orden no encontrada.\n";
            }
        }
    } while (opcion != 0);
}

void Interfaz::menuReportes() {
    int opcion = -1;
    do {
        std::cout << "\n--- REPORTES ---\n"
                  << "1. Historial de vehiculo por placa\n"
                  << "2. Top 10 repuestos mas utilizados\n"
                  << "3. Facturacion por mecanico\n"
                  << "0. Volver\n";
        if (!leerEntero("Seleccione una opcion: ", opcion)) { opcion = -1; continue; }

        if (opcion == 1) {
            const std::string placa = leerTexto("Placa del vehiculo: ");
            HistorialVehiculo historial;
            if (!Reportes::historialVehiculo(placa, rutaVehiculos, rutaMecanicos,
                                             rutaOrdenes, historial)) {
                std::cout << "No se encontro un vehiculo activo con esa placa o no se pudo leer el historial.\n";
                continue;
            }
            mostrarVehiculo(historial.vehiculo);
            separador();
            std::cout << std::left << std::setw(8) << "Orden"
                      << std::setw(12) << "Fecha"
                      << std::setw(24) << "Mecanico"
                      << std::setw(12) << "Estado"
                      << std::right << "Total\n";
            for (const FilaHistorialOrden& fila : historial.ordenes) {
                std::cout << std::left << std::setw(8) << fila.idOrden
                          << std::setw(12) << fila.fechaApertura
                          << std::setw(24) << fila.nombreMecanico.substr(0, 23)
                          << std::setw(12) << fila.estado
                          << std::right << '$' << Formatos::moneda(fila.total) << '\n';
            }
            if (historial.ordenes.empty()) std::cout << "El vehiculo no tiene ordenes registradas.\n";
            std::cout << "Total facturado en ordenes CERRADAS: $"
                      << Formatos::moneda(historial.totalFacturadoCerradas) << '\n';
        } else if (opcion == 2) {
            std::vector<FilaRepuestoUtilizado> filas;
            if (!Reportes::repuestosMasUtilizados(rutaRepuestos, rutaOrdenes, filas, 10)) {
                std::cout << "No se pudo generar el reporte.\n";
                continue;
            }
            separador();
            std::cout << std::left << std::setw(5) << "#"
                      << std::setw(14) << "Codigo"
                      << std::setw(28) << "Repuesto"
                      << std::right << "Unidades\n";
            for (std::size_t indice = 0; indice < filas.size(); ++indice) {
                std::cout << std::left << std::setw(5) << indice + 1
                          << std::setw(14) << filas[indice].codigo
                          << std::setw(28) << filas[indice].nombre.substr(0, 27)
                          << std::right << filas[indice].unidadesConsumidas << '\n';
            }
            if (filas.empty()) std::cout << "No hay consumo en ordenes cerradas.\n";
        } else if (opcion == 3) {
            std::vector<FilaFacturacionMecanico> filas;
            if (!Reportes::facturacionPorMecanico(rutaMecanicos, rutaOrdenes, filas)) {
                std::cout << "No se pudo generar el reporte.\n";
                continue;
            }
            separador();
            std::cout << std::left << std::setw(25) << "Mecanico"
                      << std::right << std::setw(8) << "Ordenes"
                      << std::setw(14) << "Mano obra"
                      << std::setw(14) << "Repuestos"
                      << std::setw(14) << "Total" << '\n';
            for (const FilaFacturacionMecanico& fila : filas) {
                std::string nombre = fila.nombre;
                if (fila.mecanicoDadoDeBaja) nombre += " (BAJA)";
                std::cout << std::left << std::setw(25) << nombre
                          << std::right << std::setw(8) << fila.ordenesCerradas
                          << std::setw(14) << Formatos::moneda(fila.totalManoObra)
                          << std::setw(14) << Formatos::moneda(fila.totalRepuestos)
                          << std::setw(14) << Formatos::moneda(fila.totalFacturado) << '\n';
            }
        }
    } while (opcion != 0);
}

void Interfaz::menuMantenimiento() {
    int opcion = -1;
    do {
        std::cout << "\n--- MANTENIMIENTO DEL SISTEMA ---\n"
                  << "1. Verificar integridad\n"
                  << "2. Crear backup\n"
                  << "0. Volver\n";
        if (!leerEntero("Seleccione una opcion: ", opcion)) { opcion = -1; continue; }

        if (opcion == 1) {
            InformeIntegridad informe;
            const bool revisionCompleta = Mantenimiento::verificarIntegridad(
                rutaTaller, rutaVehiculos, rutaMecanicos, rutaRepuestos,
                rutaOrdenes, informe);
            std::cout << "\n--- REPORTE DE INTEGRIDAD ---\n"
                      << "Vehiculos verificados: " << informe.vehiculosVerificados << '\n'
                      << "Mecanicos verificados: " << informe.mecanicosVerificados << '\n'
                      << "Repuestos verificados: " << informe.repuestosVerificados << '\n'
                      << "Ordenes verificadas: " << informe.ordenesVerificadas << '\n'
                      << "Problemas encontrados: " << informe.problemas.size() << '\n';
            if (!revisionCompleta) {
                std::cout << "La revision no pudo completarse en todos los archivos.\n";
            }
            for (const std::string& problema : informe.problemas) {
                std::cout << "ROTO: " << problema << '\n';
            }
            if (informe.sistemaIntegro()) {
                std::cout << "Estado: SISTEMA INTEGRO\n";
            } else {
                std::cout << "Estado: REQUIERE REVISION\n";
            }
            std::cout << "La verificacion informa; no repara los archivos automaticamente.\n";
        } else if (opcion == 2) {
            std::string rutaCreada;
            if (Mantenimiento::crearBackup("backups", rutaTaller, rutaVehiculos,
                                           rutaMecanicos, rutaRepuestos,
                                           rutaOrdenes, rutaCreada)) {
                std::cout << "Backup creado en: " << rutaCreada << '\n';
            } else {
                std::cout << "No se pudo completar el backup.\n";
            }
        }
    } while (opcion != 0);
}

void Interfaz::menuTaller() {
    int opcion = -1;
    do {
        Taller taller;
        if (!OperacionesTaller::obtener(rutaTaller, taller)) {
            std::cout << "No se pudo leer la informacion del taller.\n";
            return;
        }

        std::cout << "\n--- DATOS DEL TALLER ---\n"
                  << "1. Mostrar datos\n"
                  << "2. Actualizar datos\n"
                  << "0. Volver\n";
        if (!leerEntero("Seleccione una opcion: ", opcion)) { opcion = -1; continue; }

        if (opcion == 1) {
            std::cout << "Nombre: " << taller.getNombre() << '\n'
                      << "RIF: " << taller.getRif() << '\n'
                      << "Direccion: " << taller.getDireccion() << '\n'
                      << "Telefono: " << taller.getTelefono() << '\n'
                      << "Creado: " << Formatos::fechaHoraLegible(taller.getFechaCreacion()) << '\n'
                      << "Ultima modificacion: "
                      << Formatos::fechaHoraLegible(taller.getFechaUltimaModificacion()) << '\n';
        } else if (opcion == 2) {
            const std::string nombre = leerTexto("Nuevo nombre: ");
            const std::string rif = leerTexto("Nuevo RIF: ");
            const std::string direccion = leerTexto("Nueva direccion: ");
            const std::string telefono = leerTexto("Nuevo telefono: ");
            Taller nuevos(nombre.c_str(), rif.c_str(), direccion.c_str(), telefono.c_str());
            if (OperacionesTaller::actualizar(rutaTaller, nuevos)) {
                std::cout << "Datos del taller actualizados.\n";
            } else {
                std::cout << "No se pudieron actualizar; revise los campos obligatorios y longitudes.\n";
            }
        }
    } while (opcion != 0);
}

} // namespace taller_v3
