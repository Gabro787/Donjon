#ifndef PASSAGE_HPP
#define PASSAGE_HPP

#include "Case.hpp"

// Représente une case vide du labyrinthe.
// Les passages constituent les chemins empruntables par le joueur.
class Passage : public Case {
public:

    // Affichage d'un espace vide dans le donjon ASCII.
    char afficher() const override {
        return ' ';
    }

    // Les passages peuvent être traversés.
    bool estFranchissable() const override {
        return true;
    }
};

#endif