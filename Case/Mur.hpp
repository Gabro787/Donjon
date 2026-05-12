#ifndef MUR_HPP
#define MUR_HPP

#include "Case.hpp"

// Représente une case mur du donjon.
// Les murs bloquent les déplacements et le pathfinding.
class Mur : public Case {
public:

    // Caractère affiché dans le donjon ASCII.
    char afficher() const override {
        return '#';
    }

    // Un mur ne peut pas être traversé.
    bool estFranchissable() const override {
        return false;
    }
};

#endif