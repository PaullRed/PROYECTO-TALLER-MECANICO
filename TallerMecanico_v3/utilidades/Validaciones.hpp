#ifndef TALLER_V3_UTILIDADES_VALIDACIONES_HPP
#define TALLER_V3_UTILIDADES_VALIDACIONES_HPP

#include <cstddef>
#include <string>

namespace taller_v3 {

// Utilidad estatica: no representa un objeto del dominio ni puede instanciarse.
class Validaciones {
private:
    Validaciones() = delete;

public:
    static bool textoObligatorio(const std::string& valor,
                                 std::size_t longitudMaxima);
    static bool placaValida(const std::string& placa);
    static bool fechaISOValida(const std::string& fecha);
    static bool enteroEnRango(int valor, int minimo, int maximo);
    static bool precioPositivo(float precio);
};

} // namespace taller_v3

#endif
