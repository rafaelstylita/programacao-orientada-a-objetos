/*  
    Rafael Stylita Duarte - 22.1.4021 
    Tiago Gomes da Silva - 19.2.4009
*/

import javax.swing.*;
import java.awt.*;
import java.awt.event.*;
import java.io.IOException;
import java.util.ArrayList;
import java.util.List;

/*
  janela principal do jogo termo
  controla a interface o fluxo das rodadas e a interacao do jogador
 */
public class Main extends JFrame {

    // configuracoes fixas do jogo
    public static final int LIMITE_RODADAS = 6;
    public static final int LARGURA_PALAVRA = 5;

    // cores usadas no jogo
    public static final Color CINZA = new Color(110, 115, 118);
    public static final Color CINZA_TECLADO = new Color(50, 50, 55);
    public static final Color VERDE = new Color(100, 165, 95);
    public static final Color AMARELO = new Color(195, 175, 80);

    // estado atual da partida
    private String palavraAlvoAtual;
    private int posicaoCursor = 0;
    private int tentativaAtual = 0;

    // componentes principais do sistema
    private SalvarProgresso gestorDados;
    private GradePainel painelGrade;
    private TecladoPainel painelTeclado;
    private Jogador jogadorAtual;

    // listas de palavras
    private List<String> palavrasValidas;
    private List<String> dicionarioCompleto;

    // controle de tempo e informacoes
    private long inicioPartida;
    private JLabel labelTentativas;
    private JLabel labelRelogio;
    private Timer cronometro;
    private boolean modoEscuroAtivo = true;

    /*
      construtor principal do jogo
      recebe jogador gestor e caminho do banco de palavras
     */
    public Main(Jogador jogador, SalvarProgresso gestor, String caminhoPalavras) {
        super("Termo - " + jogador.getUsername());
        this.jogadorAtual = jogador;
        this.gestorDados = gestor;

        prepararInterface();
        carregarDados(caminhoPalavras);
        configurarEventos();
        novaRodada();
    }

    /*
      cria e organiza todos os componentes da interface
     */
    private void prepararInterface() {

        setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        setSize(650, 850);
        setLayout(new BorderLayout());

        // painel superior com botoes e informacoes
        JPanel painelTopo = new JPanel(new GridLayout(2, 1));
        painelTopo.setBackground(new Color(25, 25, 30));

        JPanel painelAcoes = new JPanel(new FlowLayout());
        painelAcoes.setOpaque(false);

        JButton botaoNovoJogo =
                criarBotaoEstilizado("Novo Jogo", new Color(65, 120, 170));
        botaoNovoJogo.addActionListener(evento -> novaRodada());

        JButton botaoEstatisticas =
                criarBotaoEstilizado("Dados", new Color(65, 120, 170));
        botaoEstatisticas.addActionListener(evento -> mostrarEstatisticas());

        JButton botaoSair =
                criarBotaoEstilizado("Sair", new Color(170, 40, 40));
        botaoSair.addActionListener(evento -> fecharAplicativo());

        painelAcoes.add(botaoNovoJogo);
        painelAcoes.add(botaoEstatisticas);
        painelAcoes.add(botaoSair);

        labelTentativas = new JLabel("", SwingConstants.CENTER);
        labelTentativas.setForeground(Color.WHITE);

        labelRelogio = new JLabel("00:00", SwingConstants.CENTER);
        labelRelogio.setForeground(Color.WHITE);

        painelTopo.add(painelAcoes);
        painelTopo.add(labelTentativas);

        add(painelTopo, BorderLayout.NORTH);

        // painel central com a grade
        painelGrade = new GradePainel(LIMITE_RODADAS, LARGURA_PALAVRA);
        add(painelGrade, BorderLayout.CENTER);

        // painel inferior com o teclado
        painelTeclado = new TecladoPainel(this::processarEntrada);
        add(painelTeclado, BorderLayout.SOUTH);

        DarkModeManager.applyDarkMode(this, modoEscuroAtivo);
    }

