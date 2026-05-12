#include "CaseFactory.hpp"

#include "../Case/Mur.hpp"
#include "../Case/Passage.hpp"
#include "../Case/Tresor.hpp"
#include "../Case/Monstre.hpp"
#include "../Case/Piege.hpp"

// Crée dynamiquement une case selon le type demandé.
Case* CaseFactory::creerCase(TypeCase type) {

    switch(type) {

        case TypeCase::MUR:
            return new Mur();

        case TypeCase::PASSAGE:
            return new Passage();

        case TypeCase::TRESOR:
            return new Tresor();

        case TypeCase::MONSTRE:
            return new Monstre();

        case TypeCase::PIEGE:
            return new Piege();

        default:
            return nullptr;
    }
}