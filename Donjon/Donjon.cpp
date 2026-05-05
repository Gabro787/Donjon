#include "../Donjon/Donjon.hpp"
#include <iostream>

#include "../Factory/CaseFactory.hpp"

#include <algorithm> // shuffle
#include <random>
#include <ctime>
#include <vector>
#include <utility>

Donjon::Donjon(int l, int h) : largeur(l), hauteur(h) {
    grille.resize(hauteur, std::vector<Case*>(largeur, nullptr));

    // Remplissage initial avec des murs via la factory
    for (int i = 0; i < hauteur; ++i) {
        for (int j = 0; j < largeur; ++j) {
            grille[i][j] = CaseFactory::creerCase(TypeCase::MUR);
        }
    }
}

Donjon::~Donjon() {
    for (auto& ligne : grille) {
        for (auto& c : ligne) {
            delete c;
        }
    }
}

void Donjon::afficher(int joueurX, int joueurY) const {

    // bord haut
    std::cout << "+";
    for (int j = 0; j < largeur; ++j) std::cout << "-";
    std::cout << "+\n";

    for (int i = 0; i < hauteur; ++i) {
        std::cout << "|";

        for (int j = 0; j < largeur; ++j) {

            if (i == joueurX && j == joueurY) {
                std::cout << "@";
            }
            else if (i == entree.first && j == entree.second) {
                std::cout << "E";
            }
            else if (i == sortie.first && j == sortie.second) {
                std::cout << "S";
            }
            else {
                std::cout << grille[i][j]->afficher();
            }
        }

        std::cout << "|\n";
    }

    // bord bas
    std::cout << "+";
    for (int j = 0; j < largeur; ++j) std::cout << "-";
    std::cout << "+\n";
}

void Donjon::initialiserGrille() {
    for (int i = 0; i < hauteur; ++i) {
        for (int j = 0; j < largeur; ++j) {
            delete grille[i][j];
            grille[i][j] = CaseFactory::creerCase(TypeCase::MUR);
        }
    }
}



void Donjon::generer() {
    initialiserGrille();

    std::vector<std::vector<bool>> visite(hauteur, std::vector<bool>(largeur, false));
    genererLabyrinthe(1, 1, visite);

    placerElements();

    // 🔥 ENTRÉE (APRÈS placement)
    entree = {0, 1};

    delete grille[0][1];
    grille[0][1] = CaseFactory::creerCase(TypeCase::PASSAGE);

    delete grille[1][1];
    grille[1][1] = CaseFactory::creerCase(TypeCase::PASSAGE);

    // 🔥 SORTIE (APRÈS placement)
    sortie = {hauteur-1, largeur-2};

    delete grille[hauteur-1][largeur-2];
    grille[hauteur-1][largeur-2] = CaseFactory::creerCase(TypeCase::PASSAGE);

    delete grille[hauteur-2][largeur-2];
    grille[hauteur-2][largeur-2] = CaseFactory::creerCase(TypeCase::PASSAGE);
}


void Donjon::genererLabyrinthe(int x, int y, std::vector<std::vector<bool>>& visite) {
    visite[x][y] = true;

    // directions : haut, bas, gauche, droite (saut de 2)
    std::vector<std::pair<int,int>> directions = {
        {-2, 0}, {2, 0}, {0, -2}, {0, 2}
    };

    // random
    static std::mt19937 gen(time(0));
    std::shuffle(directions.begin(), directions.end(), gen);

    for (auto [dx, dy] : directions) {
        int nx = x + dx;
        int ny = y + dy;

        if (estDansBornes(nx, ny) && !visite[nx][ny]) {
            // casser le mur entre les deux
            int murX = x + dx/2;
            int murY = y + dy/2;

            delete grille[murX][murY];
            grille[murX][murY] = CaseFactory::creerCase(TypeCase::PASSAGE);

            delete grille[nx][ny];
            grille[nx][ny] = CaseFactory::creerCase(TypeCase::PASSAGE);

            genererLabyrinthe(nx, ny, visite);
        }
    }
}

bool Donjon::estDansBornes(int x, int y) const {
    return x > 0 && x < hauteur-1 && y > 0 && y < largeur-1;
}

