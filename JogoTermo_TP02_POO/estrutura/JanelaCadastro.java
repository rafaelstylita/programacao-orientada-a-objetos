/*  
    Rafael Stylita Duarte - 22.1.4021 
    Tiago Gomes da Silva - 19.2.4009
*/

import javax.swing.*;
import java.awt.*;
import java.awt.event.ActionEvent;

/*
  janela grafica responsavel pelo cadastro de novos jogadores
  controla campos de entrada validacao basica e integracao com o gestor
 */
public class JanelaCadastro extends JFrame {

    // indica se o tema escuro esta ativo
    private boolean modoEscuroAtivo = true;

    // campos de entrada da tela
    private JTextField campoUsuario;
    private JPasswordField campoSenha;
    private JPasswordField campoConfirmacao;

    // objeto responsavel por salvar e validar registros
    private final SalvarProgresso gestorDados;

    /*
      construtor da janela de cadastro
      recebe o gestor de progresso para registrar novos usuarios
     */
    public JanelaCadastro(SalvarProgresso gestor) {
        super("Novo Cadastro – Termo");
        this.gestorDados = gestor;
        inicializarInterface();
        DarkModeManager.applyDarkMode(this, modoEscuroAtivo);
    }

    /*
      metodo que monta toda a interface grafica
      define layout tamanhos e adiciona os componentes
     */
    private void inicializarInterface() {

        setDefaultCloseOperation(JFrame.DISPOSE_ON_CLOSE);
        setSize(553, 553);
        setResizable(false);
        setLocationRelativeTo(null);

        // painel base usando gridbaglayout para organizacao geral
        JPanel painelPrincipal = new JPanel(new GridBagLayout());
        painelPrincipal.setBorder(
                BorderFactory.createEmptyBorder(28, 35, 28, 35)
        );

        GridBagConstraints restricoes = new GridBagConstraints();
        restricoes.fill = GridBagConstraints.HORIZONTAL;
        restricoes.insets = new Insets(9, 9, 9, 9);

        // titulo exibido no topo da janela
        JLabel tituloTela = new JLabel("Novo Cadastro", SwingConstants.CENTER);
        tituloTela.setFont(new Font("Verdana", Font.BOLD, 20));

        restricoes.gridx = 0;
        restricoes.gridy = 0;
        restricoes.gridwidth = 2;
        painelPrincipal.add(tituloTela, restricoes);

        // campos de entrada do formulario
        restricoes.gridwidth = 1;

        adicionarCampo(
                painelPrincipal,
                "Jogador:",
                campoUsuario = new JTextField(16),
                1,
                restricoes
        );

        adicionarCampo(
                painelPrincipal,
                "Senha:",
                campoSenha = new JPasswordField(16),
                2,
                restricoes
        );

        adicionarCampo(
                painelPrincipal,
                "Confirmar:",
                campoConfirmacao = new JPasswordField(16),
                3,
                restricoes
        );

        // painel que agrupa os botoes de acao
        JPanel painelBotoes = new JPanel(
                new FlowLayout(FlowLayout.RIGHT)
        );
        painelBotoes.setOpaque(false);

        JButton botaoRegistrar = new JButton("Cadastrar");
        botaoRegistrar.addActionListener(this::processarCadastro);

        JButton botaoVoltar = new JButton("Voltar");
        botaoVoltar.addActionListener(evento -> this.dispose());

        painelBotoes.add(botaoVoltar);
        painelBotoes.add(botaoRegistrar);

        restricoes.gridx = 0;
        restricoes.gridy = 4;
        restricoes.gridwidth = 2;
        painelPrincipal.add(painelBotoes, restricoes);

        add(painelPrincipal);
    }

    /*
      metodo auxiliar para adicionar um campo com rotulo
      evita repeticao de codigo na montagem da tela
     */
    private void adicionarCampo(
            JPanel painel,
            String textoRotulo,
            JComponent campoEntrada,
            int linha,
            GridBagConstraints restricoes
    ) {

        restricoes.gridx = 0;
        restricoes.gridy = linha;
        painel.add(new JLabel(textoRotulo), restricoes);

        restricoes.gridx = 1;
        painel.add(campoEntrada, restricoes);
    }

    /*
      executa a validacao e o processo de cadastro do usuario
      e chamado ao clicar no botao registrar
     */
    private void processarCadastro(ActionEvent evento) {

        String nomeUsuario = campoUsuario.getText().trim();
        String senhaDigitada = new String(campoSenha.getPassword());
        String senhaConfirmada = new String(campoConfirmacao.getPassword());

        // verifica se campos obrigatorios foram preenchidos
        if (nomeUsuario.isEmpty() || senhaDigitada.isEmpty()) {
            mostrarAviso("Preencha os campos obrigatorios");
            return;
        }

        // verifica se as senhas coincidem
        if (!senhaDigitada.equals(senhaConfirmada)) {
            mostrarAviso("As senhas sao diferentes");
            return;
        }

        // tenta registrar o novo usuario usando o gestor
        if (gestorDados.registrarNovo(nomeUsuario, senhaDigitada)) {
            JOptionPane.showMessageDialog(
                    this,
                    "Jogador cadastrado com sucesso"
            );
            this.dispose();
        } else {
            mostrarAviso("Nome de jogador ja cadastrado");
        }
    }

    /*
      exibe mensagens de aviso para o usuario
      usado em casos de erro de validacao
     */
    private void mostrarAviso(String mensagem) {
        JOptionPane.showMessageDialog(
                this,
                mensagem,
                "Falha no Cadastro",
                JOptionPane.WARNING_MESSAGE
        );
    }
}
