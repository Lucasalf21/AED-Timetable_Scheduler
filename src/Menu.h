//
// Created by lucasalf on 29-10-2023.
//

#ifndef PROJETOAED2324_MENU_H
#define PROJETOAED2324_MENU_H

#include "Dados.h"
#include "Changelog.h"

using namespace std;

class Menu {
public:
    Dados* dados;
    Changelog changelog = Changelog("../files/changes.txt");

    //construtor
    Menu(Dados* dados);

    //decide se o horário consultado é de um estudante ou de uma turma
    void consultarHorarios() const;

    //consulta o horário de um dado estudante
    void consultarHorarioEstudante(unsigned numUP) const;

    //consulta o horário de uma dada turma
    void consultarHorarioTurma(string idTurma) const;

    //decide se os estudantes vão ser consultados por turma, UC, ou ano
    void consultarEstudantes() const;

    //consulta os estudantes inscritos em uma dada turma
    void consultarEstudantesTurma(const string& idTurma) const;

    //consulta os estudantes inscritos em uma dada UC
    void consultarEstudantesUc(string ucCode) const;

    //consulta os estudantes inscritos em um dado ano
    void consultarEstudantesAno(char ano) const;

    //adiciona um estudante a uma turma, se possível
    void adicionarTurma();

    //troca um estudante de turma, se possível
    void trocarTurma();

    //remove um estudante de uma turma, se possível
    void removerTurma();
};


#endif //PROJETOAED2324_MENU_H
