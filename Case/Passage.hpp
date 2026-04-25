#ifndef PASSAGE_HPP
#define PASSAGE_HPP

#include "Case.hpp"

class Passage : public Case {
public:
    char afficher() const override {
        return ' ';
    }

    bool estFranchissable() const override {
        return true;
    }
};

#endif