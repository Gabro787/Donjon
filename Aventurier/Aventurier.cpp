#include "Aventurier.hpp"
#include "../Factory/CaseFactory.hpp"
#include "../Donjon/Donjon.hpp"
#include <iostream>

Aventurier::Aventurier(int startX, int startY)
    : x(startX), y(startY), vie(100), tresors(0) {}


void Aventurier::deplacer(int nx, int ny) {
    x = nx;
    y = ny;
}

void Aventurier::resoudreCase(Case* c, Donjon& d, int nx, int ny) {

    char type = c->afficher();

    if (type == '+') {
        std::cout << "💰 Tresor ramasse !\n";
        tresors++;

        delete c;
        d.setCase(nx, ny, CaseFactory::creerCase(TypeCase::PASSAGE));
    }

    else if (type == 'T') {
        std::cout << "⚠ Piege ! -10 PV\n";
        vie -= 10;
    }

    else if (type == 'M') {
        std::cout << "👹 Monstre rencontre !\n";
        std::cout << "1: combattre | 2: fuir : ";

        int choix;
        std::cin >> choix;

        if (choix == 1) {
            std::cout << "Combat ! -20 PV\n";
            vie -= 20;

            delete c;
            d.setCase(nx, ny, CaseFactory::creerCase(TypeCase::PASSAGE));
        } else {
            std::cout << "Fuite !\n";
        }
    }
}


bool Aventurier::estVivant() const {
    return vie > 0;
}

void Aventurier::afficherStatut() const {
    std::cout << "Position : (" << x << ", " << y << ")\n";
    std::cout << "Vie : " << vie << "\n";
    std::cout << "Tresors : " << tresors << "\n";
}



void Aventurier::boucleDeJeu(Donjon& d) {

    while (estVivant()) {

        system("cls"); // Windows (ou "clear" sur Linux)

        d.afficher(x, y);
        afficherStatut();

        // victoire
        if (x == d.getSortie().first && y == d.getSortie().second) {
            std::cout << "🎉 Victoire !\n";
            break;
        }

        std::cout << "z:haut s:bas q:gauche d:droite : ";
        char input;
        std::cin >> input;

        int nx = x;
        int ny = y;

        if (input == 'p') {
        auto chemin = d.trouverChemin();
        d.afficherAvecChemin(chemin, x, y);

        std::cout << "Appuie sur une touche pour continuer...";
        std::cin.ignore();
        std::cin.get();
        continue;
        }

        if (input == 'z') nx--;
        else if (input == 's') nx++;
        else if (input == 'q') ny--;
        else if (input == 'd') ny++;
        

        // vérification mur
        if (d.getCase(nx, ny)->estFranchissable()) {

            deplacer(nx, ny);
            resoudreCase(d.getCase(nx, ny), d, nx, ny);

        } else {
            std::cout << "Mur !\n";
        }
    }

    if (!estVivant()) {
        std::cout << "💀 Game Over\n";
    }
}