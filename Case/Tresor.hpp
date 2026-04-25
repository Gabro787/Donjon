#ifndef TRESOR_HPP
#define TRESOR_HPP

#include "Case.hpp"

class Tresor : public Case {
public:
    char afficher() const override {
        return '+';
    }

    bool estFranchissable() const override {
        return true;
    }
};

#endif