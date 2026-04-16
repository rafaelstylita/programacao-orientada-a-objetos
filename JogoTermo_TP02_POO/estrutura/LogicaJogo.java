/*  
    Rafael Stylita Duarte - 22.1.4021 
    Tiago Gomes da Silva - 19.2.4009
*/

import java.util.HashMap;
import java.util.Map;

/*
  classe que contem a logica principal do jogo termo
  compara a tentativa do jogador com a palavra secreta
  e gera o resultado que sera usado para colorir a interface
 */
public class LogicaJogo {

    /*
      enum que representa o resultado de cada letra da tentativa
      indica se a letra esta certa no lugar errado ou inexistente
     */
    public enum FeedbackTipo {
        POSICAO_EXATA,     // verde
        POSICAO_INCORRETA, // amarelo
        NAO_EXISTE         // cinza
    }

    /*
      objeto que representa o resultado completo de uma jogada
      guarda os indicadores de cada letra e se houve vitoria
     */
    public static final class RespostaJogada {

        private final boolean venceu;
        private final FeedbackTipo[] resultadoLetras;

        public RespostaJogada(FeedbackTipo[] indicadoresRecebidos) {
            this.resultadoLetras = indicadoresRecebidos;
            this.venceu = verificarVitoria(indicadoresRecebidos);
        }

        /*
          verifica se todas as letras estao na posicao correta
         */
        private boolean verificarVitoria(FeedbackTipo[] indicadores) {

            for (FeedbackTipo feedbackAtual : indicadores) {
                if (feedbackAtual != FeedbackTipo.POSICAO_EXATA) {
                    return false;
                }
            }
            return true;
        }

        public FeedbackTipo[] getIndicadores() { return resultadoLetras; }
        public boolean isVenceu() { return venceu; }
    }

    /*
      analisa a tentativa do jogador comparando com a palavra secreta
      retorna um objeto com o resultado de cada letra
     */
    public RespostaJogada analisar(String tentativa, String secreta) {

        int tamanhoPalavra = secreta.length();
        FeedbackTipo[] mapaResultado = new FeedbackTipo[tamanhoPalavra];

        // mapa que controla a quantidade de letras disponiveis
        Map<Character, Integer> letrasDisponiveis = new HashMap<>();

        // primeiro passo identifica letras na posicao correta
        for (int indice = 0; indice < tamanhoPalavra; indice++) {

            char letraSecreta = secreta.charAt(indice);

            if (tentativa.charAt(indice) == letraSecreta) {
                mapaResultado[indice] = FeedbackTipo.POSICAO_EXATA;
            } else {
                letrasDisponiveis.put(
                        letraSecreta,
                        letrasDisponiveis.getOrDefault(letraSecreta, 0) + 1
                );
            }
        }

        // segundo passo identifica letras fora de posicao ou inexistentes
        for (int indice = 0; indice < tamanhoPalavra; indice++) {

            // ignora letras ja marcadas como corretas
            if (mapaResultado[indice] != null) {
                continue;
            }

            char letraTentativa = tentativa.charAt(indice);
            int quantidadeRestante =
                    letrasDisponiveis.getOrDefault(letraTentativa, 0);

            if (quantidadeRestante > 0) {
                mapaResultado[indice] = FeedbackTipo.POSICAO_INCORRETA;
                letrasDisponiveis.put(
                        letraTentativa,
                        quantidadeRestante - 1
                );
            } else {
                mapaResultado[indice] = FeedbackTipo.NAO_EXISTE;
            }
        }

        return new RespostaJogada(mapaResultado);
    }
}
