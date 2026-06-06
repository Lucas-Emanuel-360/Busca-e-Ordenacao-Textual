#include "../include/levenshtein.hpp"
#include <iostream>
#include <sstream>
#include <cmath>

using namespace std;

int calcularDistancia(const string &a, const string &b)
{
    int m = (int)a.size();
    int n = (int)b.size();

    int **dp = new int *[m + 1];
    for (int i = 0; i <= m; i++)
    {
        dp[i] = new int[n + 1];
        dp[i][0] = i;
    }
    for (int j = 0; j <= n; j++)
        dp[0][j] = j;

    for (int i = 1; i <= m; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            int custo = (a[i - 1] == b[j - 1]) ? 0 : 1;

            int d = dp[i - 1][j] + 1;
            if (dp[i][j - 1] + 1 < d)
                d = dp[i][j - 1] + 1;
            if (dp[i - 1][j - 1] + custo < d)
                d = dp[i - 1][j - 1] + custo;
            dp[i][j] = d;

            if (i > 1 && j > 1 && a[i - 1] == b[j - 2] && a[i - 2] == b[j - 1])
            {
                if (dp[i - 2][j - 2] + 1 < dp[i][j])
                    dp[i][j] = dp[i - 2][j - 2] + 1;
            }
        }
    }

    int resultado = dp[m][n];

    for (int i = 0; i <= m; i++)
        delete[] dp[i];
    delete[] dp;

    return resultado;
}

static Vetor<Sugestao> buscarSugestoes(
    const string &palavraErrada,
    const TabelaHashGen<string, bool> &dicionario,
    int maxDistancia,
    int maxSugestoes)
{
    Vetor<string> todasPalavras = dicionario.pegarTodasAsChaves();
    Vetor<Sugestao> sugestoes;

    for (int i = 0; i < todasPalavras.size(); i++)
    {
        const string &palavra = todasPalavras[i];

        int diffTam = (int)palavra.size() - (int)palavraErrada.size();
        if (diffTam < 0)
            diffTam = -diffTam;
        if (diffTam > maxDistancia)
            continue;

        int dist = calcularDistancia(palavraErrada, palavra);
        if (dist > 0 && dist <= maxDistancia)
        {
            Sugestao s;
            s.palavra = palavra;
            s.distancia = dist;
            sugestoes.push_back(s);
        }
    }

    for (int i = 0; i < sugestoes.size(); i++)
        for (int j = i + 1; j < sugestoes.size(); j++)
            if (sugestoes[j].distancia < sugestoes[i].distancia ||
                (sugestoes[j].distancia == sugestoes[i].distancia &&
                 sugestoes[j].palavra.size() < sugestoes[i].palavra.size()))
            {
                Sugestao tmp = sugestoes[i];
                sugestoes[i] = sugestoes[j];
                sugestoes[j] = tmp;
            }

    if (sugestoes.size() > maxSugestoes)
    {
        Vetor<Sugestao> cortada;
        for (int i = 0; i < maxSugestoes; i++)
            cortada.push_back(sugestoes[i]);
        return cortada;
    }

    return sugestoes;
}

void sugerirCorrecoes(
    const string &textoSanitizado,
    const string &dicionarioSanitizado,
    char filtroLetra)
{
    TabelaHashGen<string, bool> dicionario;

    istringstream streamDic(dicionarioSanitizado);
    string palavra;
    while (streamDic >> palavra)
        dicionario.inserir(palavra, true);

    cout << "[Levenshtein] Dicionario com " << dicionario.size()
         << " palavras carregado.\n";

    if (filtroLetra == '\0')
    {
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

    istringstream streamTexto(textoSanitizado);
    string token;
    int totalErros = 0;
    TabelaHashGen<string, bool> jaReportado(64);

    cout << "\n"
         << string(52, '=') << "\n";
    cout << " RESULTADO DA VERIFICACAO ORTOGRAFICA\n";
    cout << string(52, '=') << "\n";

    while (streamTexto >> token)
    {
        if ((int)token.size() < 2)
            continue;
        if (filtroLetra != '\0' && token[0] != filtroLetra)
            continue;
        if (dicionario.buscar(token) != nullptr)
            continue;
        if (jaReportado.buscar(token) != nullptr)
            continue;

        jaReportado.inserir(token, true);
        totalErros++;
        Vetor<Sugestao> sugestoes = buscarSugestoes(token, dicionario, 2, 3);

        cout << "Erro: \"" << token << "\"";
        if (!sugestoes.empty())
        {
            cout << "\n  -> Voce quis dizer: ";
            for (int i = 0; i < sugestoes.size(); i++)
                cout << "\"" << sugestoes[i].palavra
                     << "\" (dist=" << sugestoes[i].distancia << ")  ";
        }
        else
        {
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
