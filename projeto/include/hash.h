#ifndef HASH_H
#define HASH_H

#include <string>
using namespace std;

// Representação de cada nó
/*Na struct abaixo estamos utilizando a declaração de variaveis
para as palavra, sua frequencia e o ponteiro (*) para possiveis colisões*/
struct Node
{
    string key;
    int value;
    Node *next;
};

/*Tabela hash de fato com ** sinalizando o endereço do próximo ponteiro e listas encadeadas,
 tamanho da tabela/ quantidade de posições e definição de qual função hash usar*/
class HashTable
{
private:
    Node **table;
    int size;
    int hashType;

    /*declaração da hash1 e hash2 para satisfação do trabalho */
    int hash1(string key);
    int hash2(string key);

    /*public está sendo utilizada para analise de desempenho como total de nós criados e operações feitas*/
public:
    long long operacoes = 0;
    long long totalNodes = 0;

    // Construtor: inicializa a tabela com tamanho e tipo de hash
    HashTable(int size, int hashType);

    // Insere uma palavra na tabela ou incrementa sua frequência
    void insert(string key);

    // Retorna a frequência de uma palavra
    int get(string key);

    // Retorna o tamanho da tabela
    int getSize();

    // Retorna o vetor interno (usado para percorrer e jogar no heap)
    Node **getTable();
};

#endif