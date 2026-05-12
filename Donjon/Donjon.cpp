#include "Donjon.hpp"

#include "../Factory/CaseFactory.hpp"

#include <iostream>
#include <algorithm>
#include <random>
#include <ctime>
#include <queue>
#include <vector>
#include <utility>
#include <fstream>

Donjon::Donjon(int l, int h) : largeur(l), hauteur(h) {
    grille.resize(hauteur, std::vector<Case*>(largeur, nullptr));

    // La grille est d'abord remplie uniquement avec des murs.
    for (int i = 0; i < hauteur; ++i) {
        for (int j = 0; j < largeur; ++j) {
            grille[i][j] = CaseFactory::creerCase(TypeCase::MUR);
        }
    }
}

Donjon::~Donjon() {
    // Libération de toutes les cases créées dynamiquement.
    for (auto& ligne : grille) {
        for (auto& c : ligne) {
            delete c;
        }
    }
}

void Donjon::initialiserGrille() {
    // Réinitialise toute la grille avec des murs avant une génération.
    for (int i = 0; i < hauteur; ++i) {
        for (int j = 0; j < largeur; ++j) {
            delete grille[i][j];
            grille[i][j] = CaseFactory::creerCase(TypeCase::MUR);
        }
    }
}

void Donjon::generer() {
    initialiserGrille();

    // Tableau indiquant les cases déjà visitées par l'algorithme de génération.
    std::vector<std::vector<bool>> visite(
        hauteur, std::vector<bool>(largeur, false)
    );

    genererLabyrinthe(1, 1, visite);

    placerElements();

    // L'entrée et la sortie sont placées après les éléments
    // pour éviter qu'elles soient remplacées par un trésor, un monstre ou un piège.
    entree = {0, 1};
    setCase(0, 1, CaseFactory::creerCase(TypeCase::PASSAGE));
    setCase(1, 1, CaseFactory::creerCase(TypeCase::PASSAGE));

    sortie = {hauteur - 1, largeur - 2};
    setCase(hauteur - 1, largeur - 2, CaseFactory::creerCase(TypeCase::PASSAGE));
    setCase(hauteur - 2, largeur - 2, CaseFactory::creerCase(TypeCase::PASSAGE));
}

void Donjon::genererLabyrinthe(int x, int y, std::vector<std::vector<bool>>& visite) {
    visite[x][y] = true;

    // Déplacements de deux cases pour conserver des murs entre les passages.
    std::vector<std::pair<int,int>> directions = {
        {-2, 0}, {2, 0}, {0, -2}, {0, 2}
    };

    // Les directions sont mélangées afin d'obtenir un labyrinthe différent à chaque exécution.
    static std::mt19937 gen(static_cast<unsigned int>(time(nullptr)));
    std::shuffle(directions.begin(), directions.end(), gen);

    for (auto [dx, dy] : directions) {
        int nx = x + dx;
        int ny = y + dy;

        if (estDansBornes(nx, ny) && !visite[nx][ny]) {
            int murX = x + dx / 2;
            int murY = y + dy / 2;

            // On transforme en passage le mur intermédiaire et la case voisine.
            setCase(murX, murY, CaseFactory::creerCase(TypeCase::PASSAGE));
            setCase(nx, ny, CaseFactory::creerCase(TypeCase::PASSAGE));

            genererLabyrinthe(nx, ny, visite);
        }
    }
}

void Donjon::placerElements() {
    static std::mt19937 gen(static_cast<unsigned int>(time(nullptr)));
    std::uniform_int_distribution<> dist(0, 99);

    for (int i = 0; i < hauteur; ++i) {
        for (int j = 0; j < largeur; ++j) {
            // Ces positions correspondent aux zones proches de l'entrée et de la sortie.
            if ((i == 1 && j == 1) || (i == hauteur - 2 && j == largeur - 2)) {
                continue;
            }

            // Seules les cases de passage peuvent recevoir un élément spécial.
            if (grille[i][j]->afficher() == ' ') {
                int r = dist(gen);

                if (r < 5) {
                    setCase(i, j, CaseFactory::creerCase(TypeCase::TRESOR));
                }
                else if (r < 10) {
                    setCase(i, j, CaseFactory::creerCase(TypeCase::MONSTRE));
                }
                else if (r < 13) {
                    setCase(i, j, CaseFactory::creerCase(TypeCase::PIEGE));
                }
            }
        }
    }
}

