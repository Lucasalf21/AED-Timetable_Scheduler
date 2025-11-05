//
// Created by Gonçalo Carvalho on 02/11/2023.
//

#include "Changelog.h"
#include <utility>

Changelog::Changelog(string ficheiro){
    logs.open(ficheiro);
}

void Changelog::entradaTurma(Estudante *estudante, Uc *uc, Turma *turma) {
    logs << "--------------------------------------------------------------------" << endl
         << " O estudante " << estudante->nome << "(" << estudante->numUP << ")"
         << " foi adicionado à turma " << turma->idTurma << " na UC " << uc->ucCode << "." << endl << endl;
}

void Changelog::trocaTurma(Estudante *estudante, Uc *uc, Turma *turma1, Turma *turma2) {
    logs << "--------------------------------------------------------------------" << endl
         << " O estudante " << estudante->nome << "(" << estudante->numUP << ")"
         << " saiu da turma " << turma1->idTurma << " e foi para a turma " << turma2->idTurma << " na UC " << uc->ucCode << "." << endl << endl;
}

void Changelog::saidaTurma(Estudante *estudante, Uc *uc, Turma *turma) {
    logs << "--------------------------------------------------------------------" << endl
         << " O estudante " << estudante->nome << "(" << estudante->numUP << ")"
         << " foi removido da turma " << turma->idTurma << " na UC " << uc->ucCode << "." << endl << endl;
}