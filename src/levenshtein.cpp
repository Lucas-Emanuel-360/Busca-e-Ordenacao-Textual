#include "../include/levenshtein.hpp"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <cmath>

using namespace std;

// =============================================================
//  calcularDistancia — Damerau-Levenshtein
//
//  Constroi a matriz dp onde dp[i][j] = distancia minima para
//  transformar a[0..i-1] em b[0..j-1] usando as operacoes:
//
//    1. Delecao:      remove um caractere de 'a'        custo 1
//    2. Insercao:     insere um caractere em 'a'        custo 1
//    3. Substituicao: troca um caractere por outro      custo 1
//    4. Transposicao: troca dois adjacentes de lugar    custo 1
//       Ex: "ab" -> "ba" custa 1, nao 2 como no Levenshtein classico.
//
//  Complexidade: O(m * n) em tempo e espaco.
// =============================================================
int calcularDistancia(const string& a, const string& b) {
    int m = a.size();
    int n = b.size();

    // dp[i][j] = distancia entre a[0..i-1] e b[0..j-1]
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

    // Caso base: transformar qualquer string em string vazia
    for (int i = 0; i <= m; i++) dp[i][0] = i; // deletar i caracteres
    for (int j = 0; j <= n; j++) dp[0][j] = j; // inserir j caracteres

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            // Custo 0 se as letras ja sao iguais, 1 se precisam ser trocadas
            int custo = (a[i - 1] == b[j - 1]) ? 0 : 1;

            dp[i][j] = min({
                dp[i - 1][j]     + 1,      // delecao
                dp[i][j - 1]     + 1,      // insercao
                dp[i - 1][j - 1] + custo   // substituicao
            });

            // Transposicao: a[i-1] e a[i-2] estao invertidos em relacao a b
            // Ex: a = "..ab.." e b = "..ba.." -> custo 1, nao 2
            if (i > 1 && j > 1 &&
                a[i - 1] == b[j - 2] &&
                a[i - 2] == b[j - 1])
            {
                dp[i][j] = min(dp[i][j], dp[i - 2][j - 2] + 1);
            }
        }
    }

    return dp[m][n];
}

// =============================================================
//  buscarSugestoes
//
//  Percorre o dicionario e calcula a distancia de cada palavra
//  em relacao a palavra errada. Retorna as mais proximas.
//
//  Otimizacao: antes de calcular a matriz O(m*n), descarta
//  palavras cuja diferenca de tamanho ja excede maxDistancia.
//  Isso evita calculos desnecessarios e acelera bastante na
//  pratica (o lexico.txt tem ~143.000 palavras).
// =============================================================
vector<Sugestao> buscarSugestoes(
    const string& palavraErrada,
    const unordered_set<string>& dicionario,
    int maxDistancia,
    int maxSugestoes)
{
    vector<Sugestao> sugestoes;

    for (const auto& palavra : dicionario) {
        // Otimizacao: diferenca de tamanho maior que maxDistancia
        // garante que a distancia final tambem sera maior -> pular
        int diffTamanho = abs((int)palavra.size() - (int)palavraErrada.size());
        if (diffTamanho > maxDistancia) continue;

        int dist = calcularDistancia(palavraErrada, palavra);

        if (dist > 0 && dist <= maxDistancia) {
            sugestoes.push_back({palavra, dist});
        }
    }

    // Ordenar por menor distancia (palavra mais proxima primeiro)
    sort(sugestoes.begin(), sugestoes.end(),
        [](const Sugestao& x, const Sugestao& y) {
            return x.distancia < y.distancia;
        });

    // Limitar ao numero maximo de sugestoes
    if ((int)sugestoes.size() > maxSugestoes)
        sugestoes.resize(maxSugestoes);

    return sugestoes;
}

// =============================================================
//  sugerirCorrecoes
//
//  Funcao principal do modulo. Fluxo:
//    1. Monta o unordered_set com o dicionario sanitizado
//    2. Pergunta ao usuario qual filtro de letra usar
//    3. Tokeniza o texto por espacos
//    4. Para cada token: ignora palavras corretas (no dicionario)
//    5. Para palavras erradas: chama buscarSugestoes e imprime
// =============================================================
void sugerirCorrecoes(
    const string& textoSanitizado,
    const string& dicionarioSanitizado,
    char filtroLetra)
{
    // --- 1. Carrega o dicionario no unordered_set (busca O(1)) ---
    unordered_set<string> dicionario;
    istringstream streamDic(dicionarioSanitizado);
    string palavra;
    while (streamDic >> palavra)
        dicionario.insert(palavra);

    cout << "[Levenshtein] Dicionario com " << dicionario.size()
         << " palavras carregado.\n";

    // --- 2. Pergunta o filtro se nao foi passado ---
    if (filtroLetra == '\0') {
        cout << "Filtrar por letra inicial? (a / q / Enter para todas): ";
        string entrada;
        cin.ignore();
        getline(cin, entrada);
        if (!entrada.empty())
            filtroLetra = entrada[0];
    }

    if (filtroLetra != '\0')
        cout << "Analisando apenas palavras que comecam com '"
             << filtroLetra << "'.\n";
    else
        cout << "Analisando todas as palavras do texto.\n";

    // --- 3. Varre o texto e detecta erros ---
    istringstream streamTexto(textoSanitizado);
    string token;
    int totalErros = 0;

    cout << "\n" << string(52, '=') << "\n";
    cout << " RESULTADO DA VERIFICACAO ORTOGRAFICA\n";
    cout << string(52, '=') << "\n";

    while (streamTexto >> token) {
        // Ignora tokens muito curtos (artigos, preposicoes de 1 letra)
        if (token.size() < 2) continue;

        // Aplica filtro de letra inicial
        if (filtroLetra != '\0' && token[0] != filtroLetra) continue;

        // Palavra esta no dicionario -> correta, pular
        if (dicionario.count(token)) continue;

        // Palavra errada: buscar sugestoes
        totalErros++;
        vector<Sugestao> sugestoes = buscarSugestoes(token, dicionario);

        cout << "Erro: \"" << token << "\"";

        if (!sugestoes.empty()) {
            cout << "\n  -> Voce quis dizer: ";
            for (const auto& s : sugestoes)
                cout << "\"" << s.palavra << "\" (dist=" << s.distancia << ")  ";
        } else {
            cout << "\n  -> Nenhuma sugestao proxima encontrada.";
        }
        cout << "\n\n";
    }

    cout << string(52, '=') << "\n";
    if (totalErros == 0)
        cout << "Nenhum erro encontrado!\n";
    else
        cout << "Total de erros encontrados: " << totalErros << "\n";
    cout << string(52, '=') << "\n";
}
