#ifndef LEVENSHTEIN_HPP
#define LEVENSHTEIN_HPP

#include <string>
#include "../include/tabela_hash.hpp"

struct Sugestao
{
    std::string palavra;
    int distancia;
};

int calcularDistancia(const std::string &a, const std::string &b);

void sugerirCorrecoes(
    const std::string &textoSanitizado,
    const std::string &dicionarioSanitizado,
    char filtroLetra = '\0');

#endif
