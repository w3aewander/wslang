#ifndef WS_RUNTIME_HPP
#define WS_RUNTIME_HPP

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdint>
#include <cstdio>

// Mapeamento dos tipos da linguagem .ws
using numero  = double;
using letra   = char;
using palavra = std::string;
using texto   = std::vector<uint8_t>;

// Constantes de cores prontas para uso no .ws
const palavra COR_PADRAO   = "padrao";
const palavra COR_VERMELHO = "vermelho";
const palavra COR_VERDE    = "verde";
const palavra COR_AMARELO  = "amarelo";
const palavra COR_AZUL     = "azul";
const palavra COR_MAGENTA  = "magenta";
const palavra COR_CIANO    = "ciano";
const palavra COR_BRANCO   = "branco";

// Converte o nome da cor para o código ANSI correspondente
inline const char* ws_obter_ansi_cor(const palavra& cor) {
    if (cor == "vermelho") return "\033[31m";
    if (cor == "verde")    return "\033[32m";
    if (cor == "amarelo")  return "\033[33m";
    if (cor == "azul")     return "\033[34m";
    if (cor == "magenta")  return "\033[35m";
    if (cor == "ciano")    return "\033[36m";
    if (cor == "branco")   return "\033[37m";
    return "\033[0m"; // padrao
}

// Comando 'escrever(objeto, linha, coluna, cor)' com valores padrão
template<typename T>
void ws_escrever(const T& objeto, numero linha = -1, numero coluna = -1, const palavra& cor = "padrao") {
    // Posiciona o cursor se linha e coluna forem informadas (> 0)
    if (linha > 0 && coluna > 0) {
        std::cout << "\033[" << static_cast<int>(linha) << ";" << static_cast<int>(coluna) << "H";
    } else if (linha > 0) {
        std::cout << "\033[" << static_cast<int>(linha) << ";1H";
    }

    // Aplica cor se for diferente da padrão
    bool mudou_cor = (cor != "padrao");
    if (mudou_cor) {
        std::cout << ws_obter_ansi_cor(cor);
    }

    std::cout << objeto;

    // Reseta a cor para não vazar para as próximas linhas do terminal
    if (mudou_cor) {
        std::cout << "\033[0m";
    }

    // Só quebra a linha automaticamente se não estiver posicionando via coordenadas fixas
    if (linha <= 0 && coluna <= 0) {
        std::cout << '\n';
    } else {
        std::cout.flush();
    }
}

// Auxiliar para converter 'palavra' (std::string) para const char* no printf
template<typename T>
auto ws_fmt_arg(const T& arg) { return arg; }
inline const char* ws_fmt_arg(const palavra& arg) { return arg.c_str(); }

// Comando 'escrevaformatado(formato, args...)' estilo printf do C
template<typename... Args>
void ws_escrevaformatado(const palavra& formato, Args&&... args) {
    std::printf(formato.c_str(), ws_fmt_arg(std::forward<Args>(args))...);
    std::fflush(stdout);
}

// Comando 'ler' para entrada padrão
template<typename T>
void ws_ler(T& var) {
    std::cin >> var;
}

// Comando 'ler' para arquivos (retorna 'texto' como bytes brutos)
inline texto ws_ler_arquivo(const palavra& caminho) {
    std::ifstream file(caminho, std::ios::binary | std::ios::ate);
    if (!file) return {};
    std::streamsize size = file.tellg();
    file.seekg(0, std::ios::beg);
    texto buffer(size);
    if (file.read(reinterpret_cast<char*>(buffer.data()), size)) {
        return buffer;
    }
    return {};
}

inline void limpartela() {
    std::cout << "\033[2J\033[H" << std::flush;
}


#endif

