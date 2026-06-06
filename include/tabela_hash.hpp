#ifndef TABELA_HASH_HPP
#define TABELA_HASH_HPP

#include <string>

using std::string;

template <typename T>
class Vetor
{
private:
    T *dados;
    int tamanho_atual;
    int capacidade;

    void redimensionar()
    {
        capacidade = (capacidade == 0) ? 1 : capacidade * 2;
        T *novo = new T[capacidade];
        for (int i = 0; i < tamanho_atual; i++)
            novo[i] = dados[i];
        delete[] dados;
        dados = novo;
    }

public:
    Vetor() : capacidade(10), tamanho_atual(0), dados(new T[10]) {}

    Vetor(const Vetor &o) : capacidade(o.capacidade), tamanho_atual(o.tamanho_atual),
                            dados(new T[o.capacidade])
    {
        for (int i = 0; i < tamanho_atual; i++)
            dados[i] = o.dados[i];
    }

    Vetor &operator=(const Vetor &o)
    {
        if (this == &o)
            return *this;
        delete[] dados;
        capacidade = o.capacidade;
        tamanho_atual = o.tamanho_atual;
        dados = new T[capacidade];
        for (int i = 0; i < tamanho_atual; i++)
            dados[i] = o.dados[i];
        return *this;
    }

    ~Vetor() { delete[] dados; }

    void push_back(const T &val)
    {
        if (tamanho_atual == capacidade)
            redimensionar();
        dados[tamanho_atual++] = val;
    }

    int size() const { return tamanho_atual; }
    bool empty() const { return tamanho_atual == 0; }
    void clear() { tamanho_atual = 0; }

    T &operator[](int i) { return dados[i]; }
    const T &operator[](int i) const { return dados[i]; }
};

template <typename K, typename V>
struct HashNode
{
    K chave;
    V valor;
};

template <typename K, typename V>
class TabelaHashGen
{
private:
    Vetor<HashNode<K, V>> *baldes;
    int capacidade;
    int tamanho;

    static const int FATOR_CARGA_MAX = 75;

    int _hash(const string &chave, int cap) const
    {
        unsigned long h = 5381;
        for (char c : chave)
            h = ((h << 5) + h) + (unsigned char)c;
        return (int)(h % (unsigned long)cap);
    }

    int _hash(int chave, int cap) const
    {
        return (chave < 0 ? -chave : chave) % cap;
    }

    int calcularHash(const K &chave) const
    {
        return _hash(chave, capacidade);
    }

    void rehash()
    {
        int novaCapacidade = capacidade * 2;
        Vetor<HashNode<K, V>> *novosBaldes = new Vetor<HashNode<K, V>>[novaCapacidade];

        for (int i = 0; i < capacidade; i++)
        {
            for (int j = 0; j < baldes[i].size(); j++)
            {
                int idx = _hash(baldes[i][j].chave, novaCapacidade);
                novosBaldes[idx].push_back(baldes[i][j]);
            }
        }

        delete[] baldes;
        baldes = novosBaldes;
        capacidade = novaCapacidade;
    }

public:
    explicit TabelaHashGen(int cap = 64) : capacidade(cap), tamanho(0)
    {
        baldes = new Vetor<HashNode<K, V>>[capacidade];
    }

    ~TabelaHashGen() { delete[] baldes; }

    void inserir(const K &chave, const V &valor)
    {
        if (tamanho * 100 >= capacidade * FATOR_CARGA_MAX)
            rehash();

        int idx = calcularHash(chave);
        for (int i = 0; i < baldes[idx].size(); i++)
        {
            if (baldes[idx][i].chave == chave)
            {
                baldes[idx][i].valor = valor;
                return;
            }
        }
        HashNode<K, V> n = {chave, valor};
        baldes[idx].push_back(n);
        tamanho++;
    }

    V *buscar(const K &chave) const
    {
        int idx = calcularHash(chave);
        for (int i = 0; i < baldes[idx].size(); i++)
        {
            if (baldes[idx][i].chave == chave)
                return &(baldes[idx][i].valor);
        }
        return nullptr;
    }

    int size() const { return tamanho; }

    Vetor<K> pegarTodasAsChaves() const
    {
        Vetor<K> chaves;
        for (int i = 0; i < capacidade; i++)
            for (int j = 0; j < baldes[i].size(); j++)
                chaves.push_back(baldes[i][j].chave);
        return chaves;
    }

    Vetor<HashNode<K, V>> pegarTodosOsNodos() const
    {
        Vetor<HashNode<K, V>> nodos;
        for (int i = 0; i < capacidade; i++)
            for (int j = 0; j < baldes[i].size(); j++)
                nodos.push_back(baldes[i][j]);
        return nodos;
    }

    Vetor<HashNode<K, V> *> pegarTodosOsNosPtr() const
    {
        Vetor<HashNode<K, V> *> ptrs;
        for (int i = 0; i < capacidade; i++)
            for (int j = 0; j < baldes[i].size(); j++)
                ptrs.push_back(&baldes[i][j]);
        return ptrs;
    }
};

#endif
