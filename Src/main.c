#include <stdint.h>
#include <stm32f446xx.h>
#include <stdio.h>
#include "main.h"
#include "gpio.h"
#include "usart.h"
#include "timer.h"
#include "util.h"


//Texte non compressé
uint8_t texte[]= "aaaabbbccd";

//Texte compressé
uint8_t texteCompress[TAILLE_MAX_COMPRESS];

//Tableau du nombre d'occurence de chaques caractère
uint32_t tabCaractere[256] = {0};

// Nombre de caractère total dans le texte non compressé
uint32_t nbrCaractereTotal = 0;

//Nombre de caractère différent dans le texte non compressé
uint32_t nbrCaractereDifferent = 0;

// Arbre de Huffman
struct noeud* arbreHuffman[256];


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

}


/**
 * @brief Fill the @a tab[256] with the occurence of each character of @a chaine
 *
 *@param chaine [in] - Character string
 *@param tab [out] - table of occurence
 *
 *@return void
 */
void occurence (uint8_t* chaine, uint32_t tab[256]){
	for (uint8_t* c = chaine; *c != '\0'; c++) {
		tab[*c]++;
		nbrCaractereTotal++;
	}
}

