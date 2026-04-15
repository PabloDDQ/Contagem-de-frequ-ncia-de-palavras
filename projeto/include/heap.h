#ifndef HEAP_H
#define HEAP_H

#include <vector>
#include <string>
using namespace std;

class MaxHeap
{
private:
    vector<pair<int, string>> heap;

    void heapifyUp(int i); //Comparação filho com pai se for maior sobe
    void heapifyDown(int i); //Compara o pai com o filho se for menor desce

public:
    // Contador de operações para análise de desempenho
    long long operacoes = 0;

    void push(pair<int, string> val); //Inserir no heap
    pair<int, string> pop(); //Remove e retorna 
    bool empty();
};

#endif