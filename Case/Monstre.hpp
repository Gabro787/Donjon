#ifndef MONSTRE_HPP
#define MONSTRE_HPP

#include "Case.hpp"

// Représente une case contenant un monstre.
// Le joueur peut entrer sur cette case pour déclencher une interaction.
class Monstre : public Case {
public:

    // Symbole affiché dans le donjon.
    char afficher() const override {
        return 'M';
    }

    // La case est franchissable afin de permettre le combat ou la fuite.
    bool estFranchissable() const override {
        return true;
    }
};

#endif