#include "../vehiculos/Vehiculo.hpp"

#include <iostream>

int main() {
    taller_v3::Vehiculo vehiculo(
        "ABC123", "Toyota", "Corolla", 2020, 45000,
        "Juan Perez", "12345678", "04141234567"
    );

    std::cout << "Vehiculo completo: "
              << (vehiculo.estaCompleto() ? "SI" : "NO") << '\n';
    std::cout << "Placa: " << vehiculo.getPlaca() << '\n';
    std::cout << "Tamano: " << vehiculo.tamanoEnBytes() << " bytes\n";

    const int anioAnterior = vehiculo.getAnio();
    const bool aceptado = vehiculo.setAnio(1900);

    std::cout << "Intento de cambiar el anio a 1900: "
              << (aceptado ? "ACEPTADO" : "RECHAZADO") << '\n';
    std::cout << "El anio se conserva en: " << vehiculo.getAnio() << '\n';

    return (vehiculo.getAnio() == anioAnterior && !aceptado) ? 0 : 1;
}
