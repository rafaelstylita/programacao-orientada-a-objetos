Termo TP2 – Programação Orientada a Objetos

Este projeto implementa um jogo inspirado no Termo, desenvolvido em Java,
como trabalho prático da disciplina de Programação Orientada a Objetos. O sistema
possui interface gráfica com Swing, controle de usuários, persistência de dados em
múltiplos formatos e sorteio randômico de palavras a partir de um dicionário.

Estrutura do Projeto:

Termo_TP2_POO
    estrutura/
        *.java              (arquivos fonte do projeto)
        lista.txt           (dicionário de palavras)
        arquivos/           (gerado em tempo de execução)
            DadosJogador.txt
            DadosJogador.csv
            DadosJogador.dat
    Makefile
    README.md

Requisitos:

    - Java JDK 11 ou superior
    - Sistema Linux ou WSL (Windows Subsystem for Linux)
    - Terminal com suporte a javac e java

Compilação e Execução:

Opção 1: Compilação manual via terminal

    A partir da pasta raiz do projeto (Termo_TP2_POO):

        cd estrutura
        javac *.java
        java JanelaLogin lista.txt

    Essa forma funciona em qualquer terminal Linux ou Ubuntu (incluindo WSL).

Opção 2: Compilação usando Makefile (recomendado)

    A partir da pasta raiz do projeto (Termo_TP2_POO):

        make

    Para executar o programa após a compilação:

        make run

    Para limpar os arquivos compilados (.class) e deixar o projeto “limpo”:

        make clean

    Caso o comando make não esteja disponível, instale com:

        sudo apt update
        sudo apt install make

Funcionalidades Implementadas:

    - Interface gráfica com Swing
    - Teclado virtual interativo
    - Sorteio randômico de palavras
    - Normalização de texto (remoção de acentos)
    - Cadastro e autenticação de jogadores
    - Persistência de dados em:
        - Arquivo binário (.dat)
        - Arquivo texto legível (.txt)
        - Arquivo CSV (.csv)
    - Histórico de estatísticas dos jogadores

Observações:

    - A pasta arquivos/ é criada automaticamente durante a execução
    - O jogo utiliza o arquivo lista.txt como dicionário base
    - O projeto pode ser compilado tanto manualmente quanto via Makefile,
      sem necessidade de alterações no código