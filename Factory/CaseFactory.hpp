#ifndef CASEFACTORY_HPP
#define CASEFACTORY_HPP

#include "../Case/Case.hpp"

// Enumération représentant les différents types de cases du donjon.
enum class TypeCase {
    MUR,
    PASSAGE,
    TRESOR,
    MONSTRE,
    PIEGE
};

// Factory responsable de la création des différentes cases.
// Elle centralise l'instanciation des objets dérivés de Case.
class CaseFactory {
public:

    // FOnction qui crée dynamiquement une case selon le type demandé.
    static Case* creerCase(TypeCase type);
};

#endif