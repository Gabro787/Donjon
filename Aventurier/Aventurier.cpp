#include "Aventurier.hpp"
#include "../Factory/CaseFactory.hpp"

#include <iostream>
#include <cstdlib>

Aventurier::Aventurier(int startX, int startY)
    : x(startX),
      y(startY),
      vie(100),
      tresors(0),
      casesVisitees(1) {

    // Début du chronomètre d'exploration.
    debutExploration = std::chrono::steady_clock::now();

    // La case d'entrée est déjà visitée.
    casesDejaVisitees.insert({x, y});
}

void Aventurier::deplacer(int nx, int ny) {

    // Mise à jour de la position du joueur.
    x = nx;
    y = ny;

    // On compte uniquement les nouvelles cases explorées.
    if (casesDejaVisitees.find({x, y}) == casesDejaVisitees.end()) {

        casesDejaVisitees.insert({x, y});

        casesVisitees++;
    }
}

void Aventurier::resoudreCase(Case* c, Donjon& d, int nx, int ny) {

    char type = c->afficher();

    // Gestion des trésors.
    if (type == '+') {

        std::cout << "Tresor ramasse !\n";

        tresors++;

        // Le trésor disparaît après récupération.
        d.setCase(nx, ny, CaseFactory::creerCase(TypeCase::PASSAGE));
    }

    // Gestion des pièges.
    else if (type == 'T') {

        std::cout << "Piege ! -10 PV\n";

        vie -= 10;
    }

    // Gestion des monstres.
    else if (type == 'M') {

        std::cout << "Monstre rencontre !\n";
        std::cout << "1: combattre | 2: fuir : ";

        int choix;
        std::cin >> choix;

        if (choix == 1) {

            std::cout << "Combat ! -20 PV\n";

            vie -= 20;

            // Le monstre disparaît après le combat.
            d.setCase(nx, ny, CaseFactory::creerCase(TypeCase::PASSAGE));
        }
        else {

            std::cout << "Fuite !\n";
        }
    }
}

bool Aventurier::estVivant() const {

    return vie > 0;
}

void Aventurier::afficherStatut() const {

    // Affichage des statistiques du joueur.
    std::cout << "Position : (" << x << ", " << y << ")\n";

    std::cout << "Vie : " << vie << "/100\n";

    std::cout << "Inventaire : "
              << tresors
              << " tresor(s)\n";

    std::cout << "Cases uniques visitees : "
              << casesVisitees
              << "\n";

    auto maintenant = std::chrono::steady_clock::now();

    auto duree = std::chrono::duration_cast<std::chrono::seconds>(
        maintenant - debutExploration
    );

    std::cout << "Temps d'exploration : "
              << duree.count()
              << " secondes\n";
}

void Aventurier::boucleDeJeu(Donjon& d) {

    // La partie continue tant que le joueur est vivant.
    while (estVivant()) {

        // Rafraîchissement de l'affichage.
        system("cls");

        d.afficher(x, y);

        afficherStatut();

        // Condition de victoire.
        if (x == d.getSortie().first &&
            y == d.getSortie().second) {

            std::cout << "Victoire !\n";

            break;
        }

        std::cout << "Commandes : "
                  << "z=haut "
                  << "s=bas "
                  << "q=gauche "
                  << "d=droite "
                  << "p=chemin optimal\n";

        std::cout << "Votre choix : ";

        char input;

        std::cin >> input;

        // Affichage du chemin BFS.
        if (input == 'p') {

            auto chemin = d.trouverChemin();

            d.afficherAvecChemin(chemin, x, y);

            std::cout << "Appuyez sur Entree pour continuer...";

            std::cin.ignore();
            std::cin.get();

            continue;
        }

        int nx = x;
        int ny = y;

        // Calcul de la nouvelle position.
        if (input == 'z') {
            nx--;
        }
        else if (input == 's') {
            nx++;
        }
        else if (input == 'q') {
            ny--;
        }
        else if (input == 'd') {
            ny++;
        }
        else {

            std::cout << "Commande invalide.\n";

            continue;
        }

        // Vérification des limites du donjon.
        if (nx < 0 || nx >= d.getHauteur() ||
            ny < 0 || ny >= d.getLargeur()) {

            std::cout << "Deplacement impossible.\n";

            continue;
        }

        // Le déplacement est autorisé uniquement
        // sur une case franchissable.
        if (d.getCase(nx, ny)->estFranchissable()) {

            deplacer(nx, ny);

            // Résolution des effets de la case atteinte.
            resoudreCase(
                d.getCase(nx, ny),
                d,
                nx,
                ny
            );
        }
        else {

            std::cout << "Mur !\n";
        }
    }

    // Fin de partie si les PV tombent à zéro.
    if (!estVivant()) {

        std::cout << "Game Over\n";
    }
}