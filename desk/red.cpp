#include "red.h"

void Red::calcular_tabla(std::uint32_t origen) {
    constexpr int inf = std::numeric_limits<int>::max();

    std::map<std::uint32_t, int> dist;
    std::map<std::uint32_t, std::uint32_t> padre;
    for (const auto& [id, _] : enrutadores_) {
        dist[id] = inf;
    }

    // Usamos Enlace directamente en el min-heap gracias a Enlace::operator>
    std::priority_queue<Enlace, std::vector<Enlace>, std::greater<Enlace>> pq;
    dist[origen] = 0;
    pq.push(Enlace{origen, 0, origen});

    while (!pq.empty()) {
        Enlace actual = pq.top();
        pq.pop();

        if (actual.costo > dist[actual.destino]) {
            continue;
        }

        for (const auto& [vecino, costo_enlace] : enrutadores_.at(actual.destino).obtener_vecinos()) {
            int nuevo_costo = actual.costo + costo_enlace;
            if (nuevo_costo < dist[vecino]) {
                dist[vecino] = nuevo_costo;
                padre[vecino] = actual.destino;
                pq.push(Enlace{vecino, nuevo_costo, actual.destino});
            }
        }
    }

    Enrutador& enrutador_origen = enrutadores_.at(origen);
    enrutador_origen.limpiar_tabla();
    enrutador_origen.actualizar_ruta(Enlace{origen, 0, origen});

    for (const auto& [destino, costo_total] : dist) {
        if (destino == origen || costo_total == inf) {
            continue;
        }
        // Retrocedemos desde el destino hasta el primer salto vecino del origen
        std::uint32_t salto = destino;
        while (padre.at(salto) != origen) {
            salto = padre.at(salto);
        }
        enrutador_origen.actualizar_ruta(Enlace{destino, costo_total, salto});
    }
}

void Red::actualizar_todas_las_tablas() {
    for (const auto& [id, _] : enrutadores_) {
        calcular_tabla(id);
    }
}

const std::map<std::uint32_t, Enrutador>& Red::obtener_enrutadores() const {
    return enrutadores_;
}

bool Red::existe_enrutador(std::string_view nombre) const {
    if (!radix::es_nombre_valido(nombre)) {
        return false;
    }
    return enrutadores_.contains(radix::nombre_a_id(nombre));
}

bool Red::agregar_enrutador(std::string_view nombre, bool recalcular) {
    std::uint32_t id = radix::nombre_a_id(nombre);
    if (enrutadores_.contains(id)) {
        return false;
    }
    enrutadores_.emplace(id, Enrutador(id));
    if (recalcular) {
        actualizar_todas_las_tablas();
    }
    return true;
}

bool Red::eliminar_enrutador(std::string_view nombre) {
    std::uint32_t id = radix::nombre_a_id(nombre);
    if (!enrutadores_.contains(id)) {
        return false;
    }
    // Copiamos los vecinos para evitar invalidar iteradores al borrar
    auto vecinos = enrutadores_.at(id).obtener_vecinos();
    for (const auto& [id_vecino, _] : vecinos) {
        enrutadores_.at(id_vecino).eliminar_vecino(id);
    }
    enrutadores_.erase(id);
    actualizar_todas_las_tablas();
    return true;
}

bool Red::agregar_o_actualizar_enlace(std::string_view nombre_a, std::string_view nombre_b, int costo, bool recalcular) {
    std::uint32_t a = radix::nombre_a_id(nombre_a);
    std::uint32_t b = radix::nombre_a_id(nombre_b);
    if (!enrutadores_.contains(a) || !enrutadores_.contains(b) || a == b || costo <= 0) {
        return false;
    }
    enrutadores_.at(a).agregar_o_actualizar_vecino(b, costo);
    enrutadores_.at(b).agregar_o_actualizar_vecino(a, costo);
    if (recalcular) {
        actualizar_todas_las_tablas();
    }
    return true;
}

