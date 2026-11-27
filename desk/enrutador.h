#pragma once

#include <cstdint>
#include <map>
#include <optional>
#include <stdexcept>
#include <string>
#include "enlace.h"
#include "radix.h"

class Enrutador {
private:
    std::uint32_t id_ = 0;
    std::map<std::uint32_t, int> vecinos_;               // id_vecino  -> costo directo
    std::map<std::uint32_t, Enlace> tabla_enrutamiento_; // id_destino -> Enlace (ruta logica)

public:
    Enrutador();

    explicit Enrutador(std::uint32_t id);

    // --- Identidad ---
    std::uint32_t obtener_id() const;
    std::string obtener_nombre() const;

    // --- Consultas de contenedores ---
    const std::map<std::uint32_t, int>& obtener_vecinos() const;
    const std::map<std::uint32_t, Enlace>& obtener_tabla_enrutamiento() const;

    // --- Gestion de vecinos directos (llamada por Red) ---
    void agregar_o_actualizar_vecino(std::uint32_t id_vecino, int costo);

    void eliminar_vecino(std::uint32_t id_vecino);

    bool es_vecino_de(std::uint32_t id_vecino) const;

    // --- Gestion de tabla de enrutamiento (llamada por Red tras Dijkstra) ---
    void limpiar_tabla();

    void actualizar_ruta(const Enlace& enlace);

    bool tiene_ruta_a(std::uint32_t id_destino) const;

    std::optional<Enlace> obtener_ruta_a(std::uint32_t id_destino) const;
};