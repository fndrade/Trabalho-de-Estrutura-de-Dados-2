all: main.o functionsABME.o arvore_b.o indexadoASI.o arvorebe.o fileGenerator.o
	@gcc main.o functionsABME.o arvore_b.o indexadoASI.o arvorebe.o fileGenerator.o -o pesquisa -lm
	@rm -r main.o functionsABME.o arvore_b.o indexadoASI.o arvorebe.o fileGenerator.o
functionsABME.o: functionsABME.c
	@gcc functionsABME.c -c -Wall
arvore_b.o: arvore_b.c
	@gcc arvore_b.c -c -Wall
indexadoASI.o: indexadoASI.c
	@gcc indexadoASI.c -c -Wall
arvorebe.o: arvorebe.c
	@gcc arvorebe.c -c -Wall
fileGenerator.o: fileGenerator.c
	@gcc fileGenerator.c -c -Wall
main.o: main.c
	@gcc main.c -c -Wall
run:
	@./pesquisa