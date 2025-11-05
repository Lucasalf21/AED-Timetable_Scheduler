//
// Created by up202204873 on 25-10-2023.
//

#include <iostream>
#include "Uc.h"

Uc::Uc(std::string ucCode) {
    this->ucCode = ucCode;
}

bool Uc::operator<(const Uc &a) const {
    return this->ucCode < a.ucCode;
}

bool Uc::operator==(const Uc &a) const {
    return this->ucCode == a.ucCode;
}

Uc::Uc() {
}

void Uc::printUC() {
    std::cout << this->ucCode << std::endl;
}
