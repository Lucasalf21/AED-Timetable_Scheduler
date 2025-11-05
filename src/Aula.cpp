//
// Created by up202204873 on 25-10-2023.
//

#include "Aula.h"
#include <iostream>
#include <sstream>
#include <iomanip>

using namespace std;


Aula::Aula(Uc* uc, std::string dia, float horaInicio, float duracao, std::string tipo) {
    this->uc = uc;

    if(dia == "Monday") this->dia = 0;
    else if (dia == "Tuesday") this->dia = 1;
    else if (dia == "Wednesday") this->dia = 2;
    else if (dia == "Thursday") this->dia = 3;
    else if (dia == "Friday") this->dia = 4;

    this->horaInicio = horaInicio;
    this->horaFim = this->horaInicio + duracao;
    this->tipo = tipo;
}


void Aula::printAula() {
    cout << uc->ucCode << " " << tipo << endl;

    switch(this->dia){
        case 0:
            cout << "Segunda-feira";
            break;

        case 1:
            cout << "Terça-feira";
            break;

        case 2:
            cout << "Quarta-feira";
            break;

        case 3:
            cout << "Quinta-feira";
            break;

        case 4:
            cout << "Sexta-feira";
            break;
    }

    cout << " das " << formatarHoras(horaInicio) << " às " << formatarHoras(horaFim) << endl << endl;
}


bool Aula::operator <(const Aula &a) const {
    if(this->dia != a.dia){
        return this->dia < a.dia;
    }
    else{
        return this->horaInicio < a.horaInicio;
    }
}

string Aula::formatarHoras(float hora) {
    int horas = static_cast<int>(hora);
    int minutos = static_cast<int>((hora - horas) * 60);

    std::stringstream ss;
    ss << horas << "h";

    if (minutos > 0) {
        ss << std::setfill('0') << std::setw(2) << minutos;
    }
    return ss.str();
}
