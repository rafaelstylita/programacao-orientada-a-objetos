/*  
    Rafael Stylita Duarte - 22.1.4021 
    Tiago Gomes da Silva - 19.2.4009
*/

import javax.swing.*;
import java.awt.*;
import java.util.HashMap;
import java.util.Map;
import java.util.function.Consumer;

/*
 painel responsavel por montar e controlar o teclado virtual do jogo
 todas as entradas do jogador passam por aqui
 */
public class TecladoPainel extends JPanel {

    private final Consumer<String> acaoEntrada;
    private final Map<String, JButton> teclas = new HashMap<>();

    public TecladoPainel(Consumer<String> acaoEntrada) {
        this.acaoEntrada = acaoEntrada;
        setLayout(new BoxLayout(this, BoxLayout.Y_AXIS));
        setBorder(BorderFactory.createEmptyBorder(6, 6, 6, 6));
        setOpaque(false);

        // definicao visual das linhas do teclado
        String[] linhasTeclado = {
            "QWERTYUIOP",
            "ASDFGHJKLÇ",
            "ZXCVBNM"
        };

        for (int indiceLinha = 0; indiceLinha < linhasTeclado.length; indiceLinha++) {
            add(criarLinhaTeclado(linhasTeclado[indiceLinha], indiceLinha));
            add(Box.createRigidArea(new Dimension(0, 8)));
        }
    }

    /*
     cria uma linha completa do teclado com suas teclas
     algumas linhas possuem botoes especiais como enter ou apagar
     */
    private JPanel criarLinhaTeclado(String letrasLinha, int nivelLinha) {

        JPanel painelLinha = new JPanel(new FlowLayout(FlowLayout.CENTER, 5, 0));
        painelLinha.setOpaque(false);

        // adiciona o botao enter apenas na ultima linha
        if (nivelLinha == 2) {
            JButton botaoEnter = criarBotao("ENTER", new Dimension(90, 60));
            painelLinha.add(botaoEnter);
        }

        // cria os botoes de letras
        for (char letra : letrasLinha.toCharArray()) {
            String textoTecla = String.valueOf(letra);
            JButton botaoLetra = criarBotao(textoTecla, new Dimension(55, 60));
            teclas.put(textoTecla, botaoLetra);
            painelLinha.add(botaoLetra);
        }

        // adiciona o botao de apagar na linha do meio
        if (nivelLinha == 1) {
            JButton botaoApagar = criarBotao("⌫", new Dimension(70, 60));
            painelLinha.add(botaoApagar);
        }

        return painelLinha;
    }

    /*
     cria um botao padrao do teclado virtual
     */
    private JButton criarBotao(String texto, Dimension tamanho) {

        JButton botao = new JButton(texto);
        botao.setPreferredSize(tamanho);
        botao.setFocusable(false);
        botao.setFont(new Font("Verdana", Font.BOLD, 16));
        botao.setCursor(new Cursor(Cursor.HAND_CURSOR));

        // toda tecla chama o mesmo callback de entrada
        botao.addActionListener(e -> acaoEntrada.accept(texto));

        return botao;
    }

    /*
     atualiza a cor de uma tecla de acordo com o resultado da tentativa
     respeita prioridade de cores para nao sobrescrever informacao importante
     */
    public void atualizarTecla(String letra, Color novaCor) {

        JButton botao = teclas.get(letra.toUpperCase());
        if (botao == null) return;

        // se ja estiver verde nao muda mais
        if (botao.getBackground().equals(new Color(95, 160, 90))) return;

        // se ja estiver amarelo nao deixa virar cinza
        if (botao.getBackground().equals(new Color(195, 175, 80))
                && novaCor.equals(new Color(55, 55, 60))) return;

        botao.setBackground(novaCor);
        botao.setForeground(Color.WHITE);
    }

    /*
     restaura as cores padrao do teclado ao iniciar uma nova partida
     */
    public void resetarCores(boolean modoEscuro) {

        Color fundoPadrao = modoEscuro
                ? new Color(90, 95, 100)
                : new Color(200, 205, 210);

        Color textoPadrao = modoEscuro ? Color.WHITE : Color.BLACK;

        teclas.values().forEach(botao -> {
            botao.setBackground(fundoPadrao);
            botao.setForeground(textoPadrao);
        });
    }
}
