#include "hash.h"
#include <sstream>
#include <cctype>

string normalizar(string palavra) { //transforma todo o texto em minusculo e sem acento
    string limpa;

    for (char c : palavra) {
        if (isalnum(c))
            limpa += tolower(c);
    }

    return limpa;
}

void contar(HashTable &hash, string texto) {
    stringstream ss(texto);
    string palavra;

    while (ss >> palavra) {//utlizada para usar o espaço em branco para separar palavras
        palavra = normalizar(palavra);
        if (!palavra.empty())
            hash.insert(palavra); //vai inserindo na hash
    }
}