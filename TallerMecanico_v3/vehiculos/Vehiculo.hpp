#ifndef TALLER_V3_VEHICULOS_VEHICULO_HPP
#define TALLER_V3_VEHICULOS_VEHICULO_HPP

#include <cstddef>
#include <ctime>
#include <type_traits>

namespace taller_v3 {


namespace compatibilidad_v2 {
struct VehiculoLayout {
    int id;
    char placa[10];
    char marca[50];
    char modelo[50];
    int anio;
    int kilometraje;
    char nombrePropietario[100];
    char cedulaPropietario[20];
    char telefonoPropietario[20];
    bool eliminado;
    std::time_t fechaCreacion;
    std::time_t fechaUltimaModificacion;
};
}

class Vehiculo {
private:
    
    int id;
    char placa[10];
    char marca[50];
    char modelo[50];
    int anio;
    int kilometraje;
    char nombrePropietario[100];
    char cedulaPropietario[20];
    char telefonoPropietario[20];
    bool eliminado;
    std::time_t fechaCreacion;
    std::time_t fechaUltimaModificacion;

    static bool copiarTexto(char* destino, std::size_t capacidad, const char* origen);

public:
    
    Vehiculo();

    
    Vehiculo(const char* placa, const char* marca, const char* modelo,
             int anio, int kilometraje, const char* nombrePropietario,
             const char* cedulaPropietario, const char* telefonoPropietario);

    
    Vehiculo(int id, const char* placa, const char* marca, const char* modelo,
             int anio, int kilometraje, const char* nombrePropietario,
             const char* cedulaPropietario, const char* telefonoPropietario,
             bool eliminado, std::time_t fechaCreacion,
             std::time_t fechaUltimaModificacion);

    
    int getId() const;
    const char* getPlaca() const;
    const char* getMarca() const;
    const char* getModelo() const;
    int getAnio() const;
    int getKilometraje() const;
    const char* getNombrePropietario() const;
    const char* getCedulaPropietario() const;
    const char* getTelefonoPropietario() const;
    bool estaEliminado() const;
    std::time_t getFechaCreacion() const;
    std::time_t getFechaUltimaModificacion() const;

    
    bool setMarca(const char* valor);
    bool setModelo(const char* valor);
    bool setAnio(int valor);
    bool setKilometraje(int valor);
    bool setNombrePropietario(const char* valor);
    bool setCedulaPropietario(const char* valor);
    bool setTelefonoPropietario(const char* valor);
    bool setEliminado(bool valor);
    bool setFechaUltimaModificacion(std::time_t valor);

    
    bool estaCompleto() const;

    
    static std::size_t tamanoEnBytes();
};


static_assert(sizeof(Vehiculo) == sizeof(compatibilidad_v2::VehiculoLayout),
              "Vehiculo debe conservar el tamano del registro del Proyecto 2");


static_assert(sizeof(Vehiculo) == 288,
              "Vehiculo no ocupa los 288 bytes documentados en el Proyecto 2");


static_assert(std::is_trivially_copyable<Vehiculo>::value,
              "Vehiculo debe ser trivialmente copiable para la persistencia binaria");

} // namespace taller_v3

#endif