bool Donjon::estDansBornes(int x, int y) const {
    return x > 0 && x < hauteur - 1 && y > 0 && y < largeur - 1;
}

void Donjon::afficher() const {
    std::cout << "+";
    for (int j = 0; j < largeur; ++j) {
        std::cout << "-";
    }
    std::cout << "+\n";

    for (int i = 0; i < hauteur; ++i) {
        std::cout << "|";

        for (int j = 0; j < largeur; ++j) {
            if (i == entree.first && j == entree.second) {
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

    std::cout << "+";
    for (int j = 0; j < largeur; ++j) {
        std::cout << "-";
    }
    std::cout << "+\n";
}

void Donjon::afficher(int joueurX, int joueurY) const {
    std::cout << "+";
    for (int j = 0; j < largeur; ++j) {
        std::cout << "-";
    }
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

    std::cout << "+";
    for (int j = 0; j < largeur; ++j) {
        std::cout << "-";
    }
    std::cout << "+\n";
}

std::vector<std::pair<int,int>> Donjon::trouverChemin() {
    std::queue<std::pair<int,int>> file;

    // Tableau des cases déjà explorées par le BFS.
    std::vector<std::vector<bool>> visite(
        hauteur, std::vector<bool>(largeur, false)
    );

    // Parent de chaque case, utilisé pour reconstruire le chemin final.
    std::vector<std::vector<std::pair<int,int>>> parent(
        hauteur,
        std::vector<std::pair<int,int>>(largeur, {-1, -1})
    );

    std::pair<int,int> depart = entree;
    std::pair<int,int> arrivee = sortie;

    file.push(depart);
    visite[depart.first][depart.second] = true;

    while (!file.empty()) {
        std::pair<int,int> courant = file.front();
        file.pop();

        if (courant == arrivee) {
            break;
        }

        int x = courant.first;
        int y = courant.second;

        std::vector<std::pair<int,int>> directions = {
            {-1, 0}, {1, 0}, {0, -1}, {0, 1}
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

    std::vector<std::pair<int,int>> chemin;

    if (!visite[arrivee.first][arrivee.second]) {
        return chemin;
    }

    // Reconstruction du chemin à partir du tableau des parents.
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
    int joueurX,
    int joueurY
) const {
    std::cout << "+";
    for (int j = 0; j < largeur; ++j) {
        std::cout << "-";
    }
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

            if (i == joueurX && j == joueurY) {
                std::cout << "@";
            }
            else if (i == entree.first && j == entree.second) {
                std::cout << "E";
            }
            else if (i == sortie.first && j == sortie.second) {
                std::cout << "S";
            }
            else if (surChemin) {
                std::cout << ".";
            }
            else {
                std::cout << grille[i][j]->afficher();
            }
        }

        std::cout << "|\n";
    }

    std::cout << "+";
    for (int j = 0; j < largeur; ++j) {
        std::cout << "-";
    }
    std::cout << "+\n";

    if (!chemin.empty()) {
        std::cout << "Distance : " << chemin.size() - 1 << "\n";
    }
    else {
        std::cout << "Aucun chemin trouve.\n";
    }
}

Case* Donjon::getCase(int x, int y) {
    return grille[x][y];
}

void Donjon::setCase(int x, int y, Case* c) {
    // Remplace proprement une case existante.
    delete grille[x][y];
    grille[x][y] = c;
}

std::pair<int,int> Donjon::getEntree() const {
    return entree;
}

std::pair<int,int> Donjon::getSortie() const {
    return sortie;
}

int Donjon::getLargeur() const {
    return largeur;
}

int Donjon::getHauteur() const {
    return hauteur;
}

void Donjon::sauvegarder(const std::string& nomFichier) const {
    std::ofstream fichier(nomFichier);

    if (!fichier) {
        std::cout << "Erreur : impossible d'ouvrir le fichier de sauvegarde.\n";
        return;
    }

    fichier << largeur << " " << hauteur << "\n";
    fichier << entree.first << " " << entree.second << "\n";
    fichier << sortie.first << " " << sortie.second << "\n";

    for (int i = 0; i < hauteur; ++i) {
        for (int j = 0; j < largeur; ++j) {
            fichier << grille[i][j]->afficher();
        }
        fichier << "\n";
    }

    std::cout << "Donjon sauvegarde dans " << nomFichier << "\n";
}