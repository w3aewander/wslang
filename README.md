# WSLang (`.ws`)

Uma linguagem de programação compilada, minimalista e de propósito educacional, projetada para oferecer uma sintaxe limpa em português com **interoperabilidade nativa com bibliotecas C e C++** e **controle direto de interface no terminal**.

O compilador **`wsc`** segue a filosofia **"baterias incluídas"**: todo o *runtime* padrão é embutido no próprio binário do compilador, eliminando dependências de arquivos externos no projeto.

---

## Principais Características

* **Sintaxe Enxuta em Português:** Poucas palavras reservadas e curva de aprendizado imediata.
* **Compilação Nativa via Transpilação:** O `wsc` transpila o código `.ws` para C++17 moderno e gera executáveis binários nativos de alto desempenho.
* **Interoperabilidade Direta com C/C++:** Importe cabeçalhos padrão (`<cmath>`, `<cstdio>`) ou bibliotecas estáticas próprias (`.a` / `.lib`) sem necessidade de *bindings* ou FFI complexo.
* **Terminal TUI Nativo:** Suporte embutido para posicionamento de cursor (`linha`, `coluna`), limpeza de tela e cores ANSI sem dependências externas como `ncurses`.
* **Binário Único ("Baterias Incluídas"):** O compilador `wsc` gera e limpa seu próprio *runtime* em tempo de compilação.

---

## Instalação e Compilação do `wsc`

### Pré-requisitos
* Sistema Linux (ou WSL)
* Compilador `g++` com suporte a C++17

### Compilando o compilador `wsc`
```bash
g++ -x c++ -O2 wsc.c -o wsc
```

### Instalação Global (Opcional)
Para executar o `wsc` a partir de qualquer diretório do sistema:
```bash
sudo cp wsc /usr/local/bin/
```

---

## Como Compilar Programas `.ws`

```bash
# Compilação básica
wsc programa.ws -o programa

# Compilação vinculando bibliotecas estáticas C/C++ (.a)
wsc programa.ws -I./include -L./libs -lminhalib -o programa

# Executando o binário gerado
./programa
```

---

## Sistema de Tipos

A WSLang possui 5 tipos fundamentais com semântica bem definida:

| Tipo `.ws` | Mapeamento Interno | Descrição e Semântica |
| :--- | :--- | :--- |
| **`numero`** | `double` | Representa qualquer valor numérico (inteiro ou ponto flutuante). |
| **`letra`** | `char` | Representa um único caractere (ex: `'A'`). |
| **`palavra`** | `std::string` | Cadeia de caracteres em memória para manipulação de strings. |
| **`texto`** | `std::vector<uint8_t>` | Buffer bruto de bytes lidos diretamente de arquivos no disco. |
| **`vazio`** | `void` | Utilizado como retorno de funções que não devolvem valores. |

---

## Palavras Reservadas e Operadores

* **Importação:** `usar`
* **Tipos:** `numero`, `letra`, `palavra`, `texto`, `vazio`
* **Entrada e Saída:** `ler`, `escrever`, `escrevaformatado`, `limpartela`
* **Controle de Fluxo:** `se`, `senao`, `enquanto`, `pare`, `continue`, `retornar` (ou `retorne`)
* **Operadores Lógicos:** `e` (`&&`), `ou` (`||`)
* **Operadores Relacionais e Aritméticos:** `+`, `-`, `*`, `/`, `=`, `==`, `!=`, `<`, `<=`, `>`, `>=`, `+=`, `-=`, `*=`, `/=`

---

## Entrada e Saída (I/O) e Controle de Terminal

### 1. `escrever(objeto, linha, coluna, cor)`
Exibe qualquer tipo primitivo na tela. Os parâmetros `linha`, `coluna` e `cor` são **opcionais** (padrão: `-1`, `-1`, `"padrao"`).

* **Cores suportadas (string ou constante):**
  * `"padrao"` (`COR_PADRAO`)
  * `"vermelho"` (`COR_VERMELHO`)
  * `"verde"` (`COR_VERDE`)
  * `"amarelo"` (`COR_AMARELO`)
  * `"azul"` (`COR_AZUL`)
  * `"magenta"` (`COR_MAGENTA`)
  * `"ciano"` (`COR_CIANO`)
  * `"branco"` (`COR_BRANCO`)

```text
escrever("Mensagem comum com quebra de linha")
escrever("Texto posicionado e colorido", 5, 10, COR_CIANO)
```

### 2. `escrevaformatado(formato, argumentos...)`
Saída formatada compatível com o padrão `printf` da linguagem C.

> **⚠️ Importante sobre formatação de `numero`:**
> Como o tipo `numero` é representado internamente como `double`, **não utilize `%d`** diretamente (o que causaria leitura incorreta de registradores). Utilize **`%g`** (formatação limpa sem zeros à direita), **`%.0f`** (para inteiros) ou faça cast explícito `(int)variavel`.

```text
palavra item = "Teclado"
numero preco = 149.90
escrevaformatado("Produto: %s | Preço: R$ %.2f\n", item, preco)
```

### 3. `ler(destino)`
Adapta-se automaticamente ao argumento recebido:
* **Com variável (`ler(x)`):** Lê dados da entrada padrão (teclado).
* **Com caminho de arquivo (`ler("dados.txt")`):** Lê o arquivo em modo binário e retorna um `texto` (`std::vector<uint8_t>`).

### 4. `limpartela()`
Limpa o terminal e reposiciona o cursor na linha 1, coluna 1 utilizando sequências ANSI.

---

## Exemplos de Código

### Exemplo 1: Fibonacci Recursivo (`fib.ws`)
```text
usar <cmath>
usar <cstdio>

numero fib(numero n) {
    se (n <= 1) {
        retornar n
    } senao {
        retornar fib(n - 1) + fib(n - 2)
    }
}

numero n = 0
escrever("=== Cálculo de Fibonacci ===")
escrever("Digite um número inteiro positivo: ")
ler(n)
escrevaformatado("Fibonacci de %g é %g\n", n, fib(n))
```

### Exemplo 2: Interface no Terminal e Laços (`painel.ws`)
```text
vazio exibir_cabecalho() {
    limpartela()
    escrever("=== PAINEL DE MONITORAMENTO ===", 2, 5, COR_CIANO)
}

exibir_cabecalho()

numero contador = 0
enquanto (contador < 10) {
    contador = contador + 1
    se (contador == 3) {
        continue
    }
    se (contador > 7) {
        pare
    }
    escrevaformatado("Processando lote: %g\n", contador)
}
```

### Exemplo 3: Leitura de Bytes de Arquivo (`leitor.ws`)
```text
texto arquivo = ler("README.md")

se (arquivo.size() > 0) {
    escrevaformatado("Arquivo carregado com %g bytes.\n", (numero)arquivo.size())
} senao {
    escrever("Arquivo não encontrado.", -1, -1, COR_VERMELHO)
}
```

---

## Autor

Desenvolvido por **Wanderlei Silva do Carmo**.
