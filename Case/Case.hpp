#ifndef CASE_HPP
#define CASE_HPP

class Case {
public:
    virtual char afficher() const = 0;
    virtual bool estFranchissable() const = 0;
    virtual ~Case() = default;
};

#endif