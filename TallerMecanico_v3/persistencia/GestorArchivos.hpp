#ifndef TALLER_V3_PERSISTENCIA_GESTOR_ARCHIVOS_HPP
#define TALLER_V3_PERSISTENCIA_GESTOR_ARCHIVOS_HPP

#include "ArchivoHeader.hpp"

#include <ctime>
#include <fstream>
#include <string>
#include <type_traits>

namespace taller_v3 {

// La persistencia solo administra bytes y registros. No conoce placas,
// kilometrajes, stocks ni estados de órdenes.
class GestorArchivos {
public:
    // Indica si la ruta ya existe y puede abrirse para lectura.
    static bool existeArchivo(const std::string& ruta) {
        std::ifstream archivo(ruta, std::ios::binary);
        return archivo.is_open();
    }

    // Operaciones genéricas para archivos de un único registro SIN header.
    // Se necesitan para taller.bin, cuyo formato del Proyecto 2 es especial.
    template <typename T>
    static bool leerUnico(const std::string& ruta, T& resultado) {
        static_assert(std::is_trivially_copyable<T>::value,
                      "El registro debe ser trivialmente copiable");

        std::ifstream archivo(ruta, std::ios::binary | std::ios::ate);
        if (!archivo.is_open() ||
            archivo.tellg() != static_cast<std::streamoff>(sizeof(T))) {
            return false;
        }

        archivo.seekg(0, std::ios::beg);
        T temporal{};
        archivo.read(reinterpret_cast<char*>(&temporal), sizeof(T));
        if (!archivo) {
            return false;
        }
        resultado = temporal;
        return true;
    }

    template <typename T>
    static bool guardarUnico(const std::string& ruta, const T& registro) {
        static_assert(std::is_trivially_copyable<T>::value,
                      "El registro debe ser trivialmente copiable");

        std::ofstream archivo(ruta, std::ios::binary | std::ios::trunc);
        if (!archivo.is_open()) {
            return false;
        }
        archivo.write(reinterpret_cast<const char*>(&registro), sizeof(T));
        archivo.flush();
        return static_cast<bool>(archivo);
    }

    template <typename T>
    static bool sobrescribirUnico(const std::string& ruta, const T& registro) {
        static_assert(std::is_trivially_copyable<T>::value,
                      "El registro debe ser trivialmente copiable");

        std::fstream archivo(ruta, std::ios::binary | std::ios::in | std::ios::out);
        if (!archivo.is_open()) {
            return false;
        }

        archivo.seekg(0, std::ios::end);
        if (archivo.tellg() != static_cast<std::streamoff>(sizeof(T))) {
            return false;
        }

        archivo.clear();
        archivo.seekp(0, std::ios::beg);
        archivo.write(reinterpret_cast<const char*>(&registro), sizeof(T));
        archivo.flush();
        return static_cast<bool>(archivo);
    }

    static bool inicializarArchivo(const std::string& ruta) {
        // Si existe, no se sobrescribe: se conserva el contenido del Proyecto 2.
        std::ifstream existente(ruta, std::ios::binary);
        if (existente.is_open()) {
            ArchivoHeader header{};
            existente.read(reinterpret_cast<char*>(&header), sizeof(header));
            return static_cast<bool>(existente);
        }

        std::ofstream nuevo(ruta, std::ios::binary);
        if (!nuevo.is_open()) {
            return false;
        }

        const ArchivoHeader inicial{0, 1, 0, 1};
        nuevo.write(reinterpret_cast<const char*>(&inicial), sizeof(inicial));
        nuevo.flush();
        return static_cast<bool>(nuevo);
    }

    static bool leerHeader(const std::string& ruta, ArchivoHeader& header) {
        std::ifstream archivo(ruta, std::ios::binary);
        if (!archivo.is_open()) {
            return false;
        }

        archivo.read(reinterpret_cast<char*>(&header), sizeof(header));
        return static_cast<bool>(archivo);
    }

