#include <stdint.h>
#include <stdlib.h>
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
struct noeud* arbreHuffman[256] = {NULL};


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


/**
 * @brief Create leafs of the Huffman tree
 *
 *@param arbre [out] - Node pointer table of the Huffman tree
 *@param tab [in] - table of occurence
 *
 *@return void
 */
void creerFeuille(struct noeud* arbre[256], uint32_t tab[256]){
	struct noeud* ptrNoeud = NULL;
	uint8_t count = 0;
	for(uint32_t i = 0; i < 256; i++){
		if(tab[i] != 0){
			ptrNoeud = malloc(sizeof(struct noeud));
			ptrNoeud->c = (uint8_t)i;
			ptrNoeud->occurence = tab[i];
			ptrNoeud->code = 0;
			ptrNoeud->tailleCode = 0;
			ptrNoeud->gauche = NULL;
			ptrNoeud->droite = NULL;
			arbre[count++] = ptrNoeud ;
			nbrCaractereDifferent++;
		}
	}
}
