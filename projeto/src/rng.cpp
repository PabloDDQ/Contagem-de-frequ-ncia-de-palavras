#include "rng.h"

LCG::LCG(long long s)
{
    seed = s; // definição da seed inicial
}

int LCG::next()
{
    seed = (1103515245 * seed + 12345) % (1LL << 31); // representação da formula Xₙ₊₁ = (a * Xₙ + c) mod m
    return seed;
}

XorShift::XorShift(unsigned int seed)
{
    x = seed;
}

int XorShift::next()
{ // Faz uma distribuiçao dos números aleatorios bit a bit
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    return x;
}

/*
Foram implementados dois geradores pseudoaleatórios: o LCG, baseado em uma fórmula linear modular,
 e o XorShift, baseado em operações bit a bit. Ambos utilizam seed para garantir reprodutibilidade dos testes,
permitindo comparar desempenho e distribuição dos dados.*/