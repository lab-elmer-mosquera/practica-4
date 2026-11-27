#include "enrutador.h"

Enrutador::Enrutador() = default;

Enrutador::Enrutador(std::uint32_t id) : id_(id) {}

std::uint32_t Enrutador::obtener_id() const { return id_; }

std::string Enrutador::obtener_nombre() const { return radix::id_a_nombre(id_); }

const std::map<std::uint32_t, int> &Enrutador::obtener_vecinos() const { return vecinos_; }

const std::map<std::uint32_t, Enlace> &Enrutador::obtener_tabla_enrutamiento() const {
    return tabla_enrutamiento_;
}

void Enrutador::agregar_o_actualizar_vecino(std::uint32_t id_vecino, int costo) {
    if (costo <= 0) {
        throw std::invalid_argument("El costo de un enlace debe ser mayor a 0.");
    }
    vecinos_[id_vecino] = costo;
}

void Enrutador::eliminar_vecino(std::uint32_t id_vecino) {
    vecinos_.erase(id_vecino);
}

bool Enrutador::es_vecino_de(std::uint32_t id_vecino) const {
    return vecinos_.contains(id_vecino);
}

void Enrutador::limpiar_tabla() {
    tabla_enrutamiento_.clear();
}

void Enrutador::actualizar_ruta(const Enlace &enlace) {
    tabla_enrutamiento_[enlace.destino] = enlace;
}

bool Enrutador::tiene_ruta_a(std::uint32_t id_destino) const {
    return tabla_enrutamiento_.contains(id_destino);
}

std::optional<Enlace> Enrutador::obtener_ruta_a(std::uint32_t id_destino) const {
    auto it = tabla_enrutamiento_.find(id_destino);
    if (it == tabla_enrutamiento_.end()) {
        return std::nullopt;
    }
    return it->second;
}
