#ifndef TALLER_V3_MANTENIMIENTO_MANTENIMIENTO_HPP
#define TALLER_V3_MANTENIMIENTO_MANTENIMIENTO_HPP

#include <string>
#include <vector>

namespace taller_v3 {

struct InformeIntegridad {
    int vehiculosVerificados = 0;
    int mecanicosVerificados = 0;
    int repuestosVerificados = 0;
    int ordenesVerificadas = 0;
    bool comprobacionCompleta = false;
    std::vector<std::string> problemas;

    bool sistemaIntegro() const;
};

class Mantenimiento {
public:
    // Devuelve true si pudo revisar todos los archivos. Los problemas de datos
    // se entregan en el informe y no provocan reparaciones automaticas.
    static bool verificarIntegridad(const std::string& rutaTaller,
                                    const std::string& rutaVehiculos,
                                    const std::string& rutaMecanicos,
                                    const std::string& rutaRepuestos,
                                    const std::string& rutaOrdenes,
                                    InformeIntegridad& informe);

    // Copia los cinco archivos binarios a una carpeta nueva dentro de
    // carpetaDestino. Si alguna copia falla, elimina el respaldo incompleto.
    static bool crearBackup(const std::string& carpetaDestino,
                            const std::string& rutaTaller,
                            const std::string& rutaVehiculos,
                            const std::string& rutaMecanicos,
                            const std::string& rutaRepuestos,
                            const std::string& rutaOrdenes,
                            std::string& rutaCarpetaCreada);
};

} // namespace taller_v3

#endif