bool Red::eliminar_enlace(std::string_view nombre_a, std::string_view nombre_b) {
    std::uint32_t a = radix::nombre_a_id(nombre_a);
    std::uint32_t b = radix::nombre_a_id(nombre_b);
    if (!enrutadores_.contains(a) || !enrutadores_.contains(b)) {
        return false;
    }
    if (!enrutadores_.at(a).es_vecino_de(b)) {
        return false;
    }
    enrutadores_.at(a).eliminar_vecino(b);
    enrutadores_.at(b).eliminar_vecino(a);
    actualizar_todas_las_tablas();
    return true;
}

void Red::cargar_desde_archivo(const std::string &ruta_archivo) {
    std::ifstream archivo(ruta_archivo);
    if (!archivo.is_open()) {
        throw std::runtime_error("No se pudo abrir el archivo: " + ruta_archivo);
    }

    enrutadores_.clear();
    std::string linea;
    while (std::getline(archivo, linea)) {
        std::istringstream iss(linea);
        std::string tipo;
        if (!(iss >> tipo) || tipo[0] == '#') {
            continue;
        }
        if (tipo == "NODO") {
            std::string nombre;
            if (iss >> nombre) {
                agregar_enrutador(nombre, false);
            }
        } else if (tipo == "ENLACE") {
            std::string a;
            std::string b;
            int costo = 0;
            if (iss >> a >> b >> costo) {
                agregar_enrutador(a, false);
                agregar_enrutador(b, false);
                agregar_o_actualizar_enlace(a, b, costo, false);
            }
        }
    }
    actualizar_todas_las_tablas();
}

std::vector<std::string> Red::obtener_camino(std::string_view origen_str, std::string_view destino_str) const {
    std::uint32_t actual = radix::nombre_a_id(origen_str);
    std::uint32_t destino = radix::nombre_a_id(destino_str);
    std::vector<std::string> camino;

    if (!enrutadores_.contains(actual) || !enrutadores_.contains(destino)) {
        return camino;
    }
    if (!enrutadores_.at(actual).tiene_ruta_a(destino)) {
        return camino;
    }

    camino.push_back(radix::id_a_nombre(actual));
    while (actual != destino) {
        auto ruta = enrutadores_.at(actual).obtener_ruta_a(destino);
        if (!ruta.has_value()) {
            return {};
        }
        actual = ruta->siguiente_salto;
        camino.push_back(radix::id_a_nombre(actual));
    }
    return camino;
}

std::optional<int> Red::obtener_costo(std::string_view origen_str, std::string_view destino_str) const {
    std::uint32_t origen = radix::nombre_a_id(origen_str);
    std::uint32_t destino = radix::nombre_a_id(destino_str);
    if (!enrutadores_.contains(origen)) {
        return std::nullopt;
    }
    auto ruta = enrutadores_.at(origen).obtener_ruta_a(destino);
    if (!ruta.has_value()) {
        return std::nullopt;
    }
    return ruta->costo;
}

void Red::imprimir_tabla_enrutador(std::string_view nombre, std::ostream &os) const {
    std::uint32_t id = radix::nombre_a_id(nombre);
    if (!enrutadores_.contains(id)) {
        os << "Enrutador " << nombre << " no existe.\n";
        return;
    }
    const Enrutador& r = enrutadores_.at(id);
    os << "=== Tabla de enrutamiento de " << r.obtener_nombre()
       << " (ID: " << r.obtener_id() << ") ===\n";
    for (const auto& [_, enlace] : r.obtener_tabla_enrutamiento()) {
        os << "  " << enlace << '\n';
    }
}

void Red::imprimir_matriz_costos(std::ostream &os) const {
    os << std::setw(6) << "";
    for (const auto& [id, _] : enrutadores_) {
        os << std::setw(6) << radix::id_a_nombre(id);
    }
    os << '\n';

    for (const auto& [id_orig, enrutador] : enrutadores_) {
        os << std::setw(6) << radix::id_a_nombre(id_orig);
        for (const auto& [id_dest, _] : enrutadores_) {
            auto ruta = enrutador.obtener_ruta_a(id_dest);
            if (ruta.has_value()) {
                os << std::setw(6) << ruta->costo;
            } else {
                os << std::setw(6) << "INF";
            }
        }
        os << '\n';
    }
}