    /*
      cria botoes padronizados usados na interface
     */
    private JButton criarBotaoEstilizado(String textoBotao, Color corFundo) {

        JButton botao = new JButton(textoBotao);
        botao.setBackground(corFundo);
        botao.setForeground(Color.WHITE);
        botao.setFocusPainted(false);
        botao.setFont(new Font("Verdana", Font.BOLD, 13));

        return botao;
    }

    /*
      carrega o arquivo de palavras e prepara as listas do jogo
     */
    private void carregarDados(String caminhoArquivo) {

        try {
            LeitorArquivos leitor = new LeitorArquivos();
            dicionarioCompleto = new ArrayList<>();

            try (java.io.BufferedReader leitorArquivo =
                         new java.io.BufferedReader(
                                 new java.io.FileReader(caminhoArquivo))) {

                leitor.filtrar(
                        leitorArquivo,
                        dicionarioCompleto,
                        LARGURA_PALAVRA
                );
            }

            palavrasValidas = new ArrayList<>();
            TratarTexto tratador = new TratarTexto();

            for (String palavra : dicionarioCompleto) {
                palavrasValidas.add(
                        tratador.tratarTexto(palavra).toUpperCase()
                );
            }

        } catch (IOException erro) {
            System.exit(1);
        }
    }

    /*
      inicia uma nova rodada do jogo
     */
    private void novaRodada() {

        if (tentativaAtual > 0 && tentativaAtual < LIMITE_RODADAS) {
            jogadorAtual.registrarDerrota();
        }

        Sorteador sorteador = new Sorteador();

        palavraAlvoAtual =
                new TratarTexto().tratarTexto(
                        sorteador.sorteador(
                                new java.util.Random(),
                                dicionarioCompleto
                        )
                ).toUpperCase();

        tentativaAtual = 0;
        posicaoCursor = 0;

        painelGrade.limpar();
        painelTeclado.resetarCores(modoEscuroAtivo);
        atualizarLabels();

        inicioPartida = System.currentTimeMillis();
        iniciarCronometro();
    }

    /*
      processa comandos vindos do teclado virtual ou fisico
     */
    private void processarEntrada(String comando) {

        if (comando.equals("ENTER")) {
            validarPalavra();
        } else if (comando.equals("⌫")) {
            apagarLetra();
        } else {
            inserirLetra(comando);
        }
    }

    /*
      insere uma letra na grade
     */
    private void inserirLetra(String letra) {

        if (posicaoCursor < LARGURA_PALAVRA
                && tentativaAtual < LIMITE_RODADAS) {

            painelGrade.setLetra(
                    tentativaAtual,
                    posicaoCursor,
                    letra
            );
            posicaoCursor++;
        }
    }

    /*
      remove a ultima letra digitada
     */
    private void apagarLetra() {

        if (posicaoCursor > 0) {
            posicaoCursor--;
            painelGrade.setLetra(
                    tentativaAtual,
                    posicaoCursor,
                    ""
            );
        }
    }

