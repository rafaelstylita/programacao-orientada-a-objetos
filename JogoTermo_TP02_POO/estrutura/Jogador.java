/*  
    Rafael Stylita Duarte - 22.1.4021 
    Tiago Gomes da Silva - 19.2.4009
*/

import java.io.Serializable;

/*
  classe que representa um jogador dentro do sistema
  guarda dados de acesso e estatisticas relacionadas ao jogo
 */
public class Jogador implements Serializable {

    // objeto que concentra todas as estatisticas do jogador
    private final RegistroEstatisticas dadosEstatisticas;

    // informacoes basicas de acesso
    private final String nomeUsuario;
    private final String senhaUsuario;

    // controle de versao para serializacao
    private static final long serialVersionUID = 2L;

    /*
      cria um novo jogador com estatisticas iniciais zeradas
     */
    public Jogador(String login, String senha) {
        this.dadosEstatisticas = new RegistroEstatisticas();
        this.nomeUsuario = login;
        this.senhaUsuario = senha;
    }

    /*
      classe interna responsavel por armazenar dados de desempenho
      separa a logica de estatisticas do restante da classe jogador
     */
    public static class RegistroEstatisticas implements Serializable {

        private int melhorSequencia = 0;
        private int totalPartidas = 0;
        private int quantidadeDerrotas = 0;
        private int quantidadeVitorias = 0;
        private int sequenciaAtual = 0;

        /*
          atualiza as estatisticas com base no resultado da partida
         */
        public void computarResultado(boolean venceu) {

            totalPartidas++;

            if (venceu) {
                quantidadeVitorias++;
                sequenciaAtual++;

                if (sequenciaAtual > melhorSequencia) {
                    melhorSequencia = sequenciaAtual;
                }

            } else {
                quantidadeDerrotas++;
                sequenciaAtual = 0;
            }
        }

        // metodos de acesso para as estatisticas
        public int getStreak() { return sequenciaAtual; }
        public int getDerrotas() { return quantidadeDerrotas; }
        public int getRecorde() { return melhorSequencia; }
        public int getTotal() { return totalPartidas; }
        public int getVitorias() { return quantidadeVitorias; }
    }

    /*
      registra uma derrota para o jogador
     */
    public void registrarDerrota() {
        dadosEstatisticas.computarResultado(false);
    }

    /*
      registra uma vitoria para o jogador
      o parametro tentativas pode ser usado futuramente
     */
    public void registrarVitoria(int tentativas) {
        dadosEstatisticas.computarResultado(true);
    }

    // metodos de acesso aos dados do jogador
    public RegistroEstatisticas getEstatisticas() { return dadosEstatisticas; }
    public String getUsername() { return nomeUsuario; }
    public String getPassword() { return senhaUsuario; }
}
