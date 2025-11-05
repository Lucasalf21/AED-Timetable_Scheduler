//
// Created by up202204873 on 25-10-2023.
//

#ifndef PROJETOAED2324_AULA_H
#define PROJETOAED2324_AULA_H


#include <string>
#include "Uc.h"

using namespace std;

class Aula {
public:
    std::string tipo;
    int dia;
    Uc* uc;
    float horaInicio, horaFim;
    Aula(Uc* uc, std::string dia, float horaInicio, float duracao, std::string tipo);
    bool operator <(const Aula& a) const;
    void printAula();
    string formatarHoras(float hora);

};


#endif //PROJETOAED2324_AULA_H
