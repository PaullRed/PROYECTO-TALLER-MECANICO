#ifndef TALLER_V3_UTILIDADES_FORMATOS_HPP
#define TALLER_V3_UTILIDADES_FORMATOS_HPP

#include <ctime>
#include <string>

namespace taller_v3 {

// Utilidad de presentacion: sus metodos son estaticos y no se instancia.
class Formatos {
private:
    Formatos() = delete;

public:
    static std::string fechaHoraLegible(std::time_t valor);
    static std::string moneda(float valor);
    static std::string normalizarComparacion(const std::string& texto);
    static std::string alinearIzquierda(const std::string& texto,
                                        std::size_t ancho);
    static std::string alinearDerecha(const std::string& texto,
                                      std::size_t ancho);
};

} // namespace taller_v3

#endif
