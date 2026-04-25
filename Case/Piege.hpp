#ifndef PIEGE_HPP
#define PIEGE_HPP

#include "Case.hpp"

class Piege : public Case {
public:
    char afficher() const override {
        return 'T';
    }

    bool estFranchissable() const override {
        return true;
    }
};

#endif