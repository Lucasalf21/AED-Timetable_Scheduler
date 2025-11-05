//
// Created by up202204873 on 25-10-2023.
//

#include <algorithm>
#include <iostream>
#include "Horario.h"

Horario::Horario() = default;

void Horario::addAula(Aula *aula) {
    this->aulas.push_back(aula);
}

void Horario::printHorario() {
    if(aulas.empty()) {
        cout << "Este horário está vazio." << endl;
        return;
    }
    ordenarHorario();
    for(auto aula : aulas) aula->printAula();
}

void Horario::ordenarHorario() {
    sort(this->aulas.begin(), this->aulas.end(), comparadorAulas);
}

bool Horario::comparadorAulas(Aula* aula1, Aula* aula2){
    if(aula1->dia != aula2->dia){
        return aula1->dia < aula2->dia;
    }
    else{
        return aula1->horaInicio < aula2->horaInicio;
    }
}

bool Horario::overlap(Aula *aulaNova) {
    for(auto aula: this->aulas){
        if(aula->dia != aulaNova->dia) continue;

        //Início da nova aula durante uma do horário:
        if(aulaNova->horaInicio >= aula->horaInicio and aulaNova->horaInicio < aula->horaFim) return true;

        //Fim da nova aula durante uma do horário:
        if(aulaNova->horaFim > aula->horaInicio and aulaNova->horaFim <= aula->horaFim) return true;

        //Aula do horario acontece durante uma nova:
        if(aula->horaInicio >= aulaNova->horaInicio and aula->horaFim <= aulaNova->horaFim) return true;
    }
    return false;
}
