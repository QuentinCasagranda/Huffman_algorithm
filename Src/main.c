#include <stdint.h>
#include <stdlib.h>
#include <stm32f446xx.h>
#include <stdio.h>
#include "main.h"
#include "gpio.h"
#include "usart.h"
#include "timer.h"
#include "util.h"
#include "huffman.h"

int main(void)
{
	FPU_Init();
	GPIO_Init();
	USART2_Init();
	SYSTICK_Init();

	occurence(texte, tabCaractere);

#if DEBUG_LEVEL == 4
	printf("nombre de caractere total : %lu\r\n", nbrCaractereTotal);
	for (int var = 0; var < 256; ++var) {
		printf("%c : %lu\r\n",var, tabCaractere[var]);
	}
#endif

	creerFeuille(arbreHuffman, tabCaractere);

#if DEBUG_LEVEL == 4
	for(uint32_t i = 0; i < nbrCaractereDifferent; i++){
				if(arbreHuffman[i]){
					printf("<inf> : Node %lu :\r\n", i);
					printf("<inf> : Caracter : %c\r\n", arbreHuffman[i]->c);
					printf("<inf> : Ocurence : %lu\r\n", arbreHuffman[i]->occurence);
					printf("<inf> : Code : %lu\r\n", arbreHuffman[i]->code);
					printf("<inf> : Code size : %lu\r\n", arbreHuffman[i]->tailleCode);
					printf("<inf> : address to left node : %p \r\n", arbreHuffman[i]->gauche);
					printf("<inf> : address to right node : %p \r\n", arbreHuffman[i]->droite);
					printf("\r\n");
				}
			}
#endif
}



