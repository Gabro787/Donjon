#ifndef AVENTURIER_HPP
#define AVENTURIER_HPP

#include "../Case/Case.hpp"
#include "../Donjon/Donjon.hpp"

class Aventurier {
private:
    int x, y;
    int vie;
    int tresors;

public:
    Aventurier(int startX, int startY);

    void deplacer(int nx, int ny);
    void resoudreCase(Case* c, Donjon& d, int nx, int ny);

    bool estVivant() const;
    void afficherStatut() const;

    void boucleDeJeu(Donjon& d);
};

#endif