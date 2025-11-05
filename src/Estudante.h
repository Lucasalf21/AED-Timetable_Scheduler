//
// Created by up202204873 on 25-10-2023.
//

#ifndef PROJETOAED2324_ESTUDANTE_H
#define PROJETOAED2324_ESTUDANTE_H


#include <map>
#include <set>
#include "Turma.h"

class Estudante {
public:
    std::map<Uc*, Turma*> ucInscritas;
    static const int maxUcInscritas = 7;
    std::set<char> anoInscrito;
    std::string nome;
    unsigned numUP;
    Horario* horario;


    Estudante(unsigned numUP, std::string nome);

    /**
     * @brief Adiciona um estudante a uma UC.
     *
     * Complexidade: O(1)
     * @param uc A UC a ser adicionada.
     * @param turma A turma a juntar.
     */
    void joinUC(Uc* uc, Turma* turma);

    /**
     * @brief Remove um estudante de uma UC.
     *
     * Complexidade: O(log n)
     * @param uc A UC a ser removida.
     */
    void leaveUC(Uc *uc);

    /**
     * @brief Atualiza o horário de um estudante.
     *
     * Complexidade: O(n^2)
     */
    void gerarHorario();
    bool inscritoUc(Uc* uc);
    /**
     * @brief Verifica se o horário de uma UC tem conflito com o do estudante.
     *
     * Complexidade: O(n^2)
     * @param uc A UC a comparar.
     * @param turma A turma cujo horário vai ser comparado.
     */
    bool conflitoHorario(Uc *uc, Turma *turma) const;
    bool inscritoAno(char ano);

    bool operator==(const Estudante& a) const;
    bool operator <(const Estudante& a) const;

    // Testes:
    void printEstudante();
};


#endif //PROJETOAED2324_ESTUDANTE_H
