#include <vector>
#include <string>
#include "rng.h"
using namespace std;

string gerarTexto(int tamanho, int tipoRNG) {
    vector<string> palavras = {
        "casa","carro","sol","lua","mar",
        "vento","terra","fogo","agua","tempo"
    };

    string texto;

    LCG lcg(42);
    XorShift xorRng(42);

    for (int i = 0; i < tamanho; i++) {
        int num = (tipoRNG == 1) ? lcg.next() : xorRng.next();
        int idx = num % palavras.size();

        texto += palavras[idx] + " ";
    }

    return texto;
}
/*A função gerarTexto cria um texto artificial a partir de um conjunto fixo de palavras, utilizando geradores pseudoaleatórios.
 O tipo de gerador pode ser escolhido, permitindo comparar diferentes distribuições de dados, e o uso de seed garante a reprodutibilidade dos testes.*/