#include <string.h>
#include <stdlib.h>
#include <stdio.h>

int main(int argc, char* argv[]){
	printf("%s\n", argv[0]);
	fflush(stdout);
	if(argc!=3){
		return 0;
	}
	char* texte = malloc(strlen(argv[1])+1);
	strcpy(texte, argv[1]);
	
	char* texte2 = malloc(strlen(argv[2]+1));
	strcpy(texte2, argv[2]);

	printf("%p\n", texte);
	printf("%p\n", texte2);
	return 0;


}
