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

using numero  = double;
using letra   = char;
using palavra = std::string;
using texto   = std::vector<uint8_t>;
using vazio   = void;

const palavra COR_PADRAO   = "padrao";
const palavra COR_VERMELHO = "vermelho";
const palavra COR_VERDE    = "verde";
const palavra COR_AMARELO  = "amarelo";
const palavra COR_AZUL     = "azul";
const palavra COR_MAGENTA  = "magenta";
const palavra COR_CIANO    = "ciano";
const palavra COR_BRANCO   = "branco";

inline const char* ws_obter_ansi_cor(const palavra& cor) {
    if (cor == "vermelho") return "\033[31m";
    if (cor == "verde")    return "\033[32m";
    if (cor == "amarelo")  return "\033[33m";
    if (cor == "azul")     return "\033[34m";
    if (cor == "magenta")  return "\033[35m";
    if (cor == "ciano")    return "\033[36m";
    if (cor == "branco")   return "\033[37m";
    return "\033[0m";
}

inline void limpartela() {
    std::cout << "\033[2J\033[H" << std::flush;
}

template<typename T>
void ws_escrever(const T& objeto, numero linha = -1, numero coluna = -1, const palavra& cor = "padrao") {
    if (linha > 0 && coluna > 0) {
        std::cout << "\033[" << static_cast<int>(linha) << ";" << static_cast<int>(coluna) << "H";
    } else if (linha > 0) {
        std::cout << "\033[" << static_cast<int>(linha) << ";1H";
    }
    bool mudou_cor = (cor != "padrao");
    if (mudou_cor) std::cout << ws_obter_ansi_cor(cor);
    std::cout << objeto;
    if (mudou_cor) std::cout << "\033[0m";
    if (linha <= 0 && coluna <= 0) std::cout << '\n';
    else std::cout.flush();
}

template<typename T>
auto ws_fmt_arg(const T& arg) { return arg; }
inline const char* ws_fmt_arg(const palavra& arg) { return arg.c_str(); }

template<typename... Args>
void ws_escrevaformatado(const palavra& formato, Args&&... args) {
    std::printf(formato.c_str(), ws_fmt_arg(std::forward<Args>(args))...);
    std::fflush(stdout);
}

template<typename T>
void ws_ler(T& var) {
    std::cin >> var;
}

inline texto ws_ler_arquivo(const palavra& caminho) {
    std::ifstream file(caminho, std::ios::binary | std::ios::ate);
    if (!file) return {};
    std::streamsize size = file.tellg();
    file.seekg(0, std::ios::beg);
    texto buffer(size);
    if (file.read(reinterpret_cast<char*>(buffer.data()), size)) return buffer;
    return {};
}

#endif
)WS_RT";

typedef enum {
    TOK_EOF, TOK_USAR,
    TOK_TIPO_NUMERO, TOK_TIPO_LETRA, TOK_TIPO_PALAVRA, TOK_TIPO_TEXTO, TOK_TIPO_VAZIO,
    TOK_LER, TOK_ESCREVER, TOK_ESCREVA_FMT,
    TOK_SE, TOK_SENAO, TOK_ENQUANTO, TOK_RETORNO, TOK_PARE, TOK_CONTINUE,
    TOK_E, TOK_OU,
    TOK_IDENTIFICADOR, TOK_LIT_NUMERO, TOK_LIT_STRING, TOK_LIT_CHAR,
    TOK_SIMBOLO, TOK_NOVA_LINHA
} TokenType;

typedef struct { TokenType type; char lexeme[512]; } Token;
Token tokens[10000];
int token_count = 0;

bool is_type_token(TokenType t) {
    return t == TOK_TIPO_NUMERO || t == TOK_TIPO_LETRA ||
           t == TOK_TIPO_PALAVRA || t == TOK_TIPO_TEXTO || t == TOK_TIPO_VAZIO;
}

