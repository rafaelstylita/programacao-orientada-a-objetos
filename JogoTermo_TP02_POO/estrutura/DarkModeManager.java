/*  
    Rafael Stylita Duarte - 22.1.4021 
    Tiago Gomes da Silva - 19.2.4009
*/

import javax.swing.*;
import java.awt.*;

/*
  classe responsavel por controlar o tema da interface grafica
  a ideia principal e permitir alternar entre modo claro e modo escuro
  as alteracoes sao aplicadas de forma recursiva em todos os componentes
 */
public class DarkModeManager {

    // cores fixas usadas no sistema
    private static final Color TEXTO_ESCURO = Color.WHITE;
    private static final Color TEXTO_CLARO = Color.BLACK;
    private static final Color FUNDO_ESCURO = new Color(24, 26, 27);
    private static final Color FUNDO_CLARO = new Color(242, 242, 247);

    /*
      metodo principal que aplica o tema escolhido
      ele recebe a janela principal e um booleano indicando
      se o modo escuro deve ser ativado ou nao
     */
    public static void applyDarkMode(JFrame framePrincipal, boolean modoEscuroAtivo) {

        // define as cores de texto e fundo com base no modo selecionado
        Color corTextoAtual = modoEscuroAtivo ? TEXTO_ESCURO : TEXTO_CLARO;
        Color corFundoAtual = modoEscuroAtivo ? FUNDO_ESCURO : FUNDO_CLARO;

        // altera o fundo da janela principal
        framePrincipal.getContentPane().setBackground(corFundoAtual);

        // chama o metodo recursivo para atualizar todos os componentes internos
        atualizarComponentes(
                framePrincipal.getContentPane(),
                corFundoAtual,
                corTextoAtual,
                modoEscuroAtivo
        );

        // forca a atualizacao visual de toda a interface
        SwingUtilities.updateComponentTreeUI(framePrincipal);
    }

    /*
      metodo auxiliar que percorre todos os componentes do container
      ele verifica o tipo de cada componente e aplica as cores corretas
      caso encontre outro container, chama a si mesmo (recursao)
     */
    private static void atualizarComponentes(
            Container containerPai,
            Color corDeFundo,
            Color corDeTexto,
            boolean modoEscuro
    ) {

        // percorre todos os componentes filhos do container atual
        for (Component componenteAtual : containerPai.getComponents()) {

            // tratamento especifico baseado no tipo do componente
            if (componenteAtual instanceof JPanel) {
                componenteAtual.setBackground(corDeFundo);

            } else if (componenteAtual instanceof JLabel
                    || componenteAtual instanceof JTextArea) {

                componenteAtual.setForeground(corDeTexto);

            } else if (componenteAtual instanceof JTextField
                    || componenteAtual instanceof JPasswordField) {

                componenteAtual.setBackground(
                        modoEscuro ? new Color(45, 48, 50) : Color.WHITE
                );
                componenteAtual.setForeground(corDeTexto);

            } else if (componenteAtual instanceof JButton) {

                // estilo especifico para botoes
                componenteAtual.setBackground(
                        modoEscuro
                                ? new Color(100, 105, 110)
                                : new Color(230, 230, 235)
                );
                componenteAtual.setForeground(corDeTexto);
            }

            // se o componente atual tambem for um container,
            // aplica o metodo novamente para seus filhos
            if (componenteAtual instanceof Container) {
                atualizarComponentes(
                        (Container) componenteAtual,
                        corDeFundo,
                        corDeTexto,
                        modoEscuro
                );
            }
        }
    }
}
