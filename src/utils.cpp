#include "../include/utils.hpp"
#include <iostream>
#include <fstream>

using namespace std;

void substituirAcentos(string& linha) {
    string comAcento[] = {"á","à","ã","â","ä","é","è","ê","ë","í","ì","î","ï","ó","ò","õ","ô","ö","ú","ù","û","ü","ç","Á","À","Ã","Â","Ä","É","È","Ê","Ë","Í","Ì","Î","Ï","Ó","Ò","Õ","Ô","Ö","Ú","Ù","Û","Ü","Ç"};
    string semAcento[] = {"a","a","a","a","a","e","e","e","e","i","i","i","i","o","o","o","o","o","u","u","u","u","c","a","a","a","a","a","e","e","e","e","i","i","i","i","o","o","o","o","o","u","u","u","u","c"};

    for (int i = 0; i < 46; i++) {
        size_t pos = 0;
        while ((pos = linha.find(comAcento[i], pos)) != string::npos) {
            linha.replace(pos, comAcento[i].length(), semAcento[i]);
            pos += semAcento[i].length();
        }
    }
}

string lerArquivoESanitizar(const string& caminho) {
    ifstream arquivo(caminho);

    if (!arquivo.is_open()) {
        cout << "[ERRO] Nao foi possivel abrir o arquivo: " << caminho << "\n";
        cout << "Verifique se ele esta na pasta correta!\n";
        return "";
    }

    string conteudo = "";
    string linha;

    while (getline(arquivo, linha)) {

        // tira acento antes de sanitizar, senao "acao" vira lixo
        substituirAcentos(linha);

        for (int i = 0; i < linha.length(); i++) {
            char c = linha[i];

            if (c >= 'A' && c <= 'Z') {
                c = c + 32;
            }

            if ((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == ' ') {
                conteudo += c;
            }
            else if (c == ',' || c == '.' || c == ';' || c == '!' || c == '?') {
                conteudo += ' ';
            }
        }
        conteudo += " ";
    }

    arquivo.close();
    return conteudo;
}