TokenType check_keyword(const char *str) {
    if (strcmp(str, "usar") == 0)             return TOK_USAR;
    if (strcmp(str, "numero") == 0)           return TOK_TIPO_NUMERO;
    if (strcmp(str, "letra") == 0)            return TOK_TIPO_LETRA;
    if (strcmp(str, "palavra") == 0)          return TOK_TIPO_PALAVRA;
    if (strcmp(str, "texto") == 0)            return TOK_TIPO_TEXTO;
    if (strcmp(str, "vazio") == 0)            return TOK_TIPO_VAZIO;
    if (strcmp(str, "ler") == 0)              return TOK_LER;
    if (strcmp(str, "escrever") == 0)         return TOK_ESCREVER;
    if (strcmp(str, "escrevaformatado") == 0) return TOK_ESCREVA_FMT;
    if (strcmp(str, "se") == 0)               return TOK_SE;
    if (strcmp(str, "senao") == 0)            return TOK_SENAO;
    if (strcmp(str, "enquanto") == 0)         return TOK_ENQUANTO;
    if (strcmp(str, "retornar") == 0)         return TOK_RETORNO;
    if (strcmp(str, "retorne") == 0)          return TOK_RETORNO;
    if (strcmp(str, "pare") == 0)             return TOK_PARE;
    if (strcmp(str, "continue") == 0)         return TOK_CONTINUE;
    if (strcmp(str, "e") == 0)                return TOK_E;
    if (strcmp(str, "ou") == 0)               return TOK_OU;
    return TOK_IDENTIFICADOR;
}

void add_token(TokenType type, const char *lexeme) {
    if (token_count >= 10000) {
        fprintf(stderr, "Erro: Limite maximo de tokens excedido.\n");
        exit(1);
    }
    tokens[token_count].type = type;
    strcpy(tokens[token_count].lexeme, lexeme);
    token_count++;
}

void tokenize(const char *src) {
    int i = 0;
    while (src[i] != '\0') {
        if (src[i] == '\n') { add_token(TOK_NOVA_LINHA, "\n"); i++; continue; }
        if (isspace(src[i])) { i++; continue; }
        if (src[i] == '/' && src[i+1] == '/') {
            while (src[i] != '\n' && src[i] != '\0') i++;
            continue;
        }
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
        // Operadores compostos de 2 caracteres (<=, >=, ==, !=, +=, -=, *=, /=, &&, ||)
        if ((src[i] == '<' || src[i] == '>' || src[i] == '=' || src[i] == '!' ||
             src[i] == '+' || src[i] == '-' || src[i] == '*' || src[i] == '/') && src[i+1] == '=') {
            char sym[3] = { src[i], src[i+1], '\0' };
            add_token(TOK_SIMBOLO, sym);
            i += 2;
            continue;
        }
        if ((src[i] == '&' && src[i+1] == '&') || (src[i] == '|' && src[i+1] == '|')) {
            char sym[3] = { src[i], src[i+1], '\0' };
            add_token(TOK_SIMBOLO, sym);
            i += 2;
            continue;
        }
        char sym[2] = { src[i], '\0' };
        add_token(TOK_SIMBOLO, sym);
        i++;
    }
    add_token(TOK_EOF, "");
}

void emit_token(FILE *out, int i) {
    Token t = tokens[i];
    switch (t.type) {
        case TOK_NOVA_LINHA:  fprintf(out, ";\n"); break;
        case TOK_SE:          fprintf(out, "if "); break;
        case TOK_SENAO:       fprintf(out, "else "); break;
        case TOK_ENQUANTO:    fprintf(out, "while "); break;
        case TOK_RETORNO:     fprintf(out, "return "); break;
        case TOK_PARE:        fprintf(out, "break"); break;
        case TOK_CONTINUE:    fprintf(out, "continue"); break;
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

    bool is_func_token[10000] = {false};
    int brace_depth = 0;

    for (int i = 0; i < token_count; i++) {
        if (brace_depth == 0 && is_type_token(tokens[i].type) &&
            i + 2 < token_count && tokens[i+1].type == TOK_IDENTIFICADOR &&
            strcmp(tokens[i+2].lexeme, "(") == 0) {
            while (i < token_count) {
                is_func_token[i] = true;
                if (strcmp(tokens[i].lexeme, "{") == 0) brace_depth++;
                else if (strcmp(tokens[i].lexeme, "}") == 0) {
                    brace_depth--;
                    if (brace_depth == 0) break;
                }
                i++;
            }
        }
    }

    fprintf(out, "\n// --- Funcoes do Usuario ---\n");
    for (int i = 0; i < token_count; i++) {
        if (is_func_token[i]) {
            emit_token(out, i);
        }
    }

    fprintf(out, "\nint main() {\n");
    for (int i = 0; i < token_count; i++) {
        if (tokens[i].type == TOK_EOF) break;
        if (is_func_token[i]) continue;
        if (tokens[i].type == TOK_USAR) {
            while (i < token_count && tokens[i].type != TOK_NOVA_LINHA) i++;
            continue;
        }
        emit_token(out, i);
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
    size_t rb = fread(code, 1, len, f); (void)rb;
    code[len] = '\0'; fclose(f);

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
