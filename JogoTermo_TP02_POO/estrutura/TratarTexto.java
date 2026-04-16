/*  
    Rafael Stylita Duarte - 22.1.4021 
    Tiago Gomes da Silva - 19.2.4009
*/

import java.text.Normalizer;
import java.util.regex.Pattern;

/*
 classe utilitaria usada para padronizar textos
 remove acentos e caracteres especiais para facilitar comparacoes
 */
public class TratarTexto {

    /*
     recebe um texto qualquer e devolve uma versao limpa
     todas as letras ficam em maiusculo e sem acentuacao
     */
    public String tratarTexto(String textoOriginal) {

        // evita erro caso o texto recebido seja nulo
        if (textoOriginal == null) {
            return "";
        }

        // separa letras dos acentos usando o normalizer do java
        String textoNormalizado = Normalizer.normalize(
                textoOriginal,
                Normalizer.Form.NFD
        );

        // padrao que identifica apenas os acentos do texto
        Pattern padraoAcentos = Pattern.compile("\\p{InCombiningDiacriticalMarks}+");

        // remove os acentos e converte tudo para maiusculo
        return padraoAcentos
                .matcher(textoNormalizado)
                .replaceAll("")
                .toUpperCase();
    }
}
