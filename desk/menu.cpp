#include "menu.h"

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <iostream>
#include <limits>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>
#include "radix.h"

namespace menu {

namespace {

std::string a_mayusculas(std::string texto) {
    for (char& c : texto) {
        c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    }
    return texto;
}

void limpiar_entrada() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

std::string leer_nombre_nodo(const std::string& mensaje) {
    std::string nombre;
    while (true) {
        std::cout << mensaje;
        std::getline(std::cin, nombre);
        nombre = a_mayusculas(nombre);
        if (radix::es_nombre_valido(nombre)) {
            return nombre;
        }
        std::cout << "Nombre invalido. Usa entre 1 y 6 letras (A-Z).\n";
    }
}

std::vector<std::string> listar_enrutadores(const Red& red) {
    const auto& mapa = red.obtener_enrutadores();
    std::vector<std::string> nombres;
    nombres.reserve(mapa.size());
    for (const auto& [id, _] : mapa) {
        nombres.push_back(radix::id_a_nombre(id));
    }
    return nombres;
}

std::string generar_nombre_automatico(const Red& red) {
    const auto& mapa = red.obtener_enrutadores();
    std::uint32_t candidato = 1;
    while (mapa.contains(candidato)) {
        if (candidato >= radix::max_id_valido) {
            throw std::overflow_error("No hay mas identificadores disponibles en radix.");
        }
        ++candidato;
    }
    return radix::id_a_nombre(candidato);
}

void imprimir_enrutadores(const Red& red) {
    const auto& mapa = red.obtener_enrutadores();
    if (mapa.empty()) {
        std::cout << "  (No hay enrutadores registrados en la red)\n";
        return;
    }
    std::cout << "=== Enrutadores activos (" << mapa.size() << ") ===\n";
    for (const auto& [id, r] : mapa) {
        std::cout << "  [" << radix::id_a_nombre(id) << "] (ID: " << id
                  << ") -> vecinos directos: " << r.obtener_vecinos().size() << '\n';
    }
}

void imprimir_enlaces(const Red& red) {
    const auto& mapa = red.obtener_enrutadores();
    bool hay_enlaces = false;
    std::cout << "=== Enlaces fisicos activos (bidireccionales) ===\n";
    for (const auto& [id_a, enrutador] : mapa) {
        for (const auto& [id_b, costo] : enrutador.obtener_vecinos()) {
            if (id_a < id_b) {
                hay_enlaces = true;
                std::cout << "  " << radix::id_a_nombre(id_a)
                          << " <---> " << radix::id_a_nombre(id_b)
                          << " | Costo: " << costo << '\n';
            }
        }
    }
    if (!hay_enlaces) {
        std::cout << "  (No hay enlaces activos)\n";
    }
}

// Permite escoger un nodo existente por indice numerico o escribiendo su nombre
std::optional<std::string> seleccionar_nodo(const Red& red, const std::string& etiqueta) {
    auto nodos = listar_enrutadores(red);
    if (nodos.empty()) {
        std::cout << "No hay nodos disponibles en la red.\n";
        return std::nullopt;
    }

    std::cout << "\nNodos disponibles:\n";
    for (std::size_t i = 0; i < nodos.size(); ++i) {
        std::cout << "  " << (i + 1) << ". " << nodos[i]
                  << " (ID: " << radix::nombre_a_id(nodos[i]) << ")\n";
    }

    while (true) {
        std::cout << etiqueta << " (numero de lista o nombre, 0 para cancelar): ";
        std::string entrada;
        std::getline(std::cin, entrada);
        if (entrada == "0") {
            return std::nullopt;
        }

        bool es_numero = !entrada.empty() &&
                         std::all_of(entrada.begin(), entrada.end(), [](unsigned char c) {
                             return std::isdigit(c);
                         });

        if (es_numero) {
            std::size_t idx = static_cast<std::size_t>(std::stoul(entrada));
            if (idx >= 1 && idx <= nodos.size()) {
                return nodos[idx - 1];
            }
            std::cout << "Indice fuera de rango.\n";
            continue;
        }

        std::string nombre = a_mayusculas(entrada);
        if (red.existe_enrutador(nombre)) {
            return nombre;
        }
        std::cout << "Nodo no encontrado. Selecciona un numero de la lista o un nombre valido.\n";
    }
}

} // namespace

int leer_entero(const std::string& mensaje) {
    int valor = 0;
    while (true) {
        std::cout << mensaje;
        if (std::cin >> valor) {
            limpiar_entrada();
            return valor;
        }
        std::cout << "Entrada invalida. Ingresa un numero entero.\n";
        limpiar_entrada();
    }
}

void mostrar_principal() {
    std::cout << "\n========================================\n"
              << "   SIMULADOR DE RED DE ENRUTADORES\n"
              << "========================================\n"
              << "1. Enviar paquete\n"
              << "2. CRUD Nodo (Enrutadores)\n"
              << "3. CRUD Enlace\n"
              << "4. Cargar topologia desde archivo\n"
              << "5. Mostrar matriz de costos minimos\n"
              << "0. Salir\n";
}

void flujo_enviar_paquete(const Red& red) {
    if (red.obtener_enrutadores().size() < 2) {
        std::cout << "\nSe necesitan al menos 2 enrutadores para enviar un paquete.\n";
        return;
    }

    std::cout << "\n--- ENVIAR PAQUETE ---\n";
    auto origen = seleccionar_nodo(red, "Nodo ORIGEN");
    if (!origen.has_value()) return;

    auto destino = seleccionar_nodo(red, "Nodo DESTINO");
    if (!destino.has_value()) return;

    std::cout << "Contenido/mensaje del paquete: ";
    std::string payload;
    std::getline(std::cin, payload);

    auto camino = red.obtener_camino(*origen, *destino);
    auto costo = red.obtener_costo(*origen, *destino);

    if (camino.empty() || !costo.has_value()) {
        std::cout << "\n[SIN RUTA] No existe camino entre " << *origen << " y " << *destino << ".\n";
        return;
    }

    std::cout << "\n--- Traza de enrutamiento salto a salto ---\n";
    std::cout << "Paquete: \"" << payload << "\" | Origen: " << *origen
              << " -> Destino: " << *destino << "\n\n";

    for (std::size_t i = 0; i + 1 < camino.size(); ++i) {
        auto costo_tramo = red.obtener_costo(camino[i], camino[i + 1]);
        std::cout << "  Salto " << (i + 1) << ": Enrutador " << camino[i]
                  << " consulta tabla[" << *destino << "] -> siguiente_salto = "
                  << camino[i + 1] << " (costo tramo: " << costo_tramo.value_or(0) << ")\n";
    }

    std::cout << "\nRuta completa: ";
    for (std::size_t i = 0; i < camino.size(); ++i) {
        std::cout << camino[i] << (i + 1 < camino.size() ? " -> " : "");
    }
    std::cout << "\nCosto total acumulado: " << *costo << '\n';
}

void menu_crud_nodo(Red& red) {
    while (true) {
        std::cout << "\n--- CRUD DE NODOS (ENRUTADORES) ---\n"
                  << "1. Listar enrutadores\n"
                  << "2. Agregar nodo (asignar nombre manual)\n"
                  << "3. Agregar nodo (nombre automatico radix)\n"
                  << "4. Consultar tabla de enrutamiento de un nodo\n"
                  << "5. Eliminar nodo\n"
                  << "0. Volver al menu principal\n";

        int op = leer_entero("Opcion: ");
        if (op == 0) break;

        switch (op) {
        case 1:
            imprimir_enrutadores(red);
            break;
        case 2: {
            std::string nombre = leer_nombre_nodo("Nombre del nuevo enrutador (A-Z): ");
            if (red.agregar_enrutador(nombre)) {
                std::cout << "Enrutador " << nombre << " (ID: "
                          << radix::nombre_a_id(nombre) << ") agregado.\n";
            } else {
                std::cout << "El enrutador " << nombre << " ya existe.\n";
            }
            break;
        }
        case 3: {
            try {
                std::string asignado = generar_nombre_automatico(red);
                red.agregar_enrutador(asignado);
                std::cout << "Enrutador creado automaticamente: " << asignado
                          << " (ID: " << radix::nombre_a_id(asignado) << ").\n";
            } catch (const std::exception& e) {
                std::cout << "Error: " << e.what() << '\n';
            }
            break;
        }
        case 4: {
            auto nodo = seleccionar_nodo(red, "Seleccione nodo a consultar");
            if (nodo.has_value()) {
                red.imprimir_tabla_enrutador(*nodo);
            }
            break;
        }
        case 5: {
            auto nodo = seleccionar_nodo(red, "Seleccione nodo a eliminar");
            if (nodo.has_value()) {
                if (red.eliminar_enrutador(*nodo)) {
                    std::cout << "Enrutador " << *nodo << " eliminado y tablas actualizadas.\n";
                }
            }
            break;
        }
        default:
            std::cout << "Opcion invalida.\n";
            break;
        }
    }
}

void menu_crud_enlace(Red& red) {
    while (true) {
        std::cout << "\n--- CRUD DE ENLACES ---\n";
        imprimir_enlaces(red);
        std::cout << "\n1. Crear o actualizar enlace entre 2 nodos\n"
                  << "2. Eliminar enlace entre 2 nodos\n"
                  << "3. Ver matriz completa de costos minimos\n"
                  << "0. Volver al menu principal\n";

        int op = leer_entero("Opcion: ");
        if (op == 0) break;

        switch (op) {
        case 1: {
            if (red.obtener_enrutadores().size() < 2) {
                std::cout << "Debes tener al menos 2 nodos en la red.\n";
                break;
            }
            auto nodo_a = seleccionar_nodo(red, "Seleccione PRIMER nodo");
            if (!nodo_a.has_value()) break;

            auto nodo_b = seleccionar_nodo(red, "Seleccione SEGUNDO nodo");
            if (!nodo_b.has_value()) break;

            if (*nodo_a == *nodo_b) {
                std::cout << "Un enlace no puede conectar un nodo consigo mismo.\n";
                break;
            }

            int costo = leer_entero("Costo del enlace (entero > 0): ");
            if (red.agregar_o_actualizar_enlace(*nodo_a, *nodo_b, costo)) {
                std::cout << "Enlace " << *nodo_a << " <---> " << *nodo_b
                          << " guardado con costo " << costo << ".\n";
            } else {
                std::cout << "No se pudo crear/actualizar el enlace (verifica costo > 0).\n";
            }
            break;
        }
        case 2: {
            if (red.obtener_enrutadores().size() < 2) {
                std::cout << "No hay suficientes nodos.\n";
                break;
            }
            auto nodo_a = seleccionar_nodo(red, "Seleccione PRIMER nodo del enlace");
            if (!nodo_a.has_value()) break;

            auto nodo_b = seleccionar_nodo(red, "Seleccione SEGUNDO nodo del enlace");
            if (!nodo_b.has_value()) break;

            if (red.eliminar_enlace(*nodo_a, *nodo_b)) {
                std::cout << "Enlace " << *nodo_a << " <---> " << *nodo_b
                          << " eliminado y tablas recalculadas.\n";
            } else {
                std::cout << "No existe un enlace directo entre "
                          << *nodo_a << " y " << *nodo_b << ".\n";
            }
            break;
        }
        case 3:
            std::cout << "\n--- Matriz de costos minimos ---\n";
            red.imprimir_matriz_costos();
            break;
        default:
            std::cout << "Opcion invalida.\n";
            break;
        }
    }
}

} // namespace menu