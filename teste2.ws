usar <cstdio>
usar <cmath>

palavra nome=""
numero idade=0.0
numero peso=0.0
numero altura=0.0
numero imc=0.0


escrever("Qual o seu seu nome:")
ler(nome)

escrever("Qual a sua idade? ")
ler(idade)

escrever("Qual a sua altura? ")
ler(altura)

escrever("Qual o seu peso? ")
ler(peso)

escrever("Já tenho tudo que preciso para gerar seu")
escrever("Índice de Massa Corpórea - IMC ")

imc = peso / pow(altura, 2)

escrever("Seu IMC é")
escrever(imc) 

