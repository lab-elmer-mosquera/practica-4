#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <string_view>

namespace radix {

    inline constexpr std::size_t max_longitud_nombre = 6;
    inline constexpr std::uint32_t max_id_valido = 321272406u;

    inline bool es_nombre_valido(std::string_view nombre) {
        if (nombre.empty() || nombre.size() > max_longitud_nombre) {
            return false;
        }
        for (char c : nombre) {
            if ((c < 'A') || (c > 'Z')) {
                return false;
            }
        }
        return true;
    }

    inline std::uint32_t nombre_a_id(std::string_view nombre) {
        if (!es_nombre_valido(nombre)) {
            throw std::invalid_argument(
                "Nombre invalido: use entre 1 y 6 letras mayusculas (A-Z)."
                );
        }
        std::uint32_t id = 0;
        for (char c : nombre) {
            id = id * 26u + static_cast<std::uint32_t>(c - 'A' + 1);
        }
        return id;
    }

    inline std::string id_a_nombre(std::uint32_t id) {
        if (id == 0 || id > max_id_valido) {
            throw std::invalid_argument(
                "ID invalido: debe estar en el rango [1, 321272406]."
                );
        }
        std::string nombre;
        while (id > 0) {
            --id; // Ajuste esencial para base 26 biyectiva (sin simbolo cero)
            nombre.push_back(static_cast<char>('A' + (id % 26u)));
            id /= 26u;
        }
        std::ranges::reverse(nombre);
        return nombre;
    }

}