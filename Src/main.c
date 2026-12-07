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
	afficherTabArbreHuffman(arbreHuffman, nbrCaractereDifferent);
#endif

	triArbre(arbreHuffman, nbrCaractereDifferent);

#if DEBUG_LEVEL == 4
	afficherTabArbreHuffman(arbreHuffman, nbrCaractereDifferent);
#endif

	mergeNodesToRoot(arbreHuffman, nbrCaractereDifferent, &racine);

#if DEBUG_LEVEL == 4
	displayHuffmanNode(racine);
#endif

	parcourirArbre(racine);
	creerCode(racine, 0, 0);
	createCompressedText(texteCompress, TAILLE_MAX_COMPRESS, compressedChar, texte);
	createTransmitHeader(texteCompress, sizeCompressedText, nbrCaractereTotal, compressedChar, tabCaractere, &headerBuffer);
}



