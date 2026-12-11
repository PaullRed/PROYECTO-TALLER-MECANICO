#include "Reportes.hpp"

#include "../persistencia/GestorArchivos.hpp"
#include "../mecanicos/Mecanico.hpp"
#include "../mecanicos/OperacionesMecanico.hpp"
#include "../repuestos/Repuesto.hpp"
#include "../repuestos/OperacionesRepuesto.hpp"
#include "../ordenes/OrdenServicio.hpp"
#include "../ordenes/DetalleOrden.hpp"
#include "../vehiculos/OperacionesVehiculo.hpp"

#include <algorithm>
#include <map>
#include <string>

namespace taller_v3 {

bool Reportes::historialVehiculo(const std::string& placa,
                                 const std::string& rutaVehiculos,
                                 const std::string& rutaMecanicos,
                                 const std::string& rutaOrdenes,
                                 HistorialVehiculo& resultado) {
    Vehiculo vehiculo;
    if (!OperacionesVehiculo::obtenerPorPlaca(rutaVehiculos, placa, vehiculo)) {
        return false;
    }

    HistorialVehiculo temporal;
    temporal.vehiculo = vehiculo;
    const bool recorridoCorrecto = GestorArchivos::recorrer<OrdenServicio>(
        rutaOrdenes,
        [&temporal, &rutaMecanicos, &vehiculo](const OrdenServicio& orden) {
            if (orden.getIdVehiculo() != vehiculo.getId()) {
                return;
            }

            FilaHistorialOrden fila;
            fila.idOrden = orden.getId();
            fila.fechaApertura = orden.getFechaApertura();
            fila.estado = orden.getEstado();
            fila.total = orden.calcularTotal();

            Mecanico mecanico;
            if (OperacionesMecanico::obtenerPorID(
                    rutaMecanicos, orden.getIdMecanico(), mecanico)) {
                fila.nombreMecanico = mecanico.getNombre();
                if (mecanico.estaEliminado()) {
                    fila.nombreMecanico += " (BAJA)";
                }
            } else {
                fila.nombreMecanico = "Desconocido";
            }

            if (orden.estaCerrada()) {
                temporal.totalFacturadoCerradas += fila.total;
            }
            temporal.ordenes.push_back(fila);
        }
    );

    if (!recorridoCorrecto) {
        return false;
    }
    resultado = temporal;
    return true;
}

bool Reportes::repuestosMasUtilizados(
    const std::string& rutaRepuestos,
    const std::string& rutaOrdenes,
    std::vector<FilaRepuestoUtilizado>& resultado,
    std::size_t maxResultados) {
    resultado.clear();
    if (maxResultados == 0) {
        return false;
    }

    std::map<int, long long> unidadesPorRepuesto;
    const bool recorridoCorrecto = GestorArchivos::recorrer<OrdenServicio>(
        rutaOrdenes,
        [&unidadesPorRepuesto](const OrdenServicio& orden) {
            if (!orden.estaCerrada()) {
                return;
            }
            if (orden.getNumDetalles() < 0 ||
                orden.getNumDetalles() > OrdenServicio::MAX_DETALLES) {
                return;
            }

            for (int indice = 0; indice < orden.getNumDetalles(); ++indice) {
                DetalleOrden detalle;
                if (!orden.obtenerDetalle(indice, detalle) || !detalle.estaCompleto()) {
                    continue;
                }
                unidadesPorRepuesto[detalle.getIdRepuesto()] += detalle.getCantidad();
            }
        }
    );

    if (!recorridoCorrecto) {
        return false;
    }

    std::vector<FilaRepuestoUtilizado> temporal;
    temporal.reserve(unidadesPorRepuesto.size());
    for (const auto& entrada : unidadesPorRepuesto) {
        Repuesto repuesto;
        if (!OperacionesRepuesto::obtenerPorID(rutaRepuestos, entrada.first, repuesto)) {
            return false;
        }

        FilaRepuestoUtilizado fila;
        fila.idRepuesto = entrada.first;
        fila.codigo = repuesto.getCodigo();
        fila.nombre = repuesto.getNombre();
        fila.unidadesConsumidas = entrada.second;
        temporal.push_back(fila);
    }

    std::sort(temporal.begin(), temporal.end(),
        [](const FilaRepuestoUtilizado& izquierda,
           const FilaRepuestoUtilizado& derecha) {
            if (izquierda.unidadesConsumidas != derecha.unidadesConsumidas) {
                return izquierda.unidadesConsumidas > derecha.unidadesConsumidas;
            }
            return izquierda.idRepuesto < derecha.idRepuesto;
        }
    );

    if (temporal.size() > maxResultados) {
        temporal.resize(maxResultados);
    }
    resultado.swap(temporal);
    return true;
}

bool Reportes::facturacionPorMecanico(
    const std::string& rutaMecanicos,
    const std::string& rutaOrdenes,
    std::vector<FilaFacturacionMecanico>& resultado) {
    resultado.clear();

    std::map<int, FilaFacturacionMecanico> resumenPorMecanico;
    const bool ordenesLeidas = GestorArchivos::recorrer<OrdenServicio>(
        rutaOrdenes,
        [&resumenPorMecanico](const OrdenServicio& orden) {
            if (!orden.estaCerrada() || orden.getNumDetalles() < 0 ||
                orden.getNumDetalles() > OrdenServicio::MAX_DETALLES) {
                return;
            }

            FilaFacturacionMecanico& fila =
                resumenPorMecanico[orden.getIdMecanico()];
            fila.idMecanico = orden.getIdMecanico();
            ++fila.ordenesCerradas;
            fila.totalManoObra += orden.getManoObra();

            for (int indice = 0; indice < orden.getNumDetalles(); ++indice) {
                DetalleOrden detalle;
                if (orden.obtenerDetalle(indice, detalle) && detalle.estaCompleto()) {
                    fila.totalRepuestos +=
                        static_cast<float>(detalle.getCantidad()) *
                        detalle.getPrecioUnitario();
                }
            }
            fila.totalFacturado = fila.totalManoObra + fila.totalRepuestos;
        }
    );

    if (!ordenesLeidas) {
        return false;
    }

    std::vector<FilaFacturacionMecanico> temporal;
    const bool mecanicosLeidos = GestorArchivos::recorrer<Mecanico>(
        rutaMecanicos,
        [&resumenPorMecanico, &temporal](const Mecanico& mecanico) {
            FilaFacturacionMecanico fila;
            fila.idMecanico = mecanico.getId();
            fila.nombre = mecanico.getNombre();
            fila.mecanicoDadoDeBaja = mecanico.estaEliminado();

            const auto encontrado = resumenPorMecanico.find(mecanico.getId());
            if (encontrado != resumenPorMecanico.end()) {
                fila.ordenesCerradas = encontrado->second.ordenesCerradas;
                fila.totalManoObra = encontrado->second.totalManoObra;
                fila.totalRepuestos = encontrado->second.totalRepuestos;
                fila.totalFacturado = encontrado->second.totalFacturado;
            }
            temporal.push_back(fila);
        }
    );

    if (!mecanicosLeidos) {
        return false;
    }
    resultado.swap(temporal);
    return true;
}

} // namespace taller_v3