    static bool actualizarHeader(const std::string& ruta, const ArchivoHeader& header) {
        std::fstream archivo(ruta, std::ios::binary | std::ios::in | std::ios::out);
        if (!archivo.is_open()) {
            return false;
        }

        archivo.seekp(0, std::ios::beg);
        archivo.write(reinterpret_cast<const char*>(&header), sizeof(header));
        archivo.flush();
        return static_cast<bool>(archivo);
    }

    template <typename T>
    static std::streamoff calcularPosicionRegistro(int indiceFisico) {
        static_assert(std::is_trivially_copyable<T>::value,
                      "El registro debe ser trivialmente copiable");
        if (indiceFisico < 0) {
            return static_cast<std::streamoff>(-1);
        }

        return static_cast<std::streamoff>(sizeof(ArchivoHeader)) +
               static_cast<std::streamoff>(indiceFisico) *
                   static_cast<std::streamoff>(sizeof(T));
    }

    // Guarda un registro ya construido con el ID indicado por el header.
    // La operación de dominio consulta proximoID y construye la entidad.
    template <typename T>
    static bool guardar(const std::string& ruta, const T& registro) {
        static_assert(std::is_trivially_copyable<T>::value,
                      "La entidad debe ser trivialmente copiable para guardarse byte a byte");

        ArchivoHeader header{};
        if (!leerHeader(ruta, header)) {
            return false;
        }

        if (registro.getId() != header.proximoID || header.proximoID <= 0) {
            return false;
        }

        std::ofstream archivo(ruta, std::ios::binary | std::ios::app);
        if (!archivo.is_open()) {
            return false;
        }

        archivo.write(reinterpret_cast<const char*>(&registro), sizeof(T));
        archivo.flush();
        if (!archivo) {
            return false;
        }
        archivo.close();

        ++header.cantidadRegistros;
        ++header.proximoID;
        if (!registro.estaEliminado()) {
            ++header.registrosActivos;
        }

        return actualizarHeader(ruta, header);
    }

    // Lee por ID mediante cálculo de posición. También devuelve registros
    // eliminados: la capa de negocio decide si puede utilizarlos.
    template <typename T>
    static bool leerPorID(const std::string& ruta, int id, T& resultado) {
        static_assert(std::is_trivially_copyable<T>::value,
                      "La entidad debe ser trivialmente copiable para leerse byte a byte");

        ArchivoHeader header{};
        if (!leerHeader(ruta, header) || id <= 0 ||
            id >= header.proximoID || id > header.cantidadRegistros) {
            return false;
        }

        std::ifstream archivo(ruta, std::ios::binary);
        if (!archivo.is_open()) {
            return false;
        }

        const std::streamoff posicion = calcularPosicionRegistro<T>(id - 1);
        archivo.seekg(posicion, std::ios::beg);

        T temporal{};
        archivo.read(reinterpret_cast<char*>(&temporal), sizeof(T));
        if (!archivo || temporal.getId() != id) {
            return false;
        }

        resultado = temporal;
        return true;
    }

    template <typename T>
    static bool sobrescribir(const std::string& ruta, const T& registro) {
        static_assert(std::is_trivially_copyable<T>::value,
                      "La entidad debe ser trivialmente copiable para sobrescribirse byte a byte");

        ArchivoHeader header{};
        const int id = registro.getId();
        if (!leerHeader(ruta, header) || id <= 0 ||
            id >= header.proximoID || id > header.cantidadRegistros) {
            return false;
        }

        std::fstream archivo(ruta, std::ios::binary | std::ios::in | std::ios::out);
        if (!archivo.is_open()) {
            return false;
        }

        const std::streamoff posicion = calcularPosicionRegistro<T>(id - 1);
        T existente{};
        archivo.seekg(posicion, std::ios::beg);
        archivo.read(reinterpret_cast<char*>(&existente), sizeof(T));
        if (!archivo || existente.getId() != id) {
            return false;
        }

        archivo.clear();
        archivo.seekp(posicion, std::ios::beg);
        archivo.write(reinterpret_cast<const char*>(&registro), sizeof(T));
        archivo.flush();
        return static_cast<bool>(archivo);
    }

