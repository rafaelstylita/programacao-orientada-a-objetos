CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g
INC = -I src/headers

SRCS = src/main.cpp \
       src/pais.cpp \
       src/modalidade.cpp \
       src/medalha.cpp \
       src/pessoa.cpp \
       src/atleta.cpp \
       src/treinador.cpp

OBJS = $(SRCS:.cpp=.o)
TARGET = olimpiadas

all: $(TARGET)
	mkdir -p data

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(INC) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET) \
	      data/paises.csv \
	      data/modalidades.csv \
	      data/pessoas.csv \
	      data/medalhas.csv \
	      test_modalidade \
	      test_medalha \
	      test_pais \
	      test_atleta \
	      test_treinador
	-rmdir data 

tests: test_modalidade test_medalha test_pais test_atleta test_treinador
	./test_modalidade
	./test_medalha
	./test_pais
	./test_atleta
	./test_treinador

test_modalidade: test/test_modalidade.cpp src/modalidade.cpp
	$(CXX) $(CXXFLAGS) $(INC) $^ -o $@

test_medalha: test/test_medalha.cpp src/medalha.cpp src/modalidade.cpp
	$(CXX) $(CXXFLAGS) $(INC) $^ -o $@

test_pais: test/test_pais.cpp src/pais.cpp src/atleta.cpp src/pessoa.cpp src/medalha.cpp src/modalidade.cpp src/treinador.cpp
	$(CXX) $(CXXFLAGS) $(INC) $^ -o $@

test_atleta: test/test_atleta.cpp src/atleta.cpp src/pessoa.cpp src/pais.cpp src/modalidade.cpp src/medalha.cpp src/treinador.cpp
	$(CXX) $(CXXFLAGS) $(INC) $^ -o $@

test_treinador: test/test_treinador.cpp src/treinador.cpp src/pessoa.cpp src/pais.cpp src/atleta.cpp src/modalidade.cpp src/medalha.cpp
	$(CXX) $(CXXFLAGS) $(INC) $^ -o $@

.PHONY: all clean run tests