void Donjon::placerElements() {
    static std::mt19937 gen(time(0));
    std::uniform_int_distribution<> dist(0, 99);

    for (int i = 0; i < hauteur; ++i) {
        for (int j = 0; j < largeur; ++j) {
            if ((i == 1 && j == 1) || (i == hauteur-2 && j == largeur-2))
                continue;
            if (grille[i][j]->afficher() == ' ') { // passage
                int r = dist(gen);

                delete grille[i][j];

                if (r < 5)
                    grille[i][j] = CaseFactory::creerCase(TypeCase::TRESOR);
                else if (r < 10)
                    grille[i][j] = CaseFactory::creerCase(TypeCase::MONSTRE);
                else if (r < 13)
                    grille[i][j] = CaseFactory::creerCase(TypeCase::PIEGE);
                else
                    grille[i][j] = CaseFactory::creerCase(TypeCase::PASSAGE);
            }
        }
    }
}



Case* Donjon::getCase(int x, int y) {
    return grille[x][y];
}

void Donjon::setCase(int x, int y, Case* c) {
    grille[x][y] = c;
}

std::pair<int,int> Donjon::getEntree() const {
    return entree;
}

std::pair<int,int> Donjon::getSortie() const {
    return sortie;
}



#include <queue>


#include <queue>

std::vector<std::pair<int,int>> Donjon::trouverChemin() {

    std::queue<std::pair<int,int>> file;

    std::vector<std::vector<bool>> visite(
        hauteur, std::vector<bool>(largeur, false));

    std::vector<std::vector<std::pair<int,int>>> parent(
        hauteur, std::vector<std::pair<int,int>>(largeur, {-1, -1}));

    auto depart = entree;
    auto arrivee = sortie;

    file.push(depart);
    visite[depart.first][depart.second] = true;

    // BFS
    while (!file.empty()) {

        auto courant = file.front();
        file.pop();

        if (courant == arrivee) {
            break;
        }

        int x = courant.first;
        int y = courant.second;

        std::vector<std::pair<int,int>> directions = {
            {-1,0}, {1,0}, {0,-1}, {0,1}
        };

        for (auto [dx, dy] : directions) {

            int nx = x + dx;
            int ny = y + dy;

            if (nx >= 0 && nx < hauteur &&
                ny >= 0 && ny < largeur &&
                !visite[nx][ny] &&
                grille[nx][ny]->estFranchissable()) {

                visite[nx][ny] = true;
                parent[nx][ny] = courant;
                file.push({nx, ny});
            }
        }
    }

    // 🔹 reconstruction du chemin
    std::vector<std::pair<int,int>> chemin;

    if (!visite[arrivee.first][arrivee.second]) {
        return chemin; // vide
    }

    std::pair<int,int> courant = arrivee;

    while (courant != depart) {
        chemin.insert(chemin.begin(), courant);
        courant = parent[courant.first][courant.second];
    }

    chemin.insert(chemin.begin(), depart);

    return chemin;
}


void Donjon::afficherAvecChemin(
    const std::vector<std::pair<int,int>>& chemin,
    int joueurX, int joueurY) const {

    std::cout << "+";
    for (int j = 0; j < largeur; ++j) std::cout << "-";
    std::cout << "+\n";

    for (int i = 0; i < hauteur; ++i) {
        std::cout << "|";

        for (int j = 0; j < largeur; ++j) {

            bool surChemin = false;
            for (auto [cx, cy] : chemin) {
                if (cx == i && cy == j) {
                    surChemin = true;
                    break;
                }
            }

            if (i == joueurX && j == joueurY)
                std::cout << "@";
            else if (i == entree.first && j == entree.second)
                std::cout << "E";
            else if (i == sortie.first && j == sortie.second)
                std::cout << "S";
            else if (surChemin)
                std::cout << ".";
            else
                std::cout << grille[i][j]->afficher();
        }

        std::cout << "|\n";
    }

    std::cout << "+";
    for (int j = 0; j < largeur; ++j) std::cout << "-";
    std::cout << "+\n";

    std::cout << "Distance : " << chemin.size() - 1 << "\n";
}