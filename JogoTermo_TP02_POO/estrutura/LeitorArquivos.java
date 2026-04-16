/*  
    Rafael Stylita Duarte - 22.1.4021 
    Tiago Gomes da Silva - 19.2.4009
*/

import java.io.BufferedReader;
import java.io.IOException;
import java.util.List;

/*
  classe utilitaria responsavel por ler o arquivo de palavras
  
  filtra apenas os termos que atendem ao tamanho exigido pelo jogo
 */
public class LeitorArquivos {

    /*
      percorre o arquivo linha por linha e seleciona palavras validas
      apenas termos com o tamanho correto sao adicionados a lista destino
     */
    public void filtrar(
            BufferedReader leitorArquivo,
            List<String> listaDestino,
            int tamanhoEsperado
    ) throws IOException {

        String linhaAtual;

        // leitura sequencial do arquivo de dicionario
        while ((linhaAtual = leitorArquivo.readLine()) != null) {

            // remove espacos extras para evitar erros na contagem
            String palavraLimpa = linhaAtual.trim();

            // adiciona apenas palavras com o tamanho correto
            if (palavraLimpa.length() == tamanhoEsperado) {
                listaDestino.add(palavraLimpa);
            }
        }
    }
}
