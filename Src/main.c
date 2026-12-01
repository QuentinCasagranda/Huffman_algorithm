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

	while(1){
		SYSTICK_Delay(1000);
		GPIOA->ODR ^= 1<<5;
		printf("Hello\r\n");
	}
}

