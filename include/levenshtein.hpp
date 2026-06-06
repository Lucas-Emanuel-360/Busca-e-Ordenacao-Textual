#ifndef LEVENSHTEIN_HPP
#define LEVENSHTEIN_HPP

#include <string>
#include <vector>
#include <unordered_set>

// Estrutura que guarda uma sugestao de correcao com sua distancia
struct Sugestao {
    std::string palavra;
    int distancia;
};

// Calcula a distancia de Damerau-Levenshtein entre duas strings.
// Considera: insercao, remocao, substituicao e transposicao de adjacentes.
// Ex: "algorimto" -> "algoritmo" = distancia 1 (transposicao m<->t)
int calcularDistancia(const std::string& a, const std::string& b);

// Busca as palavras mais proximas no dicionario para uma palavra errada.
// maxDistancia: distancia maxima aceita (padrao 2)
// maxSugestoes: numero maximo de sugestoes retornadas (padrao 3)
std::vector<Sugestao> buscarSugestoes(
    const std::string& palavraErrada,
    const std::unordered_set<std::string>& dicionario,
    int maxDistancia = 2,
    int maxSugestoes = 3
);

// Funcao principal do modulo: varre o texto sanitizado, detecta palavras
// ausentes do dicionario e imprime sugestoes de correcao para cada erro.
// filtroLetra: se diferente de '\0', analisa apenas palavras que comecam
//              com essa letra (ex: 'a' ou 'q' conforme o enunciado).
void sugerirCorrecoes(
    const std::string& textoSanitizado,
    const std::string& dicionarioSanitizado,
    char filtroLetra = '\0'
);

#endif
