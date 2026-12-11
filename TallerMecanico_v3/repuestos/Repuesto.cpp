#include "Repuesto.hpp"

#include <cmath>
#include <cstring>

namespace taller_v3 {

bool Repuesto::copiarTexto(char* destino, std::size_t capacidad, const char* origen) {
    if (destino == nullptr || capacidad == 0 || origen == nullptr) {
        return false;
    }

    const std::size_t longitud = std::strlen(origen);
    if (longitud == 0 || longitud >= capacidad) {
        return false;
    }

    std::memcpy(destino, origen, longitud + 1);
    return true;
}

Repuesto::Repuesto()
    : id(0), precio(0.0F), stock(0), stockMinimo(0), eliminado(false),
      fechaCreacion(0), fechaUltimaModificacion(0) {
    codigo[0] = '\0';
    nombre[0] = '\0';
    marca[0] = '\0';
}

Repuesto::Repuesto(const char* codigoValor, const char* nombreValor,
                   const char* marcaValor, float precioValor,
                   int stockValor, int stockMinimoValor)
    : Repuesto() {
    copiarTexto(codigo, sizeof(codigo), codigoValor);
    copiarTexto(nombre, sizeof(nombre), nombreValor);
    copiarTexto(marca, sizeof(marca), marcaValor);
    setPrecio(precioValor);
    setStock(stockValor);
    setStockMinimo(stockMinimoValor);
}

Repuesto::Repuesto(int idValor, const char* codigoValor, const char* nombreValor,
                   const char* marcaValor, float precioValor, int stockValor,
                   int stockMinimoValor, bool eliminadoValor,
                   std::time_t fechaCreacionValor,
                   std::time_t fechaUltimaModificacionValor)
    : Repuesto(codigoValor, nombreValor, marcaValor, precioValor,
               stockValor, stockMinimoValor) {
    if (idValor > 0) {
        id = idValor;
    }
    eliminado = eliminadoValor;
    if (fechaCreacionValor > 0) {
        fechaCreacion = fechaCreacionValor;
    }
    if (fechaUltimaModificacionValor > 0) {
        fechaUltimaModificacion = fechaUltimaModificacionValor;
    }
}

int Repuesto::getId() const { return id; }
const char* Repuesto::getCodigo() const { return codigo; }
const char* Repuesto::getNombre() const { return nombre; }
const char* Repuesto::getMarca() const { return marca; }
float Repuesto::getPrecio() const { return precio; }
int Repuesto::getStock() const { return stock; }
int Repuesto::getStockMinimo() const { return stockMinimo; }
bool Repuesto::estaEliminado() const { return eliminado; }
std::time_t Repuesto::getFechaCreacion() const { return fechaCreacion; }
std::time_t Repuesto::getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

bool Repuesto::setNombre(const char* valor) {
    return copiarTexto(nombre, sizeof(nombre), valor);
}

bool Repuesto::setMarca(const char* valor) {
    return copiarTexto(marca, sizeof(marca), valor);
}

bool Repuesto::setPrecio(float valor) {
    if (!std::isfinite(valor) || valor <= 0.0F) {
        return false;
    }
    precio = valor;
    return true;
}

bool Repuesto::setStock(int valor) {
    if (valor < 0) {
        return false;
    }
    stock = valor;
    return true;
}

bool Repuesto::setStockMinimo(int valor) {
    if (valor < 0) {
        return false;
    }
    stockMinimo = valor;
    return true;
}

bool Repuesto::setEliminado(bool valor) {
    eliminado = valor;
    return true;
}

bool Repuesto::setFechaUltimaModificacion(std::time_t valor) {
    if (valor <= 0) {
        return false;
    }
    fechaUltimaModificacion = valor;
    return true;
}

bool Repuesto::estaCompleto() const {
    return codigo[0] != '\0' && nombre[0] != '\0' && marca[0] != '\0' &&
           std::isfinite(precio) && precio > 0.0F && stock >= 0 && stockMinimo >= 0;
}

std::size_t Repuesto::tamanoEnBytes() {
    return sizeof(Repuesto);
}

} 
