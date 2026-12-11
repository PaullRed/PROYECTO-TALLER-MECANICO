#include "../utilidades/Validaciones.hpp"
#include "../utilidades/Formatos.hpp"

#include <ctime>
#include <iostream>
#include <type_traits>

using namespace taller_v3;

static_assert(!std::is_default_constructible<Validaciones>::value,
              "Validaciones no debe poder instanciarse");
static_assert(!std::is_default_constructible<Formatos>::value,
              "Formatos no debe poder instanciarse");

int main() {
    int fallos = 0;
    const auto comprobar = [&fallos](const char* nombre, bool correcto) {
        std::cout << nombre << ": " << (correcto ? "OK" : "FALLO") << '\n';
        if (!correcto) {
            ++fallos;
        }
    };

    comprobar("Placa alfanumerica de seis caracteres",
              Validaciones::placaValida("ABC123"));
    comprobar("Placa con longitud incorrecta rechazada",
              !Validaciones::placaValida("AB12"));
    comprobar("Placa con simbolos rechazada",
              !Validaciones::placaValida("ABC-123"));
    comprobar("Fecha ISO valida",
              Validaciones::fechaISOValida("2024-02-29"));
    comprobar("Fecha inexistente rechazada",
              !Validaciones::fechaISOValida("2025-02-29"));
    comprobar("Texto obligatorio con limite",
              Validaciones::textoObligatorio("Motor", 20));
    comprobar("Precio finito positivo",
              Validaciones::precioPositivo(12.5F));
    comprobar("Precio cero rechazado",
              !Validaciones::precioPositivo(0.0F));
    comprobar("Comparacion sin distinguir mayusculas",
              Formatos::normalizarComparacion("TALLER") == "taller");
    comprobar("Alineacion de texto",
              Formatos::alinearIzquierda("ABC", 5) == "ABC  " &&
              Formatos::alinearDerecha("ABC", 5) == "  ABC");
    comprobar("Fecha sin valor identificada",
              Formatos::fechaHoraLegible(static_cast<std::time_t>(0)) == "Sin fecha");

    return fallos == 0 ? 0 : 1;
}
