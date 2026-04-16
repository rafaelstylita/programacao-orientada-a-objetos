/*  
    Rafael Stylita Duarte - 22.1.4021 
    Tiago Gomes da Silva - 19.2.4009
*/

import javax.swing.*;
import java.awt.*;

/*
  painel responsavel por mostrar a grade de letras do jogo
  ele controla as celulas, cores e textos exibidos para o usuario
  cada linha da grade representa uma tentativa de palavra
 */
public class GradePainel extends JPanel {

    // matriz de labels que representam as celulas da grade
    private JLabel[][] matrizCelulas;

    // quantidade de colunas e linhas da grade
    private int totalColunas;
    private int totalLinhas;

    /*
      construtor do painel da grade
      aqui a estrutura visual e criada e configurada
     */
    public GradePainel(int quantidadeLinhas, int quantidadeColunas) {

        // armazena as dimensoes da grade
        this.totalColunas = quantidadeColunas;
        this.totalLinhas = quantidadeLinhas;

        // define o layout em formato de grade
        setLayout(new GridLayout(quantidadeLinhas, quantidadeColunas, 6, 6));
        setBorder(BorderFactory.createEmptyBorder(18, 45, 18, 45));

        // inicializa a matriz de celulas
        matrizCelulas = new JLabel[quantidadeLinhas][quantidadeColunas];

        // cria cada celula individualmente
        for (int indiceLinha = 0; indiceLinha < quantidadeLinhas; indiceLinha++) {
            for (int indiceColuna = 0; indiceColuna < quantidadeColunas; indiceColuna++) {

                JLabel novaCelula = new JLabel("", SwingConstants.CENTER);
                novaCelula.setOpaque(true);
                novaCelula.setFont(new Font("Verdana", Font.BOLD, 32));
                novaCelula.setBorder(BorderFactory.createLineBorder(Color.GRAY));
                novaCelula.setForeground(Color.WHITE);

                // guarda a celula na matriz e adiciona ao painel
                matrizCelulas[indiceLinha][indiceColuna] = novaCelula;
                add(novaCelula);
            }
        }
    }

    /*
      define uma letra especifica em uma posicao da grade
      antes disso, verifica se os indices sao validos
     */
    public void setLetra(int linha, int coluna, String letra) {
        if (linha >= 0 && linha < totalLinhas
                && coluna >= 0 && coluna < totalColunas) {

            matrizCelulas[linha][coluna].setText(letra);
        }
    }

    /*
      retorna a palavra formada em uma linha da grade
      junta todas as letras daquela linha em uma String
     */
    public String getPalavra(int linha) {

        StringBuilder palavraMontada = new StringBuilder();

        for (JLabel celulaAtual : matrizCelulas[linha]) {
            palavraMontada.append(celulaAtual.getText());
        }

        return palavraMontada.toString();
    }

    /*
      aplica uma cor de fundo especifica a uma celula
      usado para indicar acerto, erro ou posicao correta
     */
    public void colorirCelula(int linha, int coluna, Color corCelula) {

        matrizCelulas[linha][coluna].setBackground(corCelula);
        matrizCelulas[linha][coluna].setForeground(Color.WHITE);
        matrizCelulas[linha][coluna].setBorder(
                BorderFactory.createLineBorder(corCelula)
        );
    }

    /*
      limpa apenas uma linha especifica da grade
      esse metodo e usado quando a palavra digitada nao existe
      assim o usuario pode tentar novamente na mesma linha
     */
    public void limparLinhaInvalida(int linhaParaLimpar) {

        for (int indiceColuna = 0; indiceColuna < totalColunas; indiceColuna++) {
            matrizCelulas[linhaParaLimpar][indiceColuna].setText("");
        }
    }

    /*
      limpa completamente a grade
      remove textos, cores e restaura o visual padrao das celulas
     */
    public void limpar() {

        for (JLabel[] linhaAtual : matrizCelulas) {
            for (JLabel celulaAtual : linhaAtual) {

                celulaAtual.setText("");
                celulaAtual.setBackground(null);
                celulaAtual.setForeground(Color.WHITE);
                celulaAtual.setBorder(
                        BorderFactory.createLineBorder(Color.GRAY)
                );
            }
        }
    }
}
