#include <iostream>
#include <string>
#include "../include/utils.hpp"
#include "../include/kmp.hpp"
#include "../include/levenshtein.hpp"
// #include "../include/hash.hpp"

// Aqui incluir os .hpp das tarefas quando forem criando
 #include "../include/kmp.hpp"
 #include "../include/hash.hpp"

using namespace std;

void exibirMenu() {
    cout << "\n=========================================\n";
    cout << "     SISTEMA DE BUSCA E ORDENACAO\n";
    cout << "=========================================\n";
    cout << "1. Buscar ocorrencias de palavra (KMP)\n";
    cout << "2. Buscar palavra com Curinga (*) (KMP)\n";
    cout << "3. Varredura de erros ortograficos (Hash)\n";
    cout << "4. Sugerir correcao de palavra (Levenshtein)\n";
    cout << "5. Sair\n";
    cout << "=========================================\n";
    cout << "Escolha uma opcao: ";
}

int main() {
    int opcao = 0;
    string caminhoTexto      = "data/texto_teste.txt";
    string caminhoTexto = "data/texto_teste1.txt";
    string caminhoDicionario = "data/lexico.txt";

    cout << "[SISTEMA] Carregando arquivos...\n";

    string textoSanitizado = lerArquivoESanitizar(caminhoTexto);
    if (textoSanitizado.empty())
        cout << "[AVISO] Iniciando sem arquivo de texto de teste.\n";
    else
        cout << "[SISTEMA] Texto de teste carregado com sucesso!\n";

    string dicionarioSanitizado = lerArquivoESanitizar(caminhoDicionario);
    if (dicionarioSanitizado.empty())
        cout << "[AVISO] Iniciando sem dicionario. Verificacao ortografica nao vai funcionar.\n";
    else
        cout << "[SISTEMA] Dicionario (lexico.txt) carregado com sucesso!\n";

    while (opcao != 5) {
        exibirMenu();
        cin >> opcao;

        switch (opcao) {
            case 1: {
                cout << "\n[Tarefa 1] Iniciando modulo KMP...\n";
                cout << "Digite a palavra que deseja buscar: ";
                string palavra;
                cin >> palavra;
                for (int i = 0; i < (int)palavra.length(); i++)
                    palavra[i] = tolower(palavra[i]);
                buscarKMP(textoSanitizado, palavra);
                break;
            }
            case 2: {
                cout << "\n[Tarefa 2] Iniciando modulo KMP Curinga...\n";
                cout << "Digite a palavra que deseja buscar (use * como curinga, ex: c*sa): ";
                string palavraCuringa;
                cin >> palavraCuringa;
                
                // Converte a palavra buscada para minúsculo, mas ignora o asterisco
                for(int i = 0; i < palavraCuringa.length(); i++){
                    if(palavraCuringa[i] != '*') {
                        palavraCuringa[i] = tolower(palavraCuringa[i]);
                    }
                }
                
                buscarKMPCuringa(textoSanitizado, palavraCuringa);
                break;
            }
            case 3:{
                cout << "\n[Tarefa 3] Iniciando Varredura Ortografica (Tabela Hash)...\n";
                // Checa se os arquivos foram carregados corretamente antes de tentar rodar
                if(textoSanitizado == "" || dicionarioSanitizado == "") {
                    cout << "[ERRO] O texto ou o dicionario nao estao carregados. Verifique os arquivos na pasta 'data/'.\n";
                } else {
                    verificarOrtografia(textoSanitizado, dicionarioSanitizado);
                }
                break;
            }
            case 4: {
                cout << "\n[Tarefa 4] Iniciando Distancia de Levenshtein...\n";
                if (dicionarioSanitizado.empty()) {
                    cout << "[ERRO] Dicionario nao carregado. "
                         << "Verifique se data/lexico.txt existe.\n";
                } else if (textoSanitizado.empty()) {
                    cout << "[ERRO] Texto nao carregado. "
                         << "Verifique se data/texto_teste.txt existe.\n";
                } else {
                    // Passa filtroLetra = '\0': a funcao vai perguntar
                    // ao usuario qual filtro usar ('a', 'q' ou nenhum)
                    sugerirCorrecoes(textoSanitizado, dicionarioSanitizado);
                }
                break;
            }

            case 5:
                cout << "\nEncerrando o sistema. Ate logo!\n";
                break;

            default:
                cout << "\nOpcao invalida! Tente novamente.\n";
                break;
        }
    }

    return 0;
}
