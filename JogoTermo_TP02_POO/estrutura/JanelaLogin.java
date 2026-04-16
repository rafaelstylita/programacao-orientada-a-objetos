/*  
    Rafael Stylita Duarte - 22.1.4021 
    Tiago Gomes da Silva - 19.2.4009
*/

import javax.swing.*;
import java.awt.*;
import java.awt.event.*;

/*
  janela responsavel pelo login do usuario no sistema
  controla a entrada de credenciais e o acesso ao jogo
 */
public class JanelaLogin extends JFrame {

    // caminho do arquivo que contem o banco de palavras do jogo
    private final String caminhoBancoPalavras;

    // objeto responsavel por validar login e recuperar dados salvos
    private final SalvarProgresso gestorAcesso;

    // campos de entrada da tela
    private JTextField campoLogin;
    private JPasswordField campoSenha;

    /*
      construtor da janela de login
      recebe o caminho do banco de palavras usado no jogo
     */
    public JanelaLogin(String bancoDePalavras) {
        super("Entrar no Sistema");
        this.caminhoBancoPalavras = bancoDePalavras;
        this.gestorAcesso = new SalvarProgresso();
        configurarTela();
    }

    /*
      monta toda a interface grafica da tela de login
      define layout cores componentes e eventos
     */
    private void configurarTela() {

        setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        setSize(385, 325);
        setLocationRelativeTo(null);
        setLayout(new BorderLayout());

        // painel principal que organiza os elementos verticalmente
        JPanel painelPrincipal = new JPanel();
        painelPrincipal.setLayout(
                new BoxLayout(painelPrincipal, BoxLayout.Y_AXIS)
        );
        painelPrincipal.setBorder(
                BorderFactory.createEmptyBorder(22, 35, 22, 35)
        );
        painelPrincipal.setBackground(
                new Color(230, 232, 235)
        );

        // titulo exibido no topo da tela
        JLabel tituloTela = new JLabel("TERMO");
        tituloTela.setFont(new Font("Verdana", Font.BOLD, 28));
        tituloTela.setAlignmentX(Component.CENTER_ALIGNMENT);
        tituloTela.setForeground(new Color(40, 55, 75));

        // painel que contem os campos de login e senha
        JPanel painelEntrada = new JPanel(
                new GridLayout(2, 2, 7, 13)
        );
        painelEntrada.setOpaque(false);

        campoLogin = new JTextField();
        campoSenha = new JPasswordField();

        painelEntrada.add(new JLabel("Login:"));
        painelEntrada.add(campoLogin);
        painelEntrada.add(new JLabel("Senha:"));
        painelEntrada.add(campoSenha);

        // painel que agrupa os botoes de acao
        JPanel painelBotoes = new JPanel(
                new FlowLayout(FlowLayout.CENTER, 15, 10)
        );
        painelBotoes.setOpaque(false);

        JButton botaoEntrar = new JButton("Login");
        botaoEntrar.addActionListener(this::processarLogin);

        JButton botaoCadastro = new JButton("Criar Cadastro");
        botaoCadastro.addActionListener(this::abrirCadastro);

        painelBotoes.add(botaoEntrar);
        painelBotoes.add(botaoCadastro);

        // montagem final da tela
        painelPrincipal.add(tituloTela);
        painelPrincipal.add(Box.createRigidArea(new Dimension(0, 25)));
        painelPrincipal.add(painelEntrada);
        painelPrincipal.add(Box.createRigidArea(new Dimension(0, 20)));
        painelPrincipal.add(painelBotoes);

        add(painelPrincipal, BorderLayout.CENTER);
    }

    /*
      valida as credenciais digitadas e tenta autenticar o usuario
      metodo chamado ao clicar no botao logar
     */
    private void processarLogin(ActionEvent evento) {

        String loginDigitado = campoLogin.getText();
        String senhaDigitada = new String(campoSenha.getPassword());

        // verifica se os campos foram preenchidos
        if (loginDigitado.trim().isEmpty()
                || senhaDigitada.trim().isEmpty()) {

            JOptionPane.showMessageDialog(
                    this,
                    "Preencha os dados de acesso."
            );
            return;
        }

        // valida o acesso usando o gestor de progresso
        Jogador jogadorAutenticado =
                gestorAcesso.validarAcesso(
                        loginDigitado,
                        senhaDigitada
                );

        if (jogadorAutenticado != null) {

            // inicia o jogo apos login bem sucedido
            Main jogo = new Main(
                    jogadorAutenticado,
                    gestorAcesso,
                    caminhoBancoPalavras
            );
            jogo.setVisible(true);
            this.dispose();

        } else {
            JOptionPane.showMessageDialog(
                    this,
                    "Login ou senha incorretos.",
                    "Aviso",
                    JOptionPane.WARNING_MESSAGE
            );
        }
    }

    /*
      abre a janela de cadastro de novos usuarios
     */
    private void abrirCadastro(ActionEvent evento) {
        new JanelaCadastro(gestorAcesso).setVisible(true);
    }

    /*
      ponto de entrada da aplicacao
      verifica se o caminho do banco de palavras foi informado
     */
    public static void main(String[] args) {

        if (args.length == 0) {
            System.out.println(
                    "Erro: Nenhum dicionario informado."
            );
            System.exit(1);
        }

        SwingUtilities.invokeLater(() -> {
            new JanelaLogin(args[0]).setVisible(true);
        });
    }
}
