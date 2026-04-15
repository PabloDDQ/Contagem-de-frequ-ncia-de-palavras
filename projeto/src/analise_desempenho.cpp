#include <iostream>
#include <chrono>
#include <fstream>
#include <vector>

#include "hash.h"
#include "topk.h"

using namespace std;
using namespace chrono;

// funções externas
string gerarTexto(int tamanho, int tipoRNG);
void contar(HashTable &hash, string texto);

// ================= LEITURA =================
string lerArquivo(const string &caminho) //Função só para abrir e ler o arquivo
{
    ifstream file(caminho);

    if (!file.is_open())
    {
        cerr << "Erro ao abrir o arquivo: " << caminho << endl;
        return "";
    }

    string conteudo((istreambuf_iterator<char>(file)),
                    istreambuf_iterator<char>());

    return conteudo;
}

// ================= ANALISE =================
void analisar() //Responsavel por testes automáticos e teste de diferentes combinações
{
    vector<int> tamanhos = {1000, 10000, 50000}; //tamanho de textos de entrada

    for (int t : tamanhos)
    {
        cout << "\n=== TAMANHO: " << t << " ===\n";

        for (int hashTipo = 1; hashTipo <= 2; hashTipo++)
        {
            for (int rngTipo = 1; rngTipo <= 2; rngTipo++)
            {
                cout << "\n[Hash " << hashTipo
                     << " | RNG " << rngTipo << "]\n";

                string texto = gerarTexto(t, rngTipo);

                HashTable hash(1000, hashTipo);

                auto inicio = high_resolution_clock::now();

                contar(hash, texto);

                auto top = topK(hash, 5);

                auto fim = high_resolution_clock::now();

                auto duracao =
                    duration_cast<milliseconds>(fim - inicio);

                cout << "Tempo: " << duracao.count() << " ms\n";
                cout << "Operacoes Hash: " << hash.operacoes << "\n";

                long long memoria =
                    hash.getSize() * sizeof(Node *) +
                    hash.totalNodes * sizeof(Node);

                cout << "Memoria estimada: " << memoria << " bytes\n";

                cout << "Top 5:\n";
                for (auto &p : top)
                    cout << p.second << " -> " << p.first << endl;
            }
        }
    }

    // ================= TEXTO REAL =================
    cout << "\n===== TEXTO REAL =====\n";

    string textoReal = lerArquivo("entrada/texto_real.txt");

    if (textoReal.empty())
        return;

    for (int hashTipo = 1; hashTipo <= 2; hashTipo++)
    {
        cout << "\n[Hash " << hashTipo << "]\n";

        HashTable hash(1000, hashTipo);

        auto inicio = high_resolution_clock::now();

        contar(hash, textoReal);

        auto top = topK(hash, 5);

        auto fim = high_resolution_clock::now();

        auto duracao =
            duration_cast<milliseconds>(fim - inicio);

        cout << "Tempo: " << duracao.count() << " ms\n";
        cout << "Operacoes: " << hash.operacoes << "\n";

        long long memoria =
            hash.getSize() * sizeof(Node *) +
            hash.totalNodes * sizeof(Node);

        cout << "Memoria estimada: " << memoria << " bytes\n";

        cout << "Top 5:\n";
        for (auto &p : top)
            cout << p.second << " -> " << p.first << endl;
    }
}