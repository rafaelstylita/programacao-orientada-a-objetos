/*  
    Rafael Stylita Duarte - 22.1.4021 
    Tiago Gomes da Silva - 19.2.4009
*/

import java.util.List;
import java.util.Random;

/*
 classe responsavel por escolher palavras aleatorias do dicionario
 usada a cada nova rodada do jogo
 */
public class Sorteador {

    /*
     escolhe uma palavra aleatoria da lista recebida
     garante que sempre seja usada uma palavra valida do dicionario
     */
    public String sorteador(Random gerador, List<String> dicionario) {

        // verificacao basica para evitar erro caso a lista esteja vazia
        if (dicionario == null || dicionario.isEmpty()) {
            return null;
        }

        // gera um numero aleatorio dentro do tamanho da lista
        int indice = gerador.nextInt(dicionario.size());

        // retorna a palavra sorteada a partir do indice gerado
        return dicionario.get(indice);
    }
}
