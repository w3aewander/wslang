#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef enum {
    TOK_EOF,
    TOK_USAR,
    TOK_TIPO_NUMERO, TOK_TIPO_LETRA, TOK_TIPO_PALAVRA, TOK_TIPO_TEXTO,
    TOK_LER, TOK_ESCREVER,
    TOK_SE, TOK_SENAO, TOK_ENQUANTO, TOK_RETORNO,
    TOK_IDENTIFICADOR,
    TOK_LIT_NUMERO, TOK_LIT_STRING, TOK_LIT_CHAR,
    TOK_SIMBOLO
} TokenType;

typedef struct {
    TokenType type;
    char lexeme[256];
    int line;
} Token;

TokenType check_keyword(const char *str) {
    if (strcmp(str, "usar") == 0)     return TOK_USAR;
    if (strcmp(str, "numero") == 0)   return TOK_TIPO_NUMERO;
    if (strcmp(str, "letra") == 0)    return TOK_TIPO_LETRA;
    if (strcmp(str, "palavra") == 0)  return TOK_TIPO_PALAVRA;
    if (strcmp(str, "texto") == 0)    return TOK_TIPO_TEXTO;
    if (strcmp(str, "ler") == 0)      return TOK_LER;
    if (strcmp(str, "escrever") == 0) return TOK_ESCREVER;
    if (strcmp(str, "se") == 0)       return TOK_SE;
    if (strcmp(str, "senao") == 0)    return TOK_SENAO;
    if (strcmp(str, "enquanto") == 0) return TOK_ENQUANTO;
    if (strcmp(str, "retornar") == 0) return TOK_RETORNO;
    return TOK_IDENTIFICADOR;
}

void tokenize(const char *src) {
    int i = 0, line = 1;
    while (src[i] != '\0') {
        if (isspace(src[i])) {
            if (src[i] == '\n') line++;
            i++;
            continue;
        }
        // Comentários de linha (//)
        if (src[i] == '/' && src[i+1] == '/') {
            while (src[i] != '\n' && src[i] != '\0') i++;
            continue;
        }
        // Identificadores e Palavras Reservadas
        if (isalpha(src[i]) || src[i] == '_') {
            char buf[256];
            int b = 0;
            while (isalnum(src[i]) || src[i] == '_') buf[b++] = src[i++];
            buf[b] = '\0';
            TokenType t = check_keyword(buf);
            printf("[Linha %d] Token: %d | Lexema: '%s'\n", line, t, buf);
            continue;
        }
        // Números (inteiros e decimais)
        if (isdigit(src[i])) {
            char buf[256];
            int b = 0;
            while (isdigit(src[i]) || src[i] == '.') buf[b++] = src[i++];
            buf[b] = '\0';
            printf("[Linha %d] NUMERO | Lexema: '%s'\n", line, buf);
            continue;
        }
        // Strings ("palavra")
        if (src[i] == '"') {
            char buf[256];
            int b = 0;
            i++; // pula aspas inicial
            while (src[i] != '"' && src[i] != '\0') buf[b++] = src[i++];
            if (src[i] == '"') i++;
            buf[b] = '\0';
            printf("[Linha %d] STRING | Lexema: \"%s\"\n", line, buf);
            continue;
        }
        // Caractere ('letra')
        if (src[i] == '\'') {
            char ch = src[i+1];
            i += 3; // pula 'c'
            printf("[Linha %d] CHAR | Lexema: '%c'\n", line, ch);
            continue;
        }
        // Símbolos gerais (=, +, (, ), {, }, etc.)
        printf("[Linha %d] SIMBOLO | Lexema: '%c'\n", line, src[i]);
        i++;
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Uso: %s <arquivo.ws>\n", argv[0]);
        return 1;
    }
    FILE *f = fopen(argv[1], "rb");
    if (!f) { perror("Erro ao abrir arquivo"); return 1; }
    fseek(f, 0, SEEK_END);
    long len = fseek(f, 0, SEEK_END) ? 0 : ftell(f);
    rewind(f);
    char *code = malloc(len + 1);
    fread(code, 1, len, f);
    code[len] = '\0';
    fclose(f);

    tokenize(code);
    free(code);
    return 0;
}

