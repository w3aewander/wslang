usar <cstdlib>

numero status = system("clear")

escrever("===", 2, 14, "piscar")
escrever("TESTE DE INTERFACE (.WS)", 2, 18, "amarelo")
escrever("===", 2, 43, "piscar")

escrever("Compilador e Runtime atualizados!", 4, 15, COR_VERDE)

palavra projeto = "WSLang"
numero versao = 1.2

escrever("", 6, 1)
escrevaformatado("Projeto: %s | Versao: %.1f\n", projeto, versao)
escrevaformatado("Desenvolvedor: %s\n", "Wanderlei Silva do Carmo")
