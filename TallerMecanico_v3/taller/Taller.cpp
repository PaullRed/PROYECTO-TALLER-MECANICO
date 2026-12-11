#include "Taller.hpp"

#include <cstring>

namespace taller_v3 {

bool Taller::copiarTexto(char* destino, std::size_t capacidad,
                         const char* origen) {
    if (destino == nullptr || origen == nullptr || capacidad == 0) {
        return false;
    }

    const std::size_t longitud = std::strlen(origen);
    if (longitud == 0 || longitud >= capacidad) {
        return false;
    }

    std::memcpy(destino, origen, longitud + 1);
    return true;
}

Taller::Taller()
    : fechaCreacion(0), fechaUltimaModificacion(0) {
    nombre[0] = '\0';
    rif[0] = '\0';
    direccion[0] = '\0';
    telefono[0] = '\0';
}

Taller::Taller(const char* nombreValor, const char* rifValor,
               const char* direccionValor, const char* telefonoValor)
    : Taller() {
    const bool datosCopiados = setNombre(nombreValor) &&
                               setRif(rifValor) &&
                               setDireccion(direccionValor) &&
                               setTelefono(telefonoValor);
    if (datosCopiados) {
        fechaCreacion = std::time(nullptr);
        fechaUltimaModificacion = fechaCreacion;
    }
}

Taller::Taller(const char* nombreValor, const char* rifValor,
               const char* direccionValor, const char* telefonoValor,
               std::time_t fechaCreacionValor,
               std::time_t fechaUltimaModificacionValor)
    : Taller(nombreValor, rifValor, direccionValor, telefonoValor) {
    if (fechaCreacionValor > 0) {
        fechaCreacion = fechaCreacionValor;
    }
    if (fechaUltimaModificacionValor > 0) {
        fechaUltimaModificacion = fechaUltimaModificacionValor;
    }
}

const char* Taller::getNombre() const { return nombre; }
const char* Taller::getRif() const { return rif; }
const char* Taller::getDireccion() const { return direccion; }
const char* Taller::getTelefono() const { return telefono; }
std::time_t Taller::getFechaCreacion() const { return fechaCreacion; }
std::time_t Taller::getFechaUltimaModificacion() const {
    return fechaUltimaModificacion;
}

bool Taller::setNombre(const char* valor) {
    return copiarTexto(nombre, sizeof(nombre), valor);
}

bool Taller::setRif(const char* valor) {
    return copiarTexto(rif, sizeof(rif), valor);
}

bool Taller::setDireccion(const char* valor) {
    return copiarTexto(direccion, sizeof(direccion), valor);
}

bool Taller::setTelefono(const char* valor) {
    return copiarTexto(telefono, sizeof(telefono), valor);
}

bool Taller::setFechaUltimaModificacion(std::time_t valor) {
    if (valor <= 0) {
        return false;
    }
    fechaUltimaModificacion = valor;
    return true;
}

bool Taller::estaCompleto() const {
    return nombre[0] != '\0' && rif[0] != '\0' &&
           direccion[0] != '\0' && telefono[0] != '\0' &&
           fechaCreacion > 0 && fechaUltimaModificacion > 0;
}

std::size_t Taller::tamanoEnBytes() {
    return sizeof(Taller);
}

} // namespace taller_v3
