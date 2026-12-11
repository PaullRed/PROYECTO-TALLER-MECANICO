#include "Vehiculo.hpp"

#include <cstring>

namespace taller_v3 {

bool Vehiculo::copiarTexto(char* destino, std::size_t capacidad, const char* origen) {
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

Vehiculo::Vehiculo()
    : id(0), anio(0), kilometraje(0), eliminado(false),
      fechaCreacion(0), fechaUltimaModificacion(0) {
    placa[0] = '\0';
    marca[0] = '\0';
    modelo[0] = '\0';
    nombrePropietario[0] = '\0';
    cedulaPropietario[0] = '\0';
    telefonoPropietario[0] = '\0';
}

Vehiculo::Vehiculo(const char* placaValor, const char* marcaValor,
                   const char* modeloValor, int anioValor,
                   int kilometrajeValor, const char* nombrePropietarioValor,
                   const char* cedulaPropietarioValor,
                   const char* telefonoPropietarioValor)
    : Vehiculo() {
    copiarTexto(placa, sizeof(placa), placaValor);
    copiarTexto(marca, sizeof(marca), marcaValor);
    copiarTexto(modelo, sizeof(modelo), modeloValor);
    copiarTexto(nombrePropietario, sizeof(nombrePropietario), nombrePropietarioValor);
    copiarTexto(cedulaPropietario, sizeof(cedulaPropietario), cedulaPropietarioValor);
    copiarTexto(telefonoPropietario, sizeof(telefonoPropietario), telefonoPropietarioValor);
    setAnio(anioValor);
    setKilometraje(kilometrajeValor);
}

Vehiculo::Vehiculo(int idValor, const char* placaValor, const char* marcaValor,
                   const char* modeloValor, int anioValor, int kilometrajeValor,
                   const char* nombrePropietarioValor, const char* cedulaPropietarioValor,
                   const char* telefonoPropietarioValor, bool eliminadoValor,
                   std::time_t fechaCreacionValor,
                   std::time_t fechaUltimaModificacionValor)
    : Vehiculo(placaValor, marcaValor, modeloValor, anioValor, kilometrajeValor,
               nombrePropietarioValor, cedulaPropietarioValor, telefonoPropietarioValor) {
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

// Getters
int Vehiculo::getId() const { return id; }
const char* Vehiculo::getPlaca() const { return placa; }
const char* Vehiculo::getMarca() const { return marca; }
const char* Vehiculo::getModelo() const { return modelo; }
int Vehiculo::getAnio() const { return anio; }
int Vehiculo::getKilometraje() const { return kilometraje; }
const char* Vehiculo::getNombrePropietario() const { return nombrePropietario; }
const char* Vehiculo::getCedulaPropietario() const { return cedulaPropietario; }
const char* Vehiculo::getTelefonoPropietario() const { return telefonoPropietario; }
bool Vehiculo::estaEliminado() const { return eliminado; }
std::time_t Vehiculo::getFechaCreacion() const { return fechaCreacion; }
std::time_t Vehiculo::getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

// Setters
bool Vehiculo::setMarca(const char* valor) {
    return copiarTexto(marca, sizeof(marca), valor);
}

bool Vehiculo::setModelo(const char* valor) {
    return copiarTexto(modelo, sizeof(modelo), valor);
}

bool Vehiculo::setAnio(int valor) {
    if (valor < 1950 || valor > 2027) {
        return false;
    }
    anio = valor;
    return true;
}

bool Vehiculo::setKilometraje(int valor) {
    if (valor < 0) {
        return false;
    }
    kilometraje = valor;
    return true;
}

bool Vehiculo::setNombrePropietario(const char* valor) {
    return copiarTexto(nombrePropietario, sizeof(nombrePropietario), valor);
}

bool Vehiculo::setCedulaPropietario(const char* valor) {
    return copiarTexto(cedulaPropietario, sizeof(cedulaPropietario), valor);
}

bool Vehiculo::setTelefonoPropietario(const char* valor) {
    return copiarTexto(telefonoPropietario, sizeof(telefonoPropietario), valor);
}

bool Vehiculo::setEliminado(bool valor) {
    eliminado = valor;
    return true;
}

bool Vehiculo::setFechaUltimaModificacion(std::time_t valor) {
    if (valor <= 0) {
        return false;
    }
    fechaUltimaModificacion = valor;
    return true;
}

bool Vehiculo::estaCompleto() const {
    return placa[0] != '\0' &&
           marca[0] != '\0' &&
           modelo[0] != '\0' &&
           anio >= 1950 && anio <= 2027 &&
           kilometraje >= 0 &&
           nombrePropietario[0] != '\0' &&
           cedulaPropietario[0] != '\0' &&
           telefonoPropietario[0] != '\0';
}

std::size_t Vehiculo::tamanoEnBytes() {
    return sizeof(Vehiculo);
}

} // namespace taller_v3
