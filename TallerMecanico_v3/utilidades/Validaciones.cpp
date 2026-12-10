#include "Validaciones.hpp"

#include <cmath>
#include <cctype>

namespace taller_v3 {
namespace {

bool esBisiesto(int anio) {
    return (anio % 4 == 0 && anio % 100 != 0) || (anio % 400 == 0);
}

bool todosDigitos(const std::string& texto, std::size_t inicio,
                  std::size_t cantidad) {
    for (std::size_t indice = inicio; indice < inicio + cantidad; ++indice) {
        if (indice >= texto.size() ||
            !std::isdigit(static_cast<unsigned char>(texto[indice]))) {
            return false;
        }
    }
    return true;
}

} // namespace

bool Validaciones::textoObligatorio(const std::string& valor,
                                    std::size_t longitudMaxima) {
    return !valor.empty() && valor.size() <= longitudMaxima;
}

bool Validaciones::placaValida(const std::string& placa) {
    // Requisito del enunciado: entre 6 y 7 caracteres alfanumericos.
    if (placa.size() < 6 || placa.size() > 7) {
        return false;
    }
    for (unsigned char caracter : placa) {
        if (!std::isalnum(caracter)) {
            return false;
        }
    }
    return true;
}

bool Validaciones::fechaISOValida(const std::string& fecha) {
    if (fecha.size() != 10 || fecha[4] != '-' || fecha[7] != '-' ||
        !todosDigitos(fecha, 0, 4) || !todosDigitos(fecha, 5, 2) ||
        !todosDigitos(fecha, 8, 2)) {
        return false;
    }

    const int anio = (fecha[0] - '0') * 1000 + (fecha[1] - '0') * 100 +
                     (fecha[2] - '0') * 10 + (fecha[3] - '0');
    const int mes = (fecha[5] - '0') * 10 + (fecha[6] - '0');
    const int dia = (fecha[8] - '0') * 10 + (fecha[9] - '0');
    if (anio < 1 || mes < 1 || mes > 12 || dia < 1) {
        return false;
    }

    static const int diasPorMes[] = {
        31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
    };
    int maximo = diasPorMes[mes - 1];
    if (mes == 2 && esBisiesto(anio)) {
        maximo = 29;
    }
    return dia <= maximo;
}

bool Validaciones::enteroEnRango(int valor, int minimo, int maximo) {
    return minimo <= maximo && valor >= minimo && valor <= maximo;
}

bool Validaciones::precioPositivo(float precio) {
    return std::isfinite(precio) && precio > 0.0F;
}

} // namespace taller_v3
