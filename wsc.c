#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cctype>

const char *EMBEDDED_RUNTIME = R"WS_RT(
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
const palavra COR_PISCAR   = "piscar";

// Converte o nome da cor para o código ANSI correspondente
inline const char* ws_obter_ansi_cor(const palavra& cor) {
    if (cor == "vermelho") return "\033[31m";
    if (cor == "verde")    return "\033[32m";
    if (cor == "amarelo")  return "\033[33m";
    if (cor == "azul")     return "\033[34m";
    if (cor == "magenta")  return "\033[35m";
    if (cor == "ciano")    return "\033[36m";
    if (cor == "branco")   return "\033[37m";
    if (cor == "piscar")   return "\033[5m";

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

)WS_RT";

typedef enum {
    TOK_EOF, TOK_USAR,
    TOK_TIPO_NUMERO, TOK_TIPO_LETRA, TOK_TIPO_PALAVRA, TOK_TIPO_TEXTO,
    TOK_LER, TOK_ESCREVER, TOK_ESCREVA_FMT,
    TOK_SE, TOK_SENAO, TOK_ENQUANTO, TOK_RETORNO,
    TOK_E, TOK_OU,
    TOK_IDENTIFICADOR, TOK_LIT_NUMERO, TOK_LIT_STRING, TOK_LIT_CHAR,
    TOK_SIMBOLO, TOK_NOVA_LINHA
} TokenType;

typedef struct { TokenType type; char lexeme[512]; } Token;
Token tokens[10000];
int token_count = 0;

TokenType check_keyword(const char *str) {
    if (strcmp(str, "usar") == 0)             return TOK_USAR;
    if (strcmp(str, "numero") == 0)           return TOK_TIPO_NUMERO;
    if (strcmp(str, "letra") == 0)            return TOK_TIPO_LETRA;
    if (strcmp(str, "palavra") == 0)          return TOK_TIPO_PALAVRA;
    if (strcmp(str, "texto") == 0)            return TOK_TIPO_TEXTO;
    if (strcmp(str, "ler") == 0)              return TOK_LER;
    if (strcmp(str, "escrever") == 0)         return TOK_ESCREVER;
    if (strcmp(str, "escrevaformatado") == 0) return TOK_ESCREVA_FMT;
    if (strcmp(str, "se") == 0)               return TOK_SE;
    if (strcmp(str, "senao") == 0)            return TOK_SENAO;
    if (strcmp(str, "enquanto") == 0)         return TOK_ENQUANTO;
    if (strcmp(str, "retornar") == 0)         return TOK_RETORNO;
    if (strcmp(str, "e") == 0)                return TOK_E;
    if (strcmp(str, "ou") == 0)               return TOK_OU;
    return TOK_IDENTIFICADOR;
}

void add_token(TokenType type, const char *lexeme) {
    tokens[token_count].type = type;
    strcpy(tokens[token_count].lexeme, lexeme);
    token_count++;
}

void tokenize(const char *src) {
    int i = 0;
    while (src[i] != '\0') {
        if (src[i] == '\n') { add_token(TOK_NOVA_LINHA, "\n"); i++; continue; }
        if (isspace(src[i])) { i++; continue; }
        if (src[i] == '/' && src[i+1] == '/') { while (src[i] != '\n' && src[i] != '\0') i++; continue; }
        if (isalpha(src[i]) || src[i] == '_') {
            char buf[512]; int b = 0;
            while (isalnum(src[i]) || src[i] == '_') buf[b++] = src[i++];
            buf[b] = '\0';
            add_token(check_keyword(buf), buf);
            continue;
        }
        if (isdigit(src[i])) {
            char buf[512]; int b = 0;
            while (isdigit(src[i]) || src[i] == '.') buf[b++] = src[i++];
            buf[b] = '\0';
            add_token(TOK_LIT_NUMERO, buf);
            continue;
        }
        if (src[i] == '"') {
            char buf[512]; int b = 0; i++;
            while (src[i] != '"' && src[i] != '\0') buf[b++] = src[i++];
            if (src[i] == '"') i++;
            buf[b] = '\0';
            add_token(TOK_LIT_STRING, buf);
            continue;
        }
        if (src[i] == '\'') {
            char buf[4] = { src[i+1], '\0' }; i += 3;
            add_token(TOK_LIT_CHAR, buf);
            continue;
        }
        char sym[2] = { src[i], '\0' };
        add_token(TOK_SIMBOLO, sym);
        i++;
    }
    add_token(TOK_EOF, "");
}

