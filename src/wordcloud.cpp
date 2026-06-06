#include "../include/wordcloud.hpp"
#include "../include/tabela_hash.hpp"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <string>

using namespace std;

static int partition(Vetor<HashNode<string, int> *> &v, int lo, int hi)
{
    int pivot = v[hi]->valor;
    int i = lo - 1;
    for (int j = lo; j < hi; j++)
    {
        if (v[j]->valor > pivot)
        {
            i++;
            HashNode<string, int> *tmp = v[i];
            v[i] = v[j];
            v[j] = tmp;
        }
    }
    HashNode<string, int> *tmp = v[i + 1];
    v[i + 1] = v[hi];
    v[hi] = tmp;
    return i + 1;
}

static void quickSort(Vetor<HashNode<string, int> *> &v, int lo, int hi)
{
    if (lo < hi)
    {
        int p = partition(v, lo, hi);
        quickSort(v, lo, p - 1);
        quickSort(v, p + 1, hi);
    }
}

void gerarNuvemDePalavras(const string &textoSanitizado, int topN)
{
    TabelaHashGen<string, int> freq;
    int totalTokens = 0;

    istringstream stream(textoSanitizado);
    string palavra;
    while (stream >> palavra)
    {
        if ((int)palavra.size() < 2)
            continue;
        totalTokens++;
        int *p = freq.buscar(palavra);
        if (p)
        {
            freq.inserir(palavra, *p + 1);
        }
        else
        {
            freq.inserir(palavra, 1);
        }
    }

    if (totalTokens == 0)
    {
        cout << "[NuvemPalavras] Nenhuma palavra encontrada no texto.\n";
        return;
    }

    Vetor<HashNode<string, int> *> lista = freq.pegarTodosOsNosPtr();
    if (lista.size() == 0)
    {
        cout << "[NuvemPalavras] Nenhuma palavra encontrada.\n";
        return;
    }

    quickSort(lista, 0, lista.size() - 1);

    int exibir = (lista.size() < topN) ? lista.size() : topN;

    cout << "\n";
    cout << string(40, '=') << "\n";
    cout << "  NUVEM DE PALAVRAS - TOP " << exibir << "\n";
    cout << string(40, '=') << "\n";

    for (int i = 0; i < exibir; i++)
    {
        cout << lista[i]->chave << " (" << lista[i]->valor << ")\n";
    }

    cout << string(40, '=') << "\n";
}
