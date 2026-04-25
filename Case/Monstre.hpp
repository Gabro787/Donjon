#ifndef MONSTRE_HPP
#define MONSTRE_HPP

#include "Case.hpp"

class Monstre : public Case {
public:
    char afficher() const override {
        return 'M';
    }

    bool estFranchissable() const override {
        return true;
    }
};

#endif