void generate_cpp(const char *out_path) {
    FILE *out = fopen(out_path, "w");
    fprintf(out, "#include \"ws_runtime.hpp\"\n");
    for (int i = 0; i < token_count; i++) {
        if (tokens[i].type == TOK_USAR) {
            if (tokens[i+1].type == TOK_LIT_STRING) {
                if (tokens[i+1].lexeme[0] == '<') fprintf(out, "#include %s\n", tokens[i+1].lexeme);
                else fprintf(out, "#include \"%s\"\n", tokens[i+1].lexeme);
            } else if (strcmp(tokens[i+1].lexeme, "<") == 0) {
                fprintf(out, "#include <");
                int j = i + 2;
                while (j < token_count && strcmp(tokens[j].lexeme, ">") != 0 && tokens[j].type != TOK_NOVA_LINHA)
                    fprintf(out, "%s", tokens[j++].lexeme);
                fprintf(out, ">\n");
            }
        }
    }
    fprintf(out, "\nint main() {\n");
    for (int i = 0; i < token_count; i++) {
        Token t = tokens[i];
        if (t.type == TOK_EOF) break;
        if (t.type == TOK_USAR) { while (i < token_count && tokens[i].type != TOK_NOVA_LINHA) i++; continue; }
        switch (t.type) {
            case TOK_NOVA_LINHA:  fprintf(out, ";\n"); break;
            case TOK_SE:          fprintf(out, "if "); break;
            case TOK_SENAO:       fprintf(out, "else "); break;
            case TOK_ENQUANTO:    fprintf(out, "while "); break;
            case TOK_RETORNO:     fprintf(out, "return "); break;
            case TOK_E:           fprintf(out, " && "); break;
            case TOK_OU:          fprintf(out, " || "); break;
            case TOK_ESCREVER:    fprintf(out, "ws_escrever"); break;
            case TOK_ESCREVA_FMT: fprintf(out, "ws_escrevaformatado"); break;
            case TOK_LER:
                if (i + 2 < token_count && tokens[i+2].type == TOK_LIT_STRING) fprintf(out, "ws_ler_arquivo");
                else fprintf(out, "ws_ler");
                break;
            case TOK_LIT_STRING:  fprintf(out, "\"%s\"", t.lexeme); break;
            case TOK_LIT_CHAR:    fprintf(out, "'%s'", t.lexeme); break;
            default:              fprintf(out, "%s ", t.lexeme); break;
        }
    }
    fprintf(out, "\nreturn 0;\n}\n");
    fclose(out);
}

int main(int argc, char **argv) {
    if (argc < 2) { printf("Uso: %s <arquivo.ws> [-o saida] [flags]\n", argv[0]); return 1; }
    const char *output_bin = "a.out";
    char extra_flags[1024] = "";
    for (int i = 2; i < argc; i++) {
        if (strcmp(argv[i], "-o") == 0 && i + 1 < argc) { output_bin = argv[++i]; }
        else { strcat(extra_flags, " "); strcat(extra_flags, argv[i]); }
    }
    FILE *f = fopen(argv[1], "rb");
    if (!f) { perror("Erro ao abrir .ws"); return 1; }
    fseek(f, 0, SEEK_END); long len = ftell(f); rewind(f);
    char *code = (char *)malloc(len + 1);
    fread(code, 1, len, f); code[len] = '\0'; fclose(f);

    FILE *rt = fopen("/tmp/ws_runtime.hpp", "w");
    fputs(EMBEDDED_RUNTIME, rt); fclose(rt);

    tokenize(code);
    generate_cpp("/tmp/ws_out.cpp");

    char cmd[2048];
    snprintf(cmd, sizeof(cmd), "g++ -std=c++17 -O2 /tmp/ws_out.cpp -I/tmp -I. %s -o %s", extra_flags, output_bin);
    int res = system(cmd);

    remove("/tmp/ws_runtime.hpp");
    remove("/tmp/ws_out.cpp");
    free(code);
    if (res == 0) printf("Compilado com sucesso: %s\n", output_bin);
    return res;
}
