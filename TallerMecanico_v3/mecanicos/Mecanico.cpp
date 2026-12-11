#include "Mecanico.hpp"
#include "../utilidades/Validaciones.hpp"

#include <cstring>

namespace taller_v3 {

bool Mecanico::copiarTexto(char* destino, std::size_t capacidad, const char* origen) {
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

bool Mecanico::fechaIngresoValida(const char* fecha) {
    return fecha != nullptr && Validaciones::fechaISOValida(fecha);
}

Mecanico::Mecanico()
    : id(0), eliminado(false), fechaCreacion(0), fechaUltimaModificacion(0) {
    nombre[0] = '\0';
    cedula[0] = '\0';
    especialidad[0] = '\0';
    fechaIngreso[0] = '\0';
}

Mecanico::Mecanico(const char* nombreValor, const char* cedulaValor,
                   const char* especialidadValor, const char* fechaIngresoValor)
    : Mecanico() {
    copiarTexto(nombre, sizeof(nombre), nombreValor);
    copiarTexto(cedula, sizeof(cedula), cedulaValor);
    setEspecialidad(especialidadValor);
    if (fechaIngresoValida(fechaIngresoValor)) {
        copiarTexto(fechaIngreso, sizeof(fechaIngreso), fechaIngresoValor);
    }
}

Mecanico::Mecanico(int idValor, const char* nombreValor, const char* cedulaValor,
                   const char* especialidadValor, const char* fechaIngresoValor,
                   bool eliminadoValor, std::time_t fechaCreacionValor,
                   std::time_t fechaUltimaModificacionValor)
    : Mecanico(nombreValor, cedulaValor, especialidadValor, fechaIngresoValor) {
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

int Mecanico::getId() const { return id; }
const char* Mecanico::getNombre() const { return nombre; }
const char* Mecanico::getCedula() const { return cedula; }
const char* Mecanico::getEspecialidad() const { return especialidad; }
const char* Mecanico::getFechaIngreso() const { return fechaIngreso; }
bool Mecanico::estaEliminado() const { return eliminado; }
std::time_t Mecanico::getFechaCreacion() const { return fechaCreacion; }
std::time_t Mecanico::getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

bool Mecanico::setNombre(const char* valor) {
    return copiarTexto(nombre, sizeof(nombre), valor);
}

bool Mecanico::setEspecialidad(const char* valor) {
    if (!especialidadValida(valor)) {
        return false;
    }
    return copiarTexto(especialidad, sizeof(especialidad), valor);
}

bool Mecanico::setEliminado(bool valor) {
    eliminado = valor;
    return true;
}

bool Mecanico::setFechaUltimaModificacion(std::time_t valor) {
    if (valor <= 0) {
        return false;
    }
    fechaUltimaModificacion = valor;
    return true;
}

bool Mecanico::estaCompleto() const {
    return nombre[0] != '\0' && cedula[0] != '\0' &&
           especialidadValida(especialidad) && fechaIngresoValida(fechaIngreso);
}

bool Mecanico::especialidadValida(const char* valor) {
    if (valor == nullptr) {
        return false;
    }

    return std::strcmp(valor, "MOTOR") == 0 ||
           std::strcmp(valor, "FRENOS") == 0 ||
           std::strcmp(valor, "ELECTRICIDAD") == 0 ||
           std::strcmp(valor, "SUSPENSION") == 0 ||
           std::strcmp(valor, "GENERAL") == 0;
}

std::size_t Mecanico::tamanoEnBytes() {
    return sizeof(Mecanico);
}

} 
