#include <iostream>
#include "LerFicheiros.h"
#include "Menu.h"

int main() {
    Dados* dados = new Dados();
    LerFicheiros* leitor = new LerFicheiros();
    leitor->lerFicheiros(dados);
    Menu menu = Menu(dados);

    return 0;
}
