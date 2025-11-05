//
// Created by up202204873 on 25-10-2023.
//

#ifndef PROJETOAED2324_DADOS_H
#define PROJETOAED2324_DADOS_H


#include <set>
#include "Estudante.h"

class Dados {
public:
    std::set<Estudante*> estudantes;
    std::set<Uc*> ucs;
    std::set<Turma*> turmas;

public:
    Dados();
    /**
     * @brief Adiciona um estudante aos dados.
     *
     * Complexidade: O(1)
     * @param estudante O estudante a ser adicionado.
     */
    void addEstudante(Estudante* estudante);
    /**
     * @brief Adiciona uma UC aos dados.
     *
     * Complexidade: O(1)
     * @param uc A UC a ser adicionada.
     */
    void addUC(Uc* uc);
    /**
     * @brief Adiciona uma turma aos dados.
     *
     * Complexidade: O(1)
     * @param turma A turma a ser adicionada.
     */
    void addTurma(Turma* turma);

    Estudante* getEstudante(unsigned numUP);
    Uc* getUC(std::string ucCode);
    Turma* getTurma(std::string idTurma);
    Estudante *getEstudante(Estudante *estudante);
    bool entradaValida(Estudante* estudante, Uc *uc, Turma *turma);
    bool trocaValida(Estudante* estudante, Uc* uc, Turma* turma1, Turma* turma2);
    /**
     * @brief Verifica se o equilíbrio entre turmas é mantido.
     * A função tem 3 argumentos mas apenas precisa de 2 quando usada para verificar a junção a uma turma.
     *
     * Complexidade: O(n^2)
     * @param uc A UC a verificar.
     * @param turmaRecebe A turma que recebe um aluno.
     * @param turmaSai A turma de onde sai um aluno. O valor por defeito é nullptr.
     */
    bool equilibiroTurmasMantido(Uc* uc, Turma* turmaRecebe, Turma* turmaSai = nullptr);
    // Testes:

    void printEstudantes();
    void printUCs();
    void printTurmas();

};


#endif //PROJETOAED2324_DADOS_H
