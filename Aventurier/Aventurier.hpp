#ifndef AVENTURIER_HPP
#define AVENTURIER_HPP

#include "../Case/Case.hpp"
#include "../Donjon/Donjon.hpp"

#include <set>
#include <chrono>

// Représente le joueur qui explore le donjon.
class Aventurier {
private:
    // Position actuelle dans le donjon.
    int x, y;

    // Points de vie du joueur.
    int vie;

    // Nombre de trésors récupérés.
    int tresors;

    // Nombre de cases uniques visitées.
    int casesVisitees;

    // Ensemble des positions déjà explorées.
    std::set<std::pair<int,int>> casesDejaVisitees;

    // Instant de début de partie.
    std::chrono::time_point<std::chrono::steady_clock> debutExploration;

public:
    Aventurier(int startX, int startY);

    // Met à jour la position du joueur.
    void deplacer(int nx, int ny);

    // Applique les effets de la case atteinte.
    void resoudreCase(Case* c, Donjon& d, int nx, int ny);

    bool estVivant() const;

    // Affiche les statistiques du joueur.
    void afficherStatut() const;

    // Boucle principale du jeu.
    void boucleDeJeu(Donjon& d);
};

#endif