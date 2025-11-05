//
// Created by up202204873 on 25-10-2023.
//

#ifndef PROJETOAED2324_LERFICHEIROS_H
#define PROJETOAED2324_LERFICHEIROS_H


#include <fstream>
#include "Dados.h"


class LerFicheiros {
public:
    /**
     * @brief Lê as informações sobre as UCs a partir do ficheiro "classes_per_uc.csv".
     *
     * Complexidade: O(N)
     * @param dados Objeto onde se guardam as informações do programa.
     */
    void lerUCs(Dados* dados);
    /**
     * @brief Lê as informações sobre horários e turmas a partir do ficheiro "classes.csv".
     *
     * Complexidade: O(N)
     * @param dados Objeto onde se guardam as informações do programa.
     */
    void lerHorarios(Dados* dados);
    /**
     * @brief Lê as informações sobre os estudantes e as suas turmas e UCS a partir do ficheiro "students_classes.csv".
     *
     * Complexidade: O(N)
     * @param dados Objeto onde se guardam as informações do programa.
     */
    void lerEstudantes(Dados* dados);
    void lerFicheiros(Dados* dados);
    void horariosEstudantes(Dados* dados);
    std::string removerVirgula(std::string linha);
    LerFicheiros();
};


#endif //PROJETOAED2324_LERFICHEIROS_H
