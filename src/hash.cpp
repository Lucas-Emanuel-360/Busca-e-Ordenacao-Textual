#include "../include/hash.hpp"
#include <iostream>
#include <sstream>
using namespace std;

// -- implementacao da tabela hash --

// polynomial rolling hash — bom pra string, espalha bem
int TabelaHash::calcularHash(const string& palavra) {
    unsigned long long hash = 0;
    for (int i = 0; i < palavra.length(); i++) {
        hash = (hash * 31 + palavra[i]) % TAMANHO_TABELA;
    }
    return hash;
}

void TabelaHash::inserir(const string& palavra) {
    if (palavra.empty()) return;
    
    int indice = calcularHash(palavra);
    
    // nao deixa duplicar
    for (int i = 0; i < tabela[indice].size(); i++) {
        if (tabela[indice][i] == palavra) {
            return; 
        }
    }
    
    tabela[indice].push_back(palavra);
}

bool TabelaHash::buscar(const string& palavra) {
    if (palavra.empty()) return false;
    
    int indice = calcularHash(palavra);
    
    for (int i = 0; i < tabela[indice].size(); i++) {
        if (tabela[indice][i] == palavra) {
            return true;
        }
    }
    return false;
}

// -- tarefa 3: verificacao ortografica --

void verificarOrtografia(const string& texto, const string& dicionario) {
    TabelaHash meuDicionarioHash;
    stringstream streamDicionario(dicionario);
    string palavraAtual;

    cout << "[SISTEMA] Inserindo palavras do lexico na Tabela Hash...\n";
    int totalPalavrasDicionario = 0;
    
    while (streamDicionario >> palavraAtual) {
        meuDicionarioHash.inserir(palavraAtual);
        totalPalavrasDicionario++;
    }

    cout << "-> " << totalPalavrasDicionario << " palavras carregadas no dicionario.\n\n";
    cout << "Iniciando varredura ortografica no texto...\n";
    cout << "------------------------------------------\n";
    cout << "PALAVRAS NAO ENCONTRADAS (POSSIVEIS ERROS):\n";
    
    stringstream streamTexto(texto);
    int errosEncontrados = 0;
    
    // guarda os erros ja reportados pra nao repetir o mesmo na tela
    vector<string> errosJaReportados;

    while (streamTexto >> palavraAtual) {
        if (!meuDicionarioHash.buscar(palavraAtual)) {
            
            bool jaAvisou = false;
            for(int i = 0; i < errosJaReportados.size(); i++) {
                if(errosJaReportados[i] == palavraAtual) {
                    jaAvisou = true;
                    break;
                }
            }
            if (!jaAvisou) {
                cout << "- " << palavraAtual << "\n";
                errosJaReportados.push_back(palavraAtual);
                errosEncontrados++;
            }
        }
    }

    cout << "------------------------------------------\n";
    if (errosEncontrados == 0) {
        cout << "Nenhum erro ortografico encontrado!\n";
    } else {
        cout << "Total de erros ortograficos unicos encontrados: " << errosEncontrados << "\n";
    }
}