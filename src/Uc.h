//
// Created by up202204873 on 25-10-2023.
//

#ifndef PROJETOAED2324_UC_H
#define PROJETOAED2324_UC_H


#include <string>

class Uc {
public:
    std::string ucCode;
    Uc();
    explicit Uc(std::string ucCode);
    bool operator==(const Uc& a) const;
    bool operator <(const Uc& a) const;

    // Testes:

    void printUC();
};


#endif //PROJETOAED2324_UC_H
