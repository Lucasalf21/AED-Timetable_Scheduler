//
// Created by up202204873 on 25-10-2023.
//

#include "Estudante.h"
#include <utility>
#include <iostream>

using namespace std;

Estudante::Estudante(unsigned int numUP, std::string nome) {
    this->numUP = numUP;
    this->nome = nome;
    this->horario = new Horario();
}

bool Estudante::operator==(const Estudante& a) const {
    return (numUP == a.numUP);
}

bool Estudante::operator <(const Estudante& a) const {
    return (this->numUP < a.numUP);
}

void Estudante::joinUC(Uc *uc, Turma *turma) {
    ucInscritas[uc] = turma;
    turma->numEstudantesUC[uc]++;
}

void Estudante::leaveUC(Uc * uc) {
    Turma* turma = ucInscritas[uc];
    ucInscritas.erase(uc);
    turma->numEstudantesUC[uc]--;
}

void Estudante::printEstudante() {
    std::cout << this->numUP << ": " << this->nome << std::endl;
}

bool Estudante::inscritoUc(Uc *uc) {
    return ucInscritas.find(uc) != ucInscritas.end();
}

bool Estudante::inscritoAno(char ano) {
    return anoInscrito.find(ano) != anoInscrito.end();
}

void Estudante::gerarHorario() {
    delete horario;
    horario = new Horario();
    for(auto parUcTurma : ucInscritas){
        Turma* turma = parUcTurma.second;
        Uc* uc = parUcTurma.first;
        for(auto aula: turma->horario->aulas){
            if (aula->uc == uc){
                horario->addAula(aula);
            }
        }
    }
    horario->ordenarHorario();
}

bool Estudante::conflitoHorario(Uc *uc, Turma *turma) const {
    for (auto aulaTurma: turma->horario->aulas) {

        if (aulaTurma->uc == uc) {

            if(this->horario->overlap(aulaTurma)){
                return true;
            }

        }
    }
    return false;
}
