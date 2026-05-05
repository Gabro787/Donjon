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

    Case* getCase(int x, int y);
    void setCase(int x, int y, Case* c);

    std::pair<int,int> getEntree() const;
    std::pair<int,int> getSortie() const;

    bool estDansBornes(int x, int y) const;

    void afficher(int joueurX, int joueurY) const;

    

    void afficherAvecChemin(const std::vector<std::pair<int,int>>& chemin,
                            int joueurX, int joueurY) const;

    int getLargeur() const;
    int getHauteur() const;


    // pathfinding (plus tard)
    std::vector<std::pair<int,int>> trouverChemin();
};

#endif