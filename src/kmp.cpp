#include "../include/kmp.hpp"
#include <iostream>
#include <vector>

using namespace std;

// tarefa 1: busca exata (kmp tradicional)

// monta a tabelinha de atalhos pra nao ter q voltar do zero quando travar
void computarLPS(const string& padrao, int M, vector<int>& lps) {
    int len = 0;
    lps[0] = 0;
    int i = 1;

    while (i < M) {
        if (padrao[i] == padrao[len]) {
            len++;
            lps[i] = len;
            i++;
        } else {
            if (len != 0) {
                len = lps[len - 1]; // tenta um atalho menor antes de desistir
            } else {
                lps[i] = 0;
                i++;
            }
        }
    }
}

// busca de verdade — o i nunca volta atras, so o j que recua pelo lps
void buscarKMP(const string& texto, const string& padrao) {
    int N = texto.length();
    int M = padrao.length();

    if (M == 0 || N == 0) {
        cout << "[AVISO] Texto ou palavra buscada estao vazios." << endl;
        return;
    }

    vector<int> lps(M);
    computarLPS(padrao, M, lps);

    int i = 0; // anda pelo texto
    int j = 0; // anda pelo padrao
    int ocorrencias = 0;

    cout << "Buscando a palavra '" << padrao << "'...\n";

    while (i < N) {
        if (padrao[j] == texto[i]) {
            j++;
            i++;
        }

        if (j == M) {
            cout << "-> Encontrada na posicao (indice): " << i - j << endl;
            ocorrencias++;
            j = lps[j - 1]; // aproveita o que ja bateu, nao volta pro zero
        } 
        else if (i < N && padrao[j] != texto[i]) {
            if (j != 0) {
                j = lps[j - 1];
            } else {
                i++;
            }
        }
    }

    if (ocorrencias == 0) {
        cout << "Nenhuma ocorrencia encontrada." << endl;
    } else {
        cout << "\nTotal de ocorrencias: " << ocorrencias << endl;
    }
}

// tarefa 2: kmp adaptado com curinga (*)

// o '*' e tratado como letra normal aqui de prop — se nao, os saltos ficam errados
// e aparece match onde nao devia
void computarLPSCuringa(const string& padrao, int M, vector<int>& lps) {
    int len = 0; 
    lps[0] = 0;  
    int i = 1;

    while (i < M) {
        if (padrao[i] == padrao[len]) {
            len++;
            lps[i] = len;
            i++;
        } else {
            if (len != 0) {
                len = lps[len - 1];
            } else {
                lps[i] = 0;
                i++;
            }
        }
    }
}

// igual ao de cima, so que o '*' bate com qualquer letra do texto
void buscarKMPCuringa(const string& texto, const string& padrao) {
    int N = texto.length();
    int M = padrao.length();

    if (M == 0 || N == 0) {
        cout << "[AVISO] Texto ou palavra buscada estao vazios." << endl;
        return;
    }

    vector<int> lps(M);
    computarLPSCuringa(padrao, M, lps);

    int i = 0; 
    int j = 0; 
    int ocorrencias = 0;

    cout << "Buscando o padrao '" << padrao << "' com curinga...\n";

    while (i < N) {
        if (padrao[j] == texto[i] || padrao[j] == '*') { // '*' aceita qualquer coisa
            j++;
            i++;
        }

        if (j == M) {
            cout << "-> Encontrada na posicao (indice): " << i - j << " (Match: '";
            for(int k = i - j; k < i; k++) cout << texto[k];
            cout << "')" << endl;
            
            ocorrencias++;
            j = lps[j - 1];
        } 
        else if (i < N && padrao[j] != texto[i] && padrao[j] != '*') {
            if (j != 0) {
                j = lps[j - 1];
            } else {
                i++;
            }
        }
    }

    if (ocorrencias == 0) {
        cout << "Nenhuma ocorrencia encontrada para o padrao." << endl;
    } else {
        cout << "\nTotal de ocorrencias encontradas: " << ocorrencias << endl;
    }
}