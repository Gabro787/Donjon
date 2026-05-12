#ifndef CASE_HPP
#define CASE_HPP

// Classe abstraite représentant une case générique du donjon.
// Toutes les cases concrètes doivent définir leur affichage et si elle sont franchissables.
class Case {
public:
    virtual char afficher() const = 0;
    virtual bool estFranchissable() const = 0;

    // Destructeur virtuel obigatoire
    virtual ~Case() = default;
};

#endif