    template <typename T>
    static bool marcarComoEliminado(const std::string& ruta, int id) {
        static_assert(std::is_trivially_copyable<T>::value,
                      "La entidad debe ser trivialmente copiable para marcarse eliminada");

        ArchivoHeader header{};
        T registro{};
        if (!leerHeader(ruta, header) || id <= 0 ||
            id >= header.proximoID || id > header.cantidadRegistros ||
            !leerPorID<T>(ruta, id, registro) || registro.estaEliminado()) {
            return false;
        }

        if (header.registrosActivos <= 0 ||
            !registro.setEliminado(true) ||
            !registro.setFechaUltimaModificacion(std::time(nullptr))) {
            return false;
        }

        const std::streamoff posicion = calcularPosicionRegistro<T>(id - 1);
        std::fstream archivo(ruta, std::ios::binary | std::ios::in | std::ios::out);
        if (!archivo.is_open()) {
            return false;
        }

        archivo.seekp(posicion, std::ios::beg);
        archivo.write(reinterpret_cast<const char*>(&registro), sizeof(T));
        archivo.flush();
        if (!archivo) {
            return false;
        }
        archivo.close();

        --header.registrosActivos;
        return actualizarHeader(ruta, header);
    }

    template <typename T>
    static bool contarActivos(const std::string& ruta, int& cantidad) {
        static_assert(std::is_trivially_copyable<T>::value,
                      "La entidad debe ser trivialmente copiable");
        ArchivoHeader header{};
        if (!leerHeader(ruta, header)) {
            return false;
        }

        cantidad = header.registrosActivos;
        return true;
    }

    // Recorrido binario de compatibilidad: lee registros de tamaño T sin exigir
    // getters. Se usa temporalmente para consultar OrdenServicio del Proyecto 2
    // mientras ese módulo todavía no ha sido migrado a clase.
    template <typename T, typename Funcion>
    static bool recorrerRegistros(const std::string& ruta, Funcion procesar) {
        static_assert(std::is_trivially_copyable<T>::value,
                      "El registro debe ser trivialmente copiable para recorrerse byte a byte");

        ArchivoHeader header{};
        if (!leerHeader(ruta, header)) {
            return false;
        }

        std::ifstream archivo(ruta, std::ios::binary);
        if (!archivo.is_open()) {
            return false;
        }

        for (int indice = 0; indice < header.cantidadRegistros; ++indice) {
            T registro{};
            const std::streamoff posicion =
                static_cast<std::streamoff>(sizeof(ArchivoHeader)) +
                static_cast<std::streamoff>(indice) * static_cast<std::streamoff>(sizeof(T));
            archivo.seekg(posicion, std::ios::beg);
            archivo.read(reinterpret_cast<char*>(&registro), sizeof(T));
            if (!archivo) {
                return false;
            }
            procesar(registro);
        }

        return true;
    }

    // Recorre registros uno a uno sin cargar todo el archivo en memoria.
    // La función recibida debe aceptar const T& y no necesita devolver valor.
    template <typename T, typename Funcion>
    static bool recorrer(const std::string& ruta, Funcion procesar) {
        static_assert(std::is_trivially_copyable<T>::value,
                      "La entidad debe ser trivialmente copiable para recorrerse byte a byte");

        ArchivoHeader header{};
        if (!leerHeader(ruta, header)) {
            return false;
        }

        std::ifstream archivo(ruta, std::ios::binary);
        if (!archivo.is_open()) {
            return false;
        }

        for (int indice = 0; indice < header.cantidadRegistros; ++indice) {
            T registro{};
            archivo.seekg(calcularPosicionRegistro<T>(indice), std::ios::beg);
            archivo.read(reinterpret_cast<char*>(&registro), sizeof(T));
            if (!archivo || registro.getId() != indice + 1) {
                return false;
            }
            procesar(registro);
        }

        return true;
    }
};

} // namespace taller_v3

#endif
