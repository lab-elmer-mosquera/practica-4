#pragma once

#include <cstdint>
#include <ostream>
#include "radix.h"

class Enlace {
public:
    std::uint32_t destino = 0;
    int costo = 0;
    std::uint32_t siguiente_salto = 0;

    Enlace() = default;

    Enlace(std::uint32_t destino, int costo, std::uint32_t siguiente_salto)
        : destino(destino), costo(costo), siguiente_salto(siguiente_salto) {}

    bool es_directo() const {
        return destino == siguiente_salto;
    }

    // Permite usar Enlace directamente en std::priority_queue con std::greater<Enlace>
    bool operator>(const Enlace& otro) const {
        if (costo != otro.costo) {
            return costo > otro.costo;
        }
        return destino > otro.destino;
    }

    friend std::ostream& operator<<(std::ostream& os, const Enlace& e) {
        return os << radix::id_a_nombre(e.destino)
        << " | Costo: " << e.costo
        << " | Via: " << radix::id_a_nombre(e.siguiente_salto);
    }
};