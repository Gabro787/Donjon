#ifndef CASEFACTORY_HPP
#define CASEFACTORY_HPP

#include "../Case/Case.hpp"

// Enum des types de cases
enum class TypeCase {
    MUR,
    PASSAGE,
    TRESOR,
    MONSTRE,
    PIEGE
};

class CaseFactory {
public:
    static Case* creerCase(TypeCase type);
};

#endif