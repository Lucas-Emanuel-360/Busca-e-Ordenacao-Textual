#ifndef HASH_HPP
#define HASH_HPP

#include <string>
#include <vector>

// primo grande pra espalhar bem e evitar colisao
const int TAMANHO_TABELA = 10007; 

class TabelaHash {
private:
    // cada posicao vira uma listinha pra quando duas palavras caem no mesmo slot
    std::vector<std::string> tabela[TAMANHO_TABELA]; 
    
    int calcularHash(const std::string& palavra);

public:
    void inserir(const std::string& palavra);
    
    // retorna false se a palavra nao ta no dicionario, ou seja, erro de ortografia
    bool buscar(const std::string& palavra);
};

// chamada la no menu
void verificarOrtografia(const std::string& textoTexto, const std::string& textoDicionario);

#endif