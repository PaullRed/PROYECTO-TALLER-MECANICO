#ifndef TALLER_V3_TALLER_TALLER_HPP
#define TALLER_V3_TALLER_TALLER_HPP

#include <cstddef>
#include <ctime>
#include <type_traits>

namespace taller_v3 {

namespace compatibilidad_v2 {
// Réplica del orden y los tipos del struct Taller del Proyecto 2.
struct TallerLayout {
    char nombre[100];
    char rif[20];
    char direccion[200];
    char telefono[20];
    std::time_t fechaCreacion;
    std::time_t fechaUltimaModificacion;
};
} // namespace compatibilidad_v2

class Taller {
private:
    // No cambiar orden, tipos ni capacidades: taller.bin no tiene header.
    char nombre[100];
    char rif[20];
    char direccion[200];
    char telefono[20];
    std::time_t fechaCreacion;
    std::time_t fechaUltimaModificacion;

    static bool copiarTexto(char* destino, std::size_t capacidad,
                            const char* origen);

public:
    Taller();
    Taller(const char* nombre, const char* rif,
           const char* direccion, const char* telefono);
    Taller(const char* nombre, const char* rif, const char* direccion,
           const char* telefono, std::time_t fechaCreacion,
           std::time_t fechaUltimaModificacion);

    const char* getNombre() const;
    const char* getRif() const;
    const char* getDireccion() const;
    const char* getTelefono() const;
    std::time_t getFechaCreacion() const;
    std::time_t getFechaUltimaModificacion() const;

    bool setNombre(const char* valor);
    bool setRif(const char* valor);
    bool setDireccion(const char* valor);
    bool setTelefono(const char* valor);
    bool setFechaUltimaModificacion(std::time_t valor);

    bool estaCompleto() const;
    static std::size_t tamanoEnBytes();
};

static_assert(sizeof(Taller) == sizeof(compatibilidad_v2::TallerLayout),
              "Taller debe conservar el tamano del registro del Proyecto 2");
static_assert(sizeof(Taller) == 360,
              "Taller no ocupa los 360 bytes documentados en el Proyecto 2");
static_assert(std::is_trivially_copyable<Taller>::value,
              "Taller debe ser trivialmente copiable para la persistencia binaria");

} // namespace taller_v3

#endif
