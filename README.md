# Documentação Rápida — WSLang (`.ws`)

## 1. Tipos Nativos e Mapeamento Interno

| Tipo `.ws` | Tipo Interno (C++) | Descrição |
| :--- | :--- | :--- |
| `numero` | `double` | Qualquer valor numérico (inteiro ou decimal). |
| `letra` | `char` | Um único caractere (ex: `'A'`). |
| `palavra` | `std::string` | Cadeia de caracteres em memória (ex: `"Olá"`). |
| `texto` | `std::vector<uint8_t>` | Buffer bruto de bytes lidos de arquivos. |

## 2. Entrada e Saída (I/O)
* **`escrever(objeto, linha, coluna, cor)`**: Exibe o valor na tela. Os parâmetros `linha`, `coluna` e `cor` são opcionais (padrão: `-1`, `-1`, `"padrao"`).
  * *Cores disponíveis:* `"padrao"`, `"vermelho"`, `"verde"`, `"amarelo"`, `"azul"`, `"magenta"`, `"ciano"`, `"branco"` (ou constantes `COR_VERDE`, `COR_CIANO`, etc.).
* **`escrevaformatado(formato, args...)`**: Formatação no padrão `printf` do C.
  * **⚠️ Regra de Formatação para `numero`:** Como todo `numero` é `double` internamente, **nunca use `%d`** diretamente (gera lixo de memória). Use **`%g`** (formato inteligente sem zeros à direita), **`%.0f`** (para inteiros) ou faça cast explícito `(int)variavel`.
* **`ler(variavel)`**: Lê entrada do teclado para `numero`, `letra` ou `palavra`.
* **`ler("caminho/arquivo")`**: Lê um arquivo em modo binário e retorna um `texto` (`vector<uint8_t>`).
* **`limpartela()`**: Limpa o terminal e posiciona o cursor no topo (`1,1`).

## 3. Controle de Fluxo e Operadores
* **Condicionais:** `se (condicao) { ... } senao { ... }`
* **Repetição:** `enquanto (condicao) { ... }`
* **Lógicos:** `e` (`&&`), `ou` (`||`)
* **Importação C/C++:** `usar <biblioteca>` ou `usar "arquivo.h"`

## 4. Compilação (`wsc`)
O compilador `wsc` possui o runtime embutido ("baterias incluídas") e depende apenas do `g++` instalado no sistema:
```bash
# Compilação simples
wsc programa.ws -o programa

# Compilação vinculando biblioteca estática (.a)
wsc programa.ws -L. -lminhalib -o programa
```

