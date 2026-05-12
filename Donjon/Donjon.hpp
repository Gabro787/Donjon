#ifndef DONJON_HPP
#define DONJON_HPP

#include <vector>
#include <utility>
#include "../Case/Case.hpp"
#include <string>

class Donjon {
private:
    // Grille 2D contenant les cases du donjon.
    std::vector<std::vector<Case*>> grille;

    // Dimensions du donjon.
    int largeur;
    int hauteur;

    // Positions de l'entrée et de la sortie.
    std::pair<int,int> entree;
    std::pair<int,int> sortie;

public:
    Donjon(int l, int h);
    ~Donjon();

    // Génération du donjon.
    void generer();
    void initialiserGrille();
    void genererLabyrinthe(int x, int y, std::vector<std::vector<bool>>& visite);
    void placerElements();

    // Affichage du donjon.
    void afficher() const;
    void afficher(int joueurX, int joueurY) const;
    void afficherAvecChemin(const std::vector<std::pair<int,int>>& chemin,
                            int joueurX, int joueurY) const;

    // Accès et modification des cases.
    Case* getCase(int x, int y);
    void setCase(int x, int y, Case* c);

    // Accesseurs utiles pour le joueur et les algorithmes.
    std::pair<int,int> getEntree() const;
    std::pair<int,int> getSortie() const;
    int getLargeur() const;
    int getHauteur() const;

    bool estDansBornes(int x, int y) const;

    // Recherche du plus court chemin entre l'entrée et la sortie avec BFS.
    std::vector<std::pair<int,int>> trouverChemin();

    // Bonus

    void sauvegarder(const std::string& nomFichier) const;
};

#endif