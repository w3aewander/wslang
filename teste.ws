// exemplo.ws
// Importando bibliotecas padrão do C/C++ e uma biblioteca externa
usar "<cmath>"
usar "<cstdio>"
//usar "matematica.h"

// // 1. Declaração usando seus 4 tipos nativos
// numero salario = 0
// numero bonus = 150.50
// letra categoria = 'A'
// palavra funcionario = ""

// // 2. Entrada e saída padrão
// escrever("=== Sistema de Cálculo de Pagamento ===")
// escrever("Digite o primeiro nome do funcionário: ")
// ler(funcionario)

// escrever("Digite o salário base: ")
// ler(salario)

// // 3. Uso de função importada de <cmath> (sqrt) e controle de fluxo
// se (salario > 0) {
//     numero total = salario + bonus
//     numero raiz_bonus = sqrt(bonus) // Função da biblioteca C/C++

//     escrever("Funcionário: ", funcionario, " | Categoria: ", categoria)
//     escrever("Salário Final: R$ ", total)
//     escrever("Raiz do bônus (via cmath): ", raiz_bonus)
// } senao {
//     escrever("Erro: O salário deve ser maior que zero.")
// }

// // 4. Uso do tipo 'texto' (bytes brutos lidos de um arquivo)
// texto contrato = ler("contrato.txt")

// se (contrato.size() > 0) {
//     escrever("Arquivo 'contrato.txt' carregado com ", contrato.size(), " bytes.")
    
//     // Exemplo de loop percorrendo os primeiros bytes do arquivo
//     numero i = 0
//     enquanto (i < 5 e i < contrato.size()) {
//         escrever("Byte [", i, "]: ", contrato[i])
//         i = i + 1
//     }
// } senao {
//     escrever("Arquivo 'contrato.txt' não encontrado ou vazio.")
// }

numero n = 10
numero fib = 0

enquanto (n > 2) {
    fib = ( n - 2 ) + ( n - 1 )
    escrever("Fibonacci de ", n, " é: ", fib)
    n = n - 1
}   

//numero fib = ( n - 2 ) + ( n - 1 ) 
