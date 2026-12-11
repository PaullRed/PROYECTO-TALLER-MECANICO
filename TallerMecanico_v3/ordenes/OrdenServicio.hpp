#ifndef TALLER_V3_ORDENES_ORDEN_SERVICIO_HPP
#define TALLER_V3_ORDENES_ORDEN_SERVICIO_HPP

#include "DetalleOrden.hpp"

#include <cstddef>
#include <ctime>
#include <type_traits>

namespace taller_v3 {

namespace compatibilidad_v2 {
struct OrdenServicioLayout {
    int id;
    int idVehiculo;
    int idMecanico;
    char fechaApertura[11];
    char fechaCierre[11];
    char estado[12];
    char descripcionFalla[200];
    int kilometrajeIngreso;
    float manoObra;
    DetalleOrdenLayout detalles[15];
    int numDetalles;
    bool eliminado;
    std::time_t fechaCreacion;
    std::time_t fechaUltimaModificacion;
};
} // namespace compatibilidad_v2

class OrdenServicio {
public:
    static constexpr int MAX_DETALLES = 15;

private:
    // El orden, los tipos y las capacidades deben permanecer iguales al P2.
    int id;
    int idVehiculo;
    int idMecanico;
    char fechaApertura[11];
    char fechaCierre[11];
    char estado[12];
    char descripcionFalla[200];
    int kilometrajeIngreso;
    float manoObra;
    DetalleOrden detalles[MAX_DETALLES];
    int numDetalles;
    bool eliminado;
    std::time_t fechaCreacion;
    std::time_t fechaUltimaModificacion;

    static bool copiarTexto(char* destino, std::size_t capacidad, const char* origen,
                            bool permitirVacio = false);
    static bool fechaValida(const char* fecha);
    bool cambiarEstado(const char* nuevoEstado);

public:
    OrdenServicio();

    // Constructor usado por la capa de operaciones al abrir una orden.
    // El ID se recibe del header; las fechas de auditoría se generan aquí.
    OrdenServicio(int id, int idVehiculo, int idMecanico,
                  const char* fechaApertura, const char* descripcionFalla,
                  int kilometrajeIngreso);

    int getId() const;
    int getIdVehiculo() const;
    int getIdMecanico() const;
    const char* getFechaApertura() const;
    const char* getFechaCierre() const;
    const char* getEstado() const;
    const char* getDescripcionFalla() const;
    int getKilometrajeIngreso() const;
    float getManoObra() const;
    int getNumDetalles() const;
    bool estaEliminado() const;
    std::time_t getFechaCreacion() const;
    std::time_t getFechaUltimaModificacion() const;

    bool estaAbierta() const;
    bool estaCerrada() const;
    bool estaAnulada() const;

    // Una orden acumula cantidades del mismo repuesto y conserva su primer precio.
    bool agregarDetalle(int idRepuesto, int cantidad, float precioUnitario);
    bool obtenerDetalle(int indice, DetalleOrden& resultado) const;
    bool quitarDetalle(int idRepuesto, int& cantidadDevuelta);
    float calcularTotal() const;

    bool cerrar(float manoObra, const char* fechaCierre);
    bool anular();

    // Setters usados por las operaciones autorizadas y por GestorArchivos.
    bool setEstado(const char* valor);
    bool setManoObra(float valor);
    bool setEliminado(bool valor);
    bool setFechaUltimaModificacion(std::time_t valor);

    bool estaCompleto() const;
    static std::size_t tamanoEnBytes();
};

static_assert(sizeof(OrdenServicio) == sizeof(compatibilidad_v2::OrdenServicioLayout),
              "OrdenServicio debe conservar el tamano del Proyecto 2");
static_assert(sizeof(OrdenServicio) == 464,
              "OrdenServicio debe ocupar 464 bytes en el entorno documentado");
static_assert(std::is_trivially_copyable<OrdenServicio>::value,
              "OrdenServicio debe ser trivialmente copiable para persistencia binaria");

} // namespace taller_v3

#endif
