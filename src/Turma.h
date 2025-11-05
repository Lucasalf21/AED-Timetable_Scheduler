//
// Created by up202204873 on 25-10-2023.
//

#ifndef PROJETOAED2324_TURMA_H
#define PROJETOAED2324_TURMA_H

#include <map>
#include "Horario.h"

class Turma {
public:
    std::string idTurma;
    Horario* horario;
    std::map<Uc*, int> numEstudantesUC;
    static const int maxEstudantes = 30;
    static const int maxDiff = 4;
    std::string getIdTurma();
    Turma(std::string idTurma);

    // Testes:
    void printTurma();
};


#endif //PROJETOAED2324_TURMA_H
