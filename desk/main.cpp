#include <exception>
#include <iostream>
#include <string>
#include "red.h"
#include "menu.h"

int main() {
    Red red;

    const std::string RUTA_TOPOLOGIA = RUTA_INOUT "topologia.txt";

    try {
        red.cargar_desde_archivo(RUTA_TOPOLOGIA);
        std::cout << "Topologia inicial cargada desde 'topologia.txt'.\n";
    } catch (const std::exception&) {
        std::cout << "Iniciando con red vacia (puedes cargar un archivo desde el menu).\n";
    }

    while (true) {
        menu::mostrar_principal();
        int opcion = menu::leer_entero("Seleccione una opcion: ");
        if (opcion == 0) {
            std::cout << "Saliendo del simulador...\n";
            break;
        }

        switch (opcion) {
        case 1:
            menu::flujo_enviar_paquete(red);
            break;
        case 2:
            menu::menu_crud_nodo(red);
            break;
        case 3:
            menu::menu_crud_enlace(red);
            break;
        case 4: {
            std::cout << "Ruta del archivo de topologia: ";
            std::string ruta;
            std::getline(std::cin, ruta);
            try {
                red.cargar_desde_archivo(ruta);
                std::cout << "Topologia cargada correctamente.\n";
            } catch (const std::exception& e) {
                std::cout << "Error: " << e.what() << '\n';
            }
            break;
        }
        case 5:
            std::cout << "\n--- Matriz de costos minimos ---\n";
            red.imprimir_matriz_costos();
            break;
        default:
            std::cout << "Opcion invalida.\n";
            break;
        }
    }

    return 0;
}