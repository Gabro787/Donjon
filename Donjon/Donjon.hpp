#ifndef DONJON_HPP
#define DONJON_HPP

#include <vector>
#include <utility>
#include "../Case/Case.hpp"

class Donjon {
private:
    std::vector<std::vector<Case*>> grille;
    int largeur;
    int hauteur;
    std::pair<int,int> entree;
    std::pair<int,int> sortie;
public:
    Donjon(int l, int h);
    ~Donjon();

    void afficher() const;

    // génération
    void generer();
    void initialiserGrille();
    void genererLabyrinthe(int x, int y, std::vector<std::vector<bool>>& visite);
    void placerElements();

    bool estDansBornes(int x, int y) const;

    // pathfinding (plus tard)
    std::vector<std::pair<int,int>> trouverChemin();
};

#endif