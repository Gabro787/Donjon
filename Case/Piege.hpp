#ifndef PIEGE_HPP
#define PIEGE_HPP

#include "Case.hpp"

// Représente une case piège.
// Lorsqu'un joueur entre sur cette case, il subit des dégâts.
class Piege : public Case {
public:

    // Symbole affiché dans le donjon.
    char afficher() const override {
        return 'T';
    }

    // Le joueur peut traverser cette case,
    // mais un effet négatif sera appliqué.
    bool estFranchissable() const override {
        return true;
    }
};

#endif