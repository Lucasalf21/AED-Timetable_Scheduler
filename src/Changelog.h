//
// Created by Gonçalo Carvalho on 02/11/2023.
//

#ifndef PROJETOAED2324_CHANGELOG_H
#define PROJETOAED2324_CHANGELOG_H

#include <fstream>
#include "Dados.h"
using namespace std;

class Changelog {
private:
    ofstream logs;
public:
    Changelog(string ficheiro);
    /**
     * @brief Guarda as alterções feitas depois de um estudante entrar numa turma.
     *
     * Complexidade: O(1)
     * @param estudante O estudante que sofreu alterações.
     * @param uc A UC à qual foi adicionado.
     * @param turma A turma à qual foi adicionado.
     */
    void entradaTurma(Estudante* estudante, Uc* uc, Turma* turma);
    /**
     * @brief Guarda as alterções feitas depois de uma troca de turma.
     *
     * Complexidade: O(1)
     * @param estudante O estudante que sofreu alterações.
     * @param uc A UC alterada.
     * @param turma1 A turma da qual o estudante saiu.
     * @param turma2 A turma em que o estudante entrou.
     */
    void trocaTurma(Estudante *estudante, Uc *uc, Turma *turma1, Turma *turma2);
    /**
     * @brief Guarda as alterções feitas depois de um estudante saiu de uma turma.
     *
     * Complexidade: O(1)
     * @param estudante O estudante que sofreu alterações.
     * @param uc A UC à qual foi retirado.
     * @param turma A turma à qual foi retirado.
     */
    void saidaTurma(Estudante *pEstudante, Uc *pUc, Turma *pTurma);
};


#endif //PROJETOAED2324_CHANGELOG_H