    /*
      valida a palavra digitada pelo jogador
     */
    private void validarPalavra() {

        String tentativa = painelGrade.getPalavra(tentativaAtual);

        if (tentativa.length() < LARGURA_PALAVRA) {
            return;
        }

        if (!palavrasValidas.contains(tentativa)) {

            JOptionPane.showMessageDialog(
                    this,
                    "Palavra invalida!"
            );

            painelGrade.limparLinhaInvalida(tentativaAtual);
            posicaoCursor = 0;
            return;
        }

        LogicaJogo logica = new LogicaJogo();
        LogicaJogo.RespostaJogada resposta =
                logica.analisar(
                        tentativa,
                        palavraAlvoAtual
                );

        Color cinzaEscuro = new Color(50, 50, 50);

        for (int indice = 0; indice < LARGURA_PALAVRA; indice++) {

            LogicaJogo.FeedbackTipo status =
                    resposta.getIndicadores()[indice];

            Color corCelula =
                    converterStatusParaCor(status);

            Color corTecla =
                    (status == LogicaJogo.FeedbackTipo.NAO_EXISTE)
                            ? cinzaEscuro
                            : corCelula;

            painelGrade.colorirCelula(
                    tentativaAtual,
                    indice,
                    corCelula
            );

            painelTeclado.atualizarTecla(
                    tentativa.substring(indice, indice + 1),
                    corTecla
            );
        }

        if (resposta.isVenceu()) {
            finalizarPartida(true);
            return;
        }

        tentativaAtual++;
        posicaoCursor = 0;

        if (tentativaAtual >= LIMITE_RODADAS) {
            finalizarPartida(false);
        }

        atualizarLabels();
    }

    /*
      converte o status do jogo para a cor correspondente
     */
    private Color converterStatusParaCor(LogicaJogo.FeedbackTipo status) {

        switch (status) {
            case POSICAO_EXATA:
                return VERDE;
            case POSICAO_INCORRETA:
                return AMARELO;
            default:
                return CINZA;
        }
    }

    /*
      finaliza a partida e registra o resultado
     */
    private void finalizarPartida(boolean venceu) {

        if (venceu) {
            jogadorAtual.registrarVitoria(tentativaAtual + 1);
        } else {
            jogadorAtual.registrarDerrota();
        }

        gestorDados.salvarJogador();

        JOptionPane.showMessageDialog(
                this,
                venceu ? "Você ganhou!" : "Você perdeu! Era: " + palavraAlvoAtual
        );

        novaRodada();
    }

    /*
      atualiza informacoes exibidas na tela
     */
    private void atualizarLabels() {
        labelTentativas.setText(
                "Restam: " + (LIMITE_RODADAS - tentativaAtual)
        );
    }

    /*
      inicia o cronometro da partida
     */
    private void iniciarCronometro() {

        if (cronometro != null) {
            cronometro.stop();
        }

        cronometro = new Timer(1000, evento -> {

            long segundos =
                    (System.currentTimeMillis() - inicioPartida) / 1000;

            labelRelogio.setText(
                    String.format(
                            "%02d:%02d",
                            segundos / 60,
                            segundos % 60
                    )
            );
        });

        cronometro.start();
    }

    /*
      exibe as estatisticas do jogador atual
     */
    private void mostrarEstatisticas() {

        JOptionPane.showMessageDialog(
                this,
                "Vitorias: " + jogadorAtual.getEstatisticas().getVitorias()
                        + "\nDerrotas: " + jogadorAtual.getEstatisticas().getDerrotas()
                        + "\nMelhor Sequencia: " + jogadorAtual.getEstatisticas().getRecorde(),
                "Dados de " + jogadorAtual.getUsername(),
                JOptionPane.INFORMATION_MESSAGE
        );
    }

    /*
      encerra a aplicacao salvando os dados
     */
    private void fecharAplicativo() {
        gestorDados.salvarJogador();
        System.exit(0);
    }

    /*
      configura eventos de teclado fisico
     */
    private void configurarEventos() {

        this.addKeyListener(new KeyAdapter() {

            public void keyPressed(KeyEvent evento) {

                if (evento.getKeyCode() == KeyEvent.VK_ENTER) {
                    processarEntrada("ENTER");

                } else if (evento.getKeyCode()
                        == KeyEvent.VK_BACK_SPACE) {

                    processarEntrada("⌫");

                } else if (Character.isLetter(
                        evento.getKeyChar())) {

                    processarEntrada(
                            String.valueOf(
                                    evento.getKeyChar()
                            ).toUpperCase()
                    );
                }
            }
        });

        setFocusable(true);
        requestFocus();
    }
}
