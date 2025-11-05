//
// Created by lucasalf on 29-10-2023.
//

#include "Menu.h"
#include <iostream>
#include <string>
#include <utility>
#include "Changelog.h"

using namespace std;

Menu::Menu(Dados* dados) {
    this->dados = dados;
    char escolha = '1';
    while (escolha != '0') {
        cout << " __________________________________________________ " << endl
             << " 1 - Consultar horários" << endl
             << " 2 - Consultar estudantes " << endl
             << " 3 - Adicionar um estudante a uma turma " << endl
             << " 4 - Trocar um estudante de turma " << endl
             << " 5 - Remover um estudante de uma turma " << endl
             << endl
             << " 0 - Sair" << endl
             << " __________________________________________________ " << endl
             << endl
             << "Escolha a operação desejada: ";
        cin >> escolha;

        switch (escolha) {
            case '1':
                consultarHorarios();
                break;
            case '2':
                consultarEstudantes();
                break;
            case '3':
                adicionarTurma();
                break;
            case '4':
                trocarTurma();
                break;
            case '5':
                removerTurma();
                break;
            case '0':
                exit(0);

            default:
                cout << "Escolha inválida!" << endl;
        }
    }
}

void Menu::consultarHorarios() const {
    char escolha = '1';

    while(escolha != '0') {
        cout << endl << " __________________________________________________ " << endl
                     << " 1 - Consultar horários de estudantes" << endl
                     << " 2 - Consultar horários de turmas" << endl << endl
                     << " 9 - Voltar" << endl
                     << endl
                     << " 0 - Sair" << endl
                     << endl
                     << " __________________________________________________ " << endl
                     << "Escolha a operação desejada: ";

        cin >> escolha;

        switch(escolha){
            case '1': {
                unsigned numUP;
                cout << "Insira o número UP do estudante (Formato: 202012345): ";
                cin >> numUP;
                consultarHorarioEstudante(numUP);
                break;
            }

            case '2': {
                string idTurma;
                cout << "Insira o ID da turma (Formato: 1LEIC01): ";
                cin >> idTurma;
                consultarHorarioTurma(idTurma);
                break;
            }

            case '9':
                return;

            case '0':
                exit(0);

            default:
                cout << "Escolha inválida!" << endl;
        }
    }
}

void Menu::consultarHorarioEstudante(unsigned int numUP) const {
    Estudante* estudante = dados->getEstudante(numUP);
    if (estudante == nullptr){
        cout << "Estudante não encontrado!" << endl;
    }
    else {
        estudante->gerarHorario();
        estudante->horario->printHorario();
    }
}

void Menu::consultarHorarioTurma(std::string idTurma) const {
    Turma* turma = dados->getTurma(std::move(idTurma));
    if (turma == nullptr){
        cout << "Turma não encontrada!" << endl;
    }
    else{
        turma->horario->printHorario();
    }
}

void Menu::consultarEstudantes() const {
    char escolha = '1';

    while(escolha != '0') {
        cout << endl << " __________________________________________________ " << endl
                     << " 1 - Consultar estudantes por ano" << endl
                     << " 2 - Consultar estudantes por UC" << endl
                     << " 3 - Consultar estudantes por turma" << endl << endl

                     << " 9 - Voltar" << endl
                     << " 0 - Sair" << endl
                     << " __________________________________________________ " << endl
                     << "Escolha a operação desejada: ";

        cin >> escolha;

        switch(escolha){
            case '1': {
                char ano;
                cout << "Insira o ano que deseja consultar (1, 2 ou 3): ";
                cin >> ano;
                consultarEstudantesAno(ano);
                break;
            }

            case '2': {
                string ucCode;
                cout << "Insira a UC que deseja consultar (Formato: L.EIC001): ";
                cin >> ucCode;
                consultarEstudantesUc(ucCode);
                break;
            }

            case '3': {
                string idTurma;
                cout << "Insira a turma que deseja consultar (Formato: 1LEIC01): ";
                cin >> idTurma;
                consultarEstudantesTurma(idTurma);
                break;
            }

            case '9':
                return;
            case '0':
                exit(0);

            default:
                cout << "Escolha inválida!" << endl;
        }
    }
}

