#include <iostream>
#include "Donjon/Donjon.hpp"

int main() {
    Donjon d(21, 21); // IMPORTANT : taille impaire

    d.generer();
    d.afficher();

    return 0;
}