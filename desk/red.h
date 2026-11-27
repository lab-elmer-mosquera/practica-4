#pragma once

#include <cstdint>
#include <fstream>
#include <functional>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <optional>
#include <queue>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>
#include "enlace.h"
#include "enrutador.h"
#include "radix.h"

class Red {
private:
    std::map<std::uint32_t, Enrutador> enrutadores_;

    // Ejecuta Dijkstra desde un enrutador origen y reconstruye su tabla_enrutamiento_
    void calcular_tabla(std::uint32_t origen);

public:
    void actualizar_todas_las_tablas();

    const std::map<std::uint32_t, Enrutador>& obtener_enrutadores() const;

    bool existe_enrutador(std::string_view nombre) const;

    bool agregar_enrutador(std::string_view nombre, bool recalcular = true);

    bool eliminar_enrutador(std::string_view nombre);

    bool agregar_o_actualizar_enlace(
        std::string_view nombre_a,
        std::string_view nombre_b,
        int costo,
        bool recalcular = true
        );

    bool eliminar_enlace(std::string_view nombre_a, std::string_view nombre_b);

    // Formato de archivo:
    //   NODO A
    //   ENLACE A B 4
    //   # Comentarios y lineas vacias son ignorados
    void cargar_desde_archivo(const std::string& ruta_archivo);

    // Reconstruye el camino salto a salto consultando tabla_enrutamiento_
    std::vector<std::string> obtener_camino(
        std::string_view origen_str,
        std::string_view destino_str
        ) const;

    std::optional<int> obtener_costo(
        std::string_view origen_str,
        std::string_view destino_str
        ) const;

    void imprimir_tabla_enrutador(std::string_view nombre, std::ostream& os = std::cout) const;

    void imprimir_matriz_costos(std::ostream& os = std::cout) const;
};