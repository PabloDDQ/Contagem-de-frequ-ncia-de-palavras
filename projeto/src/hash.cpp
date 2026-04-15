#include "hash.h"

// Criação da tabela hash e qual função usar e inicializa vazio com o nullptr
HashTable::HashTable(int s, int hType)
{
    size = s;
    hashType = hType;

    table = new Node *[size];
    for (int i = 0; i < size; i++)
        table[i] = nullptr;
}
// hash 1 (Simples)
// Soma dos valores ASCII, porém muitas colisões, pois soma os caracteres
int HashTable::hash1(string key)
{
    int soma = 0;
    for (char c : key)
    {
        soma += c;
        operacoes++;
    }
    return soma % size;
}
// Hash 2 utilizando hash polinomial utilizando a ordem (ordem das letras importa)
int HashTable::hash2(string key)
{
    long long hash = 0;
    int p = 31;

    for (char c : key)
    {
        hash = hash * p + c;
        operacoes++;
    }

    return hash % size;
}

// Lógica principal ela percorre a lista e vai incrementando
void HashTable::insert(string key)
{
    int index = (hashType == 1) ? hash1(key) : hash2(key);

    Node *current = table[index];
    // Sempre percorrendo e adicionando a palavra do mesmo tipo como "carro"
    while (current != nullptr)
    {
        operacoes++;
        if (current->key == key)
        {
            current->value++;
            return;
        }
        current = current->next;
    }
    // Caso nao encontre cria um novo nó
    Node *newNode = new Node{key, 1, table[index]}; // novo nó aponta pro antigo primeiro nó
    table[index] = newNode;
    totalNodes++;
}

int HashTable::get(string key)
{ // responsavel por pegar a palavra e retornar quantas vezes ele aparececeu
    int index = (hashType == 1) ? hash1(key) : hash2(key);

    Node *current = table[index];

    while (current != nullptr)
    {
        operacoes++;
        if (current->key == key)
            return current->value;
        current = current->next;
    }

    return 0;
}

int HashTable::getSize()
{ // Retorna o tamanho da tabela hash (quantidade de posições do vetor).
    return size;
}

Node **HashTable::getTable()
{ // Retorna o vetor interno da tabela hash (onde estão as listas encadeadas).
    return table;
}