void Menu::consultarEstudantesAno(char ano) const {
    for(auto estudante: dados->estudantes){
        if(estudante->inscritoAno(ano)){
            estudante->printEstudante();
        }
    }
}

void Menu::consultarEstudantesUc(string ucCode) const {
    Uc* uc = dados->getUC(std::move(ucCode));

    for(auto estudante: dados->estudantes){
        if(estudante->inscritoUc(uc)){
            estudante->printEstudante();
        }
    }
}

void Menu::consultarEstudantesTurma(const string& idTurma) const {
    for(auto estudante: dados->estudantes){
        for(auto par : estudante->ucInscritas){
            if(idTurma == par.second->idTurma){
                estudante->printEstudante();
                break;
            }
        }
    }
}

void Menu::adicionarTurma() {
    unsigned numUP;
    string ucCode;
    string idTurma;
    cout << "Insira o número UP do estudante que deseja adicionar a uma turma: ";
    cin >> numUP;
    Estudante* estudante = dados->getEstudante(numUP);

    if(estudante == nullptr) {
        cout << "Estudante não encontrado!" << endl;
        return;
    } else{
        cout << "Estudante: " << estudante->nome << endl;
    }


    cout << "Insira a UC a adicionar: ";
    cin >> ucCode;
    Uc* uc = dados->getUC(ucCode);

    if(uc == nullptr) {
        cout << "UC não encontrada!" << endl;
        return;
    }

    cout << "Insira a turma que deseja alterar: ";
    cin >> idTurma;
    Turma* turma = dados->getTurma(idTurma);
    if(turma == nullptr) {
        cout << "Turma não encontrada!" << endl;
        return;
    }

    if(dados->entradaValida(estudante, uc, turma)) {
        changelog.entradaTurma(estudante, uc, turma);
        estudante->joinUC(uc, turma);
        cout << "O estudante foi adicionado à UC." << endl;
    }
}

void Menu::trocarTurma() {
    unsigned numUP;
    string ucCode;
    string idTurma1; //turma original
    string idTurma2; //turma para qual o estudante vai
    cout << "Insira o número UP do estudante que deseja adicionar a uma turma: ";
    cin >> numUP;
    Estudante* estudante = dados->getEstudante(numUP);
    if(estudante == nullptr) {
        cout << "Estudante não encontrado!" << endl;
        return;
    } else{
        cout << "Estudante: " << estudante->nome << endl;
    }

    cout << "Insira a UC das turmas: ";
    cin >> ucCode;
    Uc* uc = dados->getUC(ucCode);
    if(uc == nullptr) {
        cout << "UC não encontrada!" << endl;
        return;
    }

    Turma* turma1 = estudante->ucInscritas[uc];

    if(turma1 == nullptr){
        cout << "O estudante não está inscrito na UC!" << endl;
        return;
    }

    cout << "Insira a turma para qual o  estudante vai: ";
    cin >> idTurma2;
    Turma* turma2 = dados->getTurma(idTurma2);
    if (turma2 == nullptr){
        cout << "Turma não encontrada!" << endl;
        return;
    }

    if (dados->trocaValida(estudante, uc, turma1, turma2)){
        changelog.trocaTurma(estudante, uc, turma1, turma2);
        estudante->leaveUC(uc);
        estudante->joinUC(uc, turma2);
        cout << "A troca foi efetuada com sucesso." << endl;
    }
}

void Menu::removerTurma() {
    unsigned numUP;
    string ucCode;
    string idTurma;
    cout << "Insira o número UP do estudante que deseja remover de uma turma: ";
    cin >> numUP;
    Estudante* estudante = dados->getEstudante(numUP);

    if(estudante == nullptr) {
        cout << "Estudante não encontrado!" << endl;
        return;
    } else{
        cout << "Estudante: " << estudante->nome << endl;
    }

    cout << "Insira a UC a remover: ";
    cin >> ucCode;
    Uc* uc = dados->getUC(ucCode);

    if(uc == nullptr) {
        cout << "UC não encontrada!" << endl;
        return;
    }

    Turma* turma = estudante->ucInscritas[uc];

    if(turma == nullptr) {
        cout << "Turma não encontrada!" << endl;
        return;
    }

    changelog.saidaTurma(estudante, uc, turma);
    estudante->leaveUC(uc);
    cout << "O estudante foi removido da UC." << endl;

}
