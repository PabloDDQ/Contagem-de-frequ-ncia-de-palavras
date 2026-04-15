#include "topk.h"
#include "heap.h"

vector<pair<int, string>> topK(HashTable &hash, int k)
{
    MaxHeap heap; //Cria o heap (onde vai ordenar por frequência)

    Node **table = hash.getTable();

    for (int i = 0; i < hash.getSize(); i++)
    {
        Node *current = table[i];

        while (current != nullptr)
        {
            heap.push({current->value, current->key});
            current = current->next;
        }
    }

    vector<pair<int, string>> resultado;

    for (int i = 0; i < k && !heap.empty(); i++)
    {
        resultado.push_back(heap.pop());
    }

    return resultado;
}
/*
A função topK percorre toda a tabela hash, inserindo cada palavra e sua frequência em um heap máximo.
Em seguida, remove os K maiores elementos do heap, garantindo que as palavras mais frequentes sejam
retornadas de forma eficiente.*/