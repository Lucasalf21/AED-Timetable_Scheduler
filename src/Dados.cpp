//
// Created by up202204873 on 25-10-2023.
//

#include <iostream>
#include <algorithm>
#include "Dados.h"
using namespace std;


Dados::Dados() {

}

void Dados::addEstudante(Estudante* estudante) {
    this->estudantes.insert(estudante);
}

void Dados::addUC(Uc* uc) {
    this->ucs.insert(uc);
}

void Dados::addTurma(Turma *turma) {
    this->turmas.insert(turma);
}

Estudante* Dados::getEstudante(unsigned numUP) {
    for(auto estudante : estudantes){
        if(numUP == estudante->numUP) return estudante;
    }
    return nullptr;
}

Estudante* Dados::getEstudante(Estudante* estudante) {
    for(auto dataEstudante : estudantes){
        if(estudante->numUP == dataEstudante->numUP) return dataEstudante;
    }
    return nullptr;
}

Uc* Dados::getUC(std::string ucCode) {
    for(auto uc : ucs){
        if(ucCode == uc->ucCode) return uc;
    }
    return nullptr;
}

Turma* Dados::getTurma(std::string idTurma) {
    for(auto turma : turmas){
        if(idTurma == turma->idTurma) {
            return turma;
        }
    }
    return nullptr;
}

void Dados::printEstudantes() {
    cout << "Estudantes:" << endl;
    for (auto estudante: this->estudantes) estudante->printEstudante();
}

void Dados::printUCs() {
    cout << "UCs:" << endl;
    for (auto uc: this->ucs) uc->printUC();
}

void Dados::printTurmas(){
    cout << "Turmas:" << endl;
    for (auto turma: this->turmas) turma->printTurma();
}

bool Dados::entradaValida(Estudante* estudante, Uc *uc, Turma *turma) {
    if(estudante->ucInscritas.size() == 7){
        cout << "O estudante escolhido está inscito no máximo de UCs possível." << endl
             << "Não foram feitas alterações." << endl;
        return false;
    }

    if(estudante->ucInscritas.find(uc) != estudante->ucInscritas.end()){
        cout << "O estudante já se encontra inscrito na UC." << endl
             << "Não foram feitas alterações." << endl;
        return false;
    }

    if(turma->numEstudantesUC[uc] + 1 > Turma::maxEstudantes){
        cout << "A turma escolhida não tem vagas." << endl
             << "Não foram feitas alterações." << endl;
        return false;
    }

    if(estudante->conflitoHorario(uc, turma)) {
        cout << "O horário da turma selecionada tem conflitos com o horário atual do estudante." << endl
             << "Não foram feitas alterações." << endl;
        return false;
    }

    if(not equilibiroTurmasMantido(uc, turma)) {
        cout << "Esta entrada afeta negativamente o equilíbrio das turmas." << endl
             << "Não foram feitas alterações." << endl;
        return false;
    }

    return true;
}

bool Dados::trocaValida(Estudante* estudante, Uc* uc, Turma* turmaAntiga, Turma* turmaNova){

    if(estudante->ucInscritas.find(uc) == estudante->ucInscritas.end()){
        cout << "O estudante não se encontra inscrito na UC, a troca é impossível." << endl
             << "Não foram feitas alterações." << endl;
        return false;
    }

    if(turmaNova->numEstudantesUC[uc] + 1 > Turma::maxEstudantes){
        cout << "A turma escolhida não tem vagas." << endl
             << "Não foram feitas alterações." << endl;
        return false;
    }

    estudante->leaveUC(uc);
    estudante->gerarHorario();
    if(estudante->conflitoHorario(uc, turmaNova)) {
        cout << "O horário da turma selecionada tem conflitos com o horário atual do estudante." << endl
             << "Não foram feitas alterações." << endl;
        return false;
    }
    estudante->joinUC(uc, turmaAntiga);
    estudante->gerarHorario();

    if(not equilibiroTurmasMantido(uc, turmaNova, turmaAntiga)){
        cout << "Esta troca afeta negativamente o equilíbrio das turmas." << endl
             << "Não foram feitas alterações." << endl;
        return false;
    }

    return true;
}

bool Dados::equilibiroTurmasMantido(Uc* uc, Turma* turmaRecebe, Turma* turmaSai){
    int minEstudantes = 100, maxEstudantes = 0;
    for(auto turma: this->turmas){
        if(turma->numEstudantesUC[uc] < minEstudantes) minEstudantes = turma->numEstudantesUC[uc];
        if(turma->numEstudantesUC[uc] > minEstudantes) maxEstudantes = turma->numEstudantesUC[uc];
    }

    int diferenca = maxEstudantes - minEstudantes;
    int diferenca2;

        //Se for entrada de aluno
    if(turmaSai == nullptr){
        turmaRecebe->numEstudantesUC[uc]++;
        for(auto turma: this->turmas){
            if(turma->numEstudantesUC[uc] < minEstudantes) minEstudantes = turma->numEstudantesUC[uc];
            if(turma->numEstudantesUC[uc] > minEstudantes) maxEstudantes = turma->numEstudantesUC[uc];
        }
        diferenca2 = maxEstudantes - minEstudantes;
        turmaRecebe->numEstudantesUC[uc]--;
    }

        // Se for troca
    else{
        turmaRecebe->numEstudantesUC[uc]++;
        turmaSai->numEstudantesUC[uc]--;
        for(auto turma: this->turmas){
            if(turma->numEstudantesUC[uc] < minEstudantes) minEstudantes = turma->numEstudantesUC[uc];
            if(turma->numEstudantesUC[uc] > minEstudantes) maxEstudantes = turma->numEstudantesUC[uc];
        }
        diferenca2 = maxEstudantes - minEstudantes;
        turmaRecebe->numEstudantesUC[uc]--;
        turmaSai->numEstudantesUC[uc]++;
    }

    if(diferenca2 >= Turma::maxDiff or diferenca2 <= diferenca) return true;

    return false;
}

