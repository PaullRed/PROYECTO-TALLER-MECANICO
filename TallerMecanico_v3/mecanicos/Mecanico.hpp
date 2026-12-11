#ifndef TALLER_V3_MECANICOS_MECANICO_HPP
#define TALLER_V3_MECANICOS_MECANICO_HPP

#include <cstddef>
#include <ctime>
#include <type_traits>

namespace taller_v3 {

namespace compatibilidad_v2 {
struct MecanicoLayout {
    int id;
    char nombre[100];
    char cedula[20];
    char especialidad[20];
    char fechaIngreso[11];
    bool eliminado;
    std::time_t fechaCreacion;
    std::time_t fechaUltimaModificacion;
};
} 

class Mecanico {
private:
    
    int id;
    char nombre[100];
    char cedula[20];
    char especialidad[20];
    char fechaIngreso[11];
    bool eliminado;
    std::time_t fechaCreacion;
    std::time_t fechaUltimaModificacion;

    static bool copiarTexto(char* destino, std::size_t capacidad, const char* origen);
    static bool fechaIngresoValida(const char* fecha);

public:
    Mecanico();

    
    
    Mecanico(const char* nombre, const char* cedula,
             const char* especialidad, const char* fechaIngreso);

    
    Mecanico(int id, const char* nombre, const char* cedula,
             const char* especialidad, const char* fechaIngreso,
             bool eliminado, std::time_t fechaCreacion,
             std::time_t fechaUltimaModificacion);

    int getId() const;
    const char* getNombre() const;
    const char* getCedula() const;
    const char* getEspecialidad() const;
    const char* getFechaIngreso() const;
    bool estaEliminado() const;
    std::time_t getFechaCreacion() const;
    std::time_t getFechaUltimaModificacion() const;

    
    bool setNombre(const char* valor);
    bool setEspecialidad(const char* valor);
    bool setEliminado(bool valor);
    bool setFechaUltimaModificacion(std::time_t valor);

    bool estaCompleto() const;
    static bool especialidadValida(const char* especialidad);
    static std::size_t tamanoEnBytes();
};

static_assert(sizeof(Mecanico) == sizeof(compatibilidad_v2::MecanicoLayout),
              "Mecanico debe conservar el tamano del registro del Proyecto 2");
static_assert(sizeof(Mecanico) == 176,
              "Mecanico no ocupa los 176 bytes documentados en el Proyecto 2");
static_assert(std::is_trivially_copyable<Mecanico>::value,
              "Mecanico debe ser trivialmente copiable para la persistencia binaria");

} 

#endif
