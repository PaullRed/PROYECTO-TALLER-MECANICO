#include "Formatos.hpp"

#include <cctype>
#include <iomanip>
#include <sstream>

namespace taller_v3 {

std::string Formatos::fechaHoraLegible(std::time_t valor) {
    if (valor <= 0) {
        return "Sin fecha";
    }

    std::tm tiempoLocal{};
#ifdef _WIN32
    if (localtime_s(&tiempoLocal, &valor) != 0) {
        return "Fecha invalida";
    }
#else
    if (localtime_r(&valor, &tiempoLocal) == nullptr) {
        return "Fecha invalida";
    }
#endif

    std::ostringstream salida;
    salida << std::put_time(&tiempoLocal, "%Y-%m-%d %H:%M:%S");
    return salida.str();
}

std::string Formatos::moneda(float valor) {
    std::ostringstream salida;
    salida << std::fixed << std::setprecision(2) << valor;
    return salida.str();
}

std::string Formatos::normalizarComparacion(const std::string& texto) {
    std::string resultado = texto;
    for (char& caracter : resultado) {
        caracter = static_cast<char>(
            std::tolower(static_cast<unsigned char>(caracter)));
    }
    return resultado;
}

std::string Formatos::alinearIzquierda(const std::string& texto,
                                       std::size_t ancho) {
    if (texto.size() >= ancho) {
        return texto.substr(0, ancho);
    }
    return texto + std::string(ancho - texto.size(), ' ');
}

std::string Formatos::alinearDerecha(const std::string& texto,
                                     std::size_t ancho) {
    if (texto.size() >= ancho) {
        return texto.substr(0, ancho);
    }
    return std::string(ancho - texto.size(), ' ') + texto;
}

} // namespace taller_v3
