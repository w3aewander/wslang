usar "<cmath>"
usar "<cstdio>"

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


n = 1
enquanto (1) {
    
    escrevaformatado("Fibonacci de %g é %g\n", n, fib(n))
    n = n + 1

    se (n > 10) {
        //escrever("Número fora do intervalo permitido (2 a 10).")
        pare
    }   
}   
