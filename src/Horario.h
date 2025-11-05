//
// Created by up202204873 on 25-10-2023.
//

#ifndef PROJETOAED2324_HORARIO_H
#define PROJETOAED2324_HORARIO_H


#include <vector>
#include "Aula.h"

class Horario {
public:
    std::vector<Aula*> aulas;

    Horario();
    void addAula(Aula* aula);
    /**
     * @brief Dá output do horário para a consola.
     *
     * Complexidade: O(N log N)
     */
    void printHorario();

    void ordenarHorario();

    /**
     * @brief Verifica se a aula no input sobrepõem-se ao horário.
     *
     * Complexidade: O(log n)
     * @param aulaNova A aula a comparar.
     */
    bool overlap(Aula *aula);

    static bool comparadorAulas(Aula* aula1, Aula* aula2);
};


#endif //PROJETOAED2324_HORARIO_H
