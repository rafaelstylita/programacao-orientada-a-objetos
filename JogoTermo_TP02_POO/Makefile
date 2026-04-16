JAVAC = javac
JAVA = java
SRC_DIR = estrutura
MAIN = JanelaLogin
ARQUIVO = lista.txt

all:
	cd $(SRC_DIR) && $(JAVAC) *.java

run: all
	cd $(SRC_DIR) && $(JAVA) $(MAIN) $(ARQUIVO)

clean:
	cd $(SRC_DIR) && rm -f *.class
