/*  
    Rafael Stylita Duarte - 22.1.4021 
    Tiago Gomes da Silva - 19.2.4009
*/

import java.io.*;
import java.util.HashMap;
import java.util.Map;

/*
 classe responsavel por salvar e recuperar os dados dos jogadores
 cuida da persistencia e da validacao de acesso
 */
public class SalvarProgresso {

    private static final String PASTA_DADOS = "arquivos";
    private static final String ARQUIVO_TEXTO = PASTA_DADOS + "/DadosJogador.txt";
    private static final String ARQUIVO_BINARIO = PASTA_DADOS + "/DadosJogador.dat";
    private static final String ARQUIVO_CSV = PASTA_DADOS + "/DadosJogador.csv";

    private Map<String, Jogador> jogadores;

    public SalvarProgresso() {
        prepararPastas();
        jogadores = carregarDados();
    }

    /*
     cria a pasta de dados caso ainda nao exista
     */
    private void prepararPastas() {
        File pasta = new File(PASTA_DADOS);
        if (!pasta.exists()) {
            pasta.mkdirs();
        }
    }

    /*
     tenta recuperar os dados salvos anteriormente
     se nao encontrar nada retorna um mapa vazio
     */
    @SuppressWarnings("unchecked")
    private Map<String, Jogador> carregarDados() {

        File arquivo = new File(ARQUIVO_BINARIO);
        if (!arquivo.exists()) return new HashMap<>();

        try (ObjectInputStream leitor = new ObjectInputStream(new FileInputStream(arquivo))) {
            return (Map<String, Jogador>) leitor.readObject();
        } catch (Exception erro) {
            return new HashMap<>();
        }
    }

    /*
     salva os dados atuais nos tres formatos
     */
    public void salvarJogador() {

        gerarTxt();
        gerarCsv();

        try (ObjectOutputStream gravador = new ObjectOutputStream(new FileOutputStream(ARQUIVO_BINARIO))) {
            gravador.writeObject(jogadores);
        } catch (IOException erro) {
            System.err.println("erro ao salvar dados");
        }
    }

    /*
     gera um arquivo csv com dados basicos dos jogadores
     */
    private void gerarCsv() {
        try (PrintWriter writer = new PrintWriter(new FileWriter(ARQUIVO_CSV))) {

            writer.println("id,total,vitorias,derrotas,streak,recorde");

            for (Jogador jogador : jogadores.values()) {
                Jogador.RegistroEstatisticas estat = jogador.getEstatisticas();

                writer.printf(
                    "%s,%d,%d,%d,%d,%d%n",
                    jogador.getUsername(),
                    estat.getTotal(),
                    estat.getVitorias(),
                    estat.getDerrotas(),
                    estat.getStreak(),
                    estat.getRecorde()
                );
            }
        } catch (IOException erro) {
            erro.printStackTrace();
        }
    }

    /*
     gera um relatorio em texto simples para leitura humana
     */
    private void gerarTxt() {
        try (BufferedWriter escritor = new BufferedWriter(new FileWriter(ARQUIVO_TEXTO))) {

            escritor.write("relatorio de jogadores\n");

            for (Jogador jogador : jogadores.values()) {
                Jogador.RegistroEstatisticas estat = jogador.getEstatisticas();

                escritor.write(
                    jogador.getUsername() +
                    " vitorias " + estat.getVitorias() +
                    " derrotas " + estat.getDerrotas() +
                    " recorde " + estat.getRecorde() + "\n"
                );
            }
        } catch (IOException erro) {
            erro.printStackTrace();
        }
    }

    /*
     cria um novo jogador caso o login ainda nao exista
     */
    public boolean registrarNovo(String login, String senha) {

        if (jogadores.containsKey(login)) return false;

        jogadores.put(login, new Jogador(login, senha));
        salvarJogador();
        return true;
    }

    /*
     verifica se login e senha correspondem a um jogador salvo
     */
    public Jogador validarAcesso(String login, String senha) {

        Jogador encontrado = jogadores.get(login);

        if (encontrado != null && encontrado.getPassword().equals(senha)) {
            return encontrado;
        }

        return null;
    }
}
