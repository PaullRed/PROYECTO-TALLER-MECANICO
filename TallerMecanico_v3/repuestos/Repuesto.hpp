#ifndef TALLER_V3_REPUESTOS_REPUESTO_HPP
#define TALLER_V3_REPUESTOS_REPUESTO_HPP

#include <cstddef>
#include <ctime>
#include <type_traits>

namespace taller_v3 {

namespace compatibilidad_v2 {
struct RepuestoLayout {
    int id;
    char codigo[20];
    char nombre[100];
    char marca[50];
    float precio;
    int stock;
    int stockMinimo;
    bool eliminado;
    std::time_t fechaCreacion;
    std::time_t fechaUltimaModificacion;
};
} 

class Repuesto {
private:
    
    int id;
    char codigo[20];
    char nombre[100];
    char marca[50];
    float precio;
    int stock;
    int stockMinimo;
    bool eliminado;
    std::time_t fechaCreacion;
    std::time_t fechaUltimaModificacion;

    static bool copiarTexto(char* destino, std::size_t capacidad, const char* origen);

public:
    Repuesto();

    
    
    Repuesto(const char* codigo, const char* nombre, const char* marca,
             float precio, int stock, int stockMinimo);

    
    Repuesto(int id, const char* codigo, const char* nombre, const char* marca,
             float precio, int stock, int stockMinimo, bool eliminado,
             std::time_t fechaCreacion, std::time_t fechaUltimaModificacion);

    int getId() const;
    const char* getCodigo() const;
    const char* getNombre() const;
    const char* getMarca() const;
    float getPrecio() const;
    int getStock() const;
    int getStockMinimo() const;
    bool estaEliminado() const;
    std::time_t getFechaCreacion() const;
    std::time_t getFechaUltimaModificacion() const;

    
    bool setNombre(const char* valor);
    bool setMarca(const char* valor);
    bool setPrecio(float valor);
    bool setStock(int valor);
    bool setStockMinimo(int valor);
    bool setEliminado(bool valor);
    bool setFechaUltimaModificacion(std::time_t valor);

    bool estaCompleto() const;
    static std::size_t tamanoEnBytes();
};

static_assert(sizeof(Repuesto) == sizeof(compatibilidad_v2::RepuestoLayout),
              "Repuesto debe conservar el tamano del registro del Proyecto 2");
static_assert(sizeof(Repuesto) == 208,
              "Repuesto no ocupa los 208 bytes documentados en el Proyecto 2");
static_assert(std::is_trivially_copyable<Repuesto>::value,
              "Repuesto debe ser trivialmente copiable para la persistencia binaria");

} 

#endif
