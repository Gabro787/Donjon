#include "Donjon/Donjon.hpp"
#include "Aventurier/Aventurier.hpp"

int main() {
    Donjon d(21, 21);
    d.generer();

    auto [x, y] = d.getEntree();

    Aventurier a(x, y);
    a.boucleDeJeu(d);

    return 0;
}


