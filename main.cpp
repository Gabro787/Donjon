#include "Donjon/Donjon.hpp"
#include "Aventurier/Aventurier.hpp"

int main() {
    // Création et génération d'un donjon de taille impaire.
    Donjon d(21, 21);
    d.generer();

    // Sauvegarde du donjon généré (bonus).
    d.sauvegarder("donjon.txt");

    // L'aventurier commence à l'entrée du donjon.
    auto [x, y] = d.getEntree();

    Aventurier a(x, y);
    a.boucleDeJeu(d);

    return 0;
}