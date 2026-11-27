#pragma once

#include <string>
#include "red.h"

namespace menu {

    int leer_entero(const std::string& mensaje);
    void mostrar_principal();
    void flujo_enviar_paquete(const Red& red);
    void menu_crud_nodo(Red& red);
    void menu_crud_enlace(Red& red);

}