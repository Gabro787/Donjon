#ifndef MUR_HPP
#define MUR_HPP

#include "Case.hpp"

class Mur : public Case {
public:
    char afficher() const override {
        return '#';
    }

    bool estFranchissable() const override {
        return false;
    }
};

#endif