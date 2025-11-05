//
// Created by up202204873 on 25-10-2023.
//

#include "LerFicheiros.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;



void LerFicheiros::lerUCs(Dados* dados) {
    std::string line;
    std::ifstream UCs("../files/classes_per_uc.csv");
    getline(UCs, line);

    while (std::getline(UCs, line)) {
        std::istringstream ss(line); // Use a string stream to tokenize the line
        std::string word;
        std::vector<std::string> words;

        while (std::getline(ss, word, ',')) {
            // Tokenize the line by comma
            words.push_back(word);
        }

        string ucCode = words[0];

        Uc *uc = dados->getUC(ucCode);

        if(uc == nullptr){
            uc = new Uc(ucCode);
            dados->addUC(uc);
        }
    }
}


void LerFicheiros::lerHorarios(Dados* dados) {
    std::string line;
    std::ifstream horarios("../files/classes.csv");
    getline(horarios, line);

    while (std::getline(horarios, line)) {
        line = removerVirgula(line);
        istringstream iss(line);

        string idTurma, ucCode, dia, stringHoraInicio, stringDuracao, tipo;
        iss >> idTurma >> ucCode >> dia >> stringHoraInicio >> stringDuracao >> tipo;

        float horaInicio = stof(stringHoraInicio), duracao = stof(stringDuracao);
        Uc *uc = dados->getUC(ucCode);
        Turma* turma = dados->getTurma(idTurma);

        Aula* aula = new Aula(uc, dia, horaInicio, duracao, tipo);

        if(turma == nullptr) {
            turma = new Turma(idTurma);
            dados->addTurma(turma);
            turma->horario->addAula(aula);
            turma->numEstudantesUC[uc] = 0;
        } else{
            turma->horario->addAula(aula);
            turma->numEstudantesUC[uc] = 0;
        }
    }
}

void LerFicheiros::lerEstudantes(Dados* dados) {
    std::string line;
    std::ifstream estudantes("../files/students_classes.csv");
    getline(estudantes, line);

    while (std::getline(estudantes, line)) {
        line = removerVirgula(line);
        istringstream iss(line);
        unsigned numUP;
        std::string stringNumUP, nome, ucCode, idTurma;

        iss >> stringNumUP >> nome >> ucCode >> idTurma;
        if(nome.find('_') != nome.npos) nome[nome.find('_')] = ' ';
        numUP = stoul(stringNumUP);

        char ano = idTurma[0];
        Estudante* estudante = new Estudante(numUP, nome);
        Uc* uc = dados->getUC(ucCode);
        Turma* turma = dados->getTurma(idTurma);

        if(dados->getEstudante(estudante) == nullptr){
            dados->addEstudante(estudante);
            estudante->joinUC(uc, turma);
            estudante->anoInscrito.insert(ano);

        } else{
            dados->getEstudante(estudante)->joinUC(uc, turma);
            estudante->anoInscrito.insert(ano);
            delete estudante;
        }
    }
}

void LerFicheiros::lerFicheiros(Dados* dados) {
    lerUCs(dados);
    lerHorarios(dados);
    lerEstudantes(dados);
    horariosEstudantes(dados);
}

std::string LerFicheiros::removerVirgula(std::string linha) {
    std::string resultado = linha;
    while (resultado.find(' ') != resultado.npos)
        resultado[resultado.find(' ')] = '_';

    while (resultado.find(',') != resultado.npos)
        resultado[resultado.find(',')] = ' ';

    return resultado;
}

void LerFicheiros::horariosEstudantes(Dados *dados) {
    for(auto estudante: dados->estudantes) estudante->gerarHorario();
}

LerFicheiros::LerFicheiros() = default;
