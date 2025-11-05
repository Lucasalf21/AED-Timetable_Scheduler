//
// Created by up202204873 on 25-10-2023.
//

#include <iostream>
#include "Turma.h"

Turma::Turma(std::string idTurma) {
    this->idTurma = idTurma;
    Horario *horario = new Horario();
    this->horario = horario;
}

void Turma::printTurma() {
    std::cout << "----------------------------" << std::endl << std::endl << this->idTurma << std::endl;
    horario->printHorario();
}

std::string Turma::getIdTurma() {
    return this->idTurma;
}
