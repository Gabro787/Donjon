#ifndef TRESOR_HPP
#define TRESOR_HPP

#include "Case.hpp"

// Représente une case contenant un trésor.
// Le joueur peut ramasser le trésor en entrant sur cette case.
class Tresor : public Case {
public:

    // Symbole affiché dans le donjon ASCII.
    char afficher() const override {
        return '+';
    }

    // La case peut être traversée par le joueur.
    bool estFranchissable() const override {
        return true;
    }
};

#endif