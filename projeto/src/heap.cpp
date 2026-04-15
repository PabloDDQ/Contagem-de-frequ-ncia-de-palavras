#include "heap.h"

void MaxHeap::heapifyUp(int i) { //Faz o elementento subir no heap respeitando o MaxHeap
    while (i > 0) {
        int parent = (i - 1) / 2;
        operacoes++;

        if (heap[parent] >= heap[i]) break;

        swap(heap[parent], heap[i]);
        i = parent;
    }
}

void MaxHeap::heapifyDown(int i) {//Faz o elemento descer no heap após remoção.
    int size = heap.size();

    while (true) {
        int left = 2*i + 1;
        int right = 2*i + 2;
        int largest = i;

        if (left < size && heap[left] > heap[largest])
            largest = left;

        if (right < size && heap[right] > heap[largest])
            largest = right;

        operacoes++;

        if (largest == i) break;

        swap(heap[i], heap[largest]);
        i = largest;
    }
}

void MaxHeap::push(pair<int,string> val) {//Adiciona ao final e vai subindo com o heapifyUp
    heap.push_back(val);
    heapifyUp(heap.size() - 1);
}

pair<int,string> MaxHeap::pop() { //Guarda no topo 
    pair<int,string> top = heap[0];
    heap[0] = heap.back();
    heap.pop_back();
    heapifyDown(0);
    return top;
}

bool MaxHeap::empty() {
    return heap.empty();
}