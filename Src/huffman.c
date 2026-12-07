#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "huffman.h"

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

// Table of compressed character codes
struct charCode compressedChar[256] = {0};

// Size of compressed text
uint32_t sizeCompressedText = 0;

// Root of huffman tree
struct noeud* racine = NULL;

// Header buffer
uint8_t* headerBuffer = NULL;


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
			arbre[count++] = ptrNoeud;
			nbrCaractereDifferent++;
		}
	}
}

/**
 * @brief Display the Huffman tree table using printf()
 *
 *@param arbre [in] - Node pointer table of the Huffman tree
 *@param taille [in] - Number of nodes to display
 *
 *@return void
 */
void afficherTabArbreHuffman(struct noeud* arbre[256], uint32_t taille){
	if(taille <= 256 ){
		for(uint32_t i = 0; i < taille; i++){
			if(arbre[i]){
				printf("<inf> : Node %lu :\r\n", i);
				printf("<inf> : Caracter : %c\r\n", arbre[i]->c);
				printf("<inf> : Ocurence : %lu\r\n", arbre[i]->occurence);
				printf("<inf> : Code : %lu\r\n", arbre[i]->code);
				printf("<inf> : Code size : %lu\r\n", arbre[i]->tailleCode);
				printf("<inf> : address to left node : %p \r\n", arbre[i]->gauche);
				printf("<inf> : address to right node : %p \r\n", arbre[i]->droite);
				printf("\r\n");
			}
		}
	}else{
		printf("<Error> (afficherTabArbreHuffman): taille must be less or equal to 256 !\r\n");
	}
}

/**
 * @brief Display a Huffman tree node using printf()
 *
 *@param node [in] - Huffman tree node pointer
 *
 *@return void
 */
void displayHuffmanNode(struct noeud* node){

	printf("<inf> : Node :\r\n");
	printf("<inf> : Caracter : %c\r\n", node->c);
	printf("<inf> : Ocurence : %lu\r\n", node->occurence);
	printf("<inf> : Code : %lu\r\n", node->code);
	printf("<inf> : Code size : %lu\r\n", node->tailleCode);
	printf("<inf> : address to left node : %p \r\n", node->gauche);
	printf("<inf> : address to right node : %p \r\n", node->droite);
	printf("\r\n");

}

/**
 * @brief Sort the huffman tree by ascending order
 *
 *@param arbre [out] - Node pointer table of the Huffman tree
 *@param taille [in] - Number of nodes to sort
 *
 *@return void
 */
void triArbre(struct noeud* arbre[256], uint32_t taille){
	if(taille <= 256 ){
		struct noeud* currentNode = NULL;
		for(uint32_t i = 1; i < taille; i++){
			if(arbre[i]){
				currentNode = arbre[i];
				int compCursor = i-1;

				// Check for each table value if the precedent values are higher and move them accordingly
				while((compCursor >= 0) && (currentNode->occurence < arbre[compCursor]->occurence)){
					arbre[compCursor + 1] = arbre[compCursor];
					compCursor--;
				}
				arbre[compCursor + 1] = currentNode;
			}
		}
	}else{
		printf("<Error> (triArbre): taille must be less or equal to 256 !\r\n");
	}
}

/**
 * @brief Merge all the nodes and get the root node from Huffman tree
 *
 *@param arbre [in] - Node pointer table of the Huffman tree
 *@param taille [in] - Number of nodes to sort
 *@param racine [out] - Pointer to the root node struct
 *
 *@return void
 */
void mergeNodesToRoot(struct noeud* arbre[256], uint32_t taille, struct noeud** racine){
	if(taille <= 256 ){
		struct noeud* newNode = 0;
			for(uint32_t i = 1; i < taille; i++){
				triArbre(arbre,taille);
				newNode = malloc(sizeof(struct noeud));
				newNode->c = 254;
				newNode->occurence = arbre[0]->occurence + arbre[1]->occurence;
				newNode->code = 0;
				newNode->tailleCode = 0;
				newNode->gauche = arbre[0];
				newNode->droite = arbre[1];
				arbre[0] = newNode;
				arbre[1] = NULL;
#if DEBUG_LEVEL == 4
				displayHuffmanNode(newNode);
#endif
			}
			*racine = arbre[0];
		}else{
			printf("<Error> (triArbre): taille must be less or equal to 256 !\r\n");
		}
}

/**
 * @brief Go through the nodes of Huffman tree
 *
 *@param ptrNoeud [in] - Pointer of the root node
 *
 *@return void
 */
void parcourirArbre(struct noeud* ptrNoeud){
	if (ptrNoeud->droite == NULL && ptrNoeud->gauche == NULL) {
		printf("je suis une feuille : %c\r\n", ptrNoeud->c);
	} else {
		printf("je suis un noeud\r\n");
		parcourirArbre(ptrNoeud->droite); // On va à droite
		parcourirArbre(ptrNoeud->gauche); // On va a gauche

	}
}

/**
 * @brief Go through the nodes of Huffman tree to create the code of each node
 * store it in compressedChar table and free all the allocated memory of the tree
 *
 *@param ptrNoeud [in] - Pointer of the root node
 *@param code [in]- Code of the current node
 *@param taille [in] - Size of the current node code
 *
 *@return void
 */
void creerCode(struct noeud* ptrNoeud, uint32_t code, uint32_t taille){
	if (ptrNoeud->droite == NULL && ptrNoeud->gauche == NULL) {
		ptrNoeud->tailleCode = taille;
		ptrNoeud->code = code;
		printf("%c \t code: %lu \t taille : %lu\r\n", ptrNoeud->c, ptrNoeud->code, ptrNoeud->tailleCode);
		compressedChar[ptrNoeud->c].code = ptrNoeud->code;
		compressedChar[ptrNoeud->c].tailleCode = ptrNoeud->tailleCode;
		free(ptrNoeud);
	} else {
		// On va à droite (On injecte un 0 à droite dans le code)
		creerCode(ptrNoeud->droite, code<<1, taille+1);
		// On va à gauche (On injecte un 1 à droite dans le code)
		creerCode(ptrNoeud->gauche, (code<<1)+1, taille+1);
		free(ptrNoeud);

	}
}

/**
 * @brief Create the compressed text in the @a compressedstr buffer and store the
 * size of the compressed text in a dedicated variable.
 *
 *@param compressedStr [out] - Compressed text string buffer
 *@param size[in] - Size of compressed text string buffer
 *@param tab [in] - Table of character codes
 *@param str [in] - Text string to compress
 *
 *@return void
 */
void createCompressedText(uint8_t* compressedStr, uint32_t size, struct charCode tab[256], uint8_t* str){
	uint32_t cursor = 0; 		//	Cursor to increment the memory address
	uint8_t left_bits = 8;		//	Bits left in the 8bit memory cell after writing the character code
	uint32_t code_buffer = 0;	//	Buffer to store the part of the code that is not already copied in the compressedstr table
	uint8_t overflow_bits = 0;	//	Number of bit that overflow from the 8 bit memory cell

	for (uint8_t* c = str; *c != '\0'; c++) {
		overflow_bits = 0;
		code_buffer = 0;
		do{
			if(overflow_bits == 0){
				if(((int)left_bits - (int)tab[*c].tailleCode) < 0){
					overflow_bits = tab[*c].tailleCode - left_bits;
					*(compressedStr + cursor) |= tab[*c].code >> overflow_bits;
					for (int i = 0; i < overflow_bits; ++i) {
						code_buffer |= tab[*c].code & (0x01 << i);
					}
					cursor ++;
					left_bits = 8;
				}else{
					left_bits -= tab[*c].tailleCode;
					*(compressedStr + cursor) |= tab[*c].code << left_bits;
				}
			}else{
				if(((int)left_bits - (int)overflow_bits) < 0){
					overflow_bits = overflow_bits - left_bits;
					*(compressedStr + cursor) |= code_buffer >> overflow_bits;
					for (int i = 0; i < overflow_bits; ++i) {
						code_buffer |= code_buffer & (0x01 << i);
					}
					cursor ++;
					left_bits = 8;
				}else{
					left_bits -= overflow_bits;
					*(compressedStr + cursor) |= code_buffer << left_bits;
					overflow_bits = 0;
				}
			}
		}while(overflow_bits > 0);

	}
	sizeCompressedText = cursor + 1;
}

/**
 * @brief Create the compressed text header in the @a headerStr buffer.
 *
 *@param compressedStr [in] - Compressed text string buffer
 *@param size[in] - Size of compressed text string
 *@param NbrCharacter [in] - Number of character in the original text string
 *@param charTab [in] - Table of character codes
 *@param tab [in] - table of occurence
 *@param headerStr [out] - Header buffer
 *
 *
 *@note The header buffer is dynamically allocated and must be freed after being send.
 *
 *@return void
 */
void createTransmitHeader(uint8_t* compressedstr, uint32_t size, uint32_t NbrCharacter, struct charCode charTab[256], uint32_t tab[256], uint8_t** headerStr){
	/*	2 Bytes for header size,
		2 Bytes for compressed string size,
		2 Bytes for the number of character of the original string */
	uint32_t headerSizeInBits = 6 * 8;
	uint16_t headerSizeInBytes = 0;
	uint16_t cursor = 0;
	for (int i = 0; i < 256; ++i) {
		if(tab[i] != 0){
			headerSizeInBits += 2 * 8; //	1 Byte for the ASCII code and 1 Byte for the Huffman code size
			headerSizeInBits += charTab[i].tailleCode;
		}
	}

	headerSizeInBytes = (uint16_t)(headerSizeInBits / 8);
	if (headerSizeInBits % 8 != 0){
		headerSizeInBytes += 1;	//	if the header size an exact value of Bytes we add 1 to have enough space
	}

	*headerStr = malloc(headerSizeInBytes);
	printf("Header size: %u\r\n",headerSizeInBytes);
	memcpy(*headerStr, (uint8_t*)&headerSizeInBytes, 2);
	printf("Header size: %u\r\n",(*headerStr)[0]);

	uint16_t buffer = (uint16_t)(size & 0xFFFF);
	printf("compressed size: %u\r\n",buffer);
	memcpy(&(*headerStr)[2], &buffer, 2);
	printf("compressed size: %u\r\n", (*headerStr)[2]);

	buffer = (uint16_t)(NbrCharacter & 0xFFFF);
	printf("number of char: %u, %u\r\n",((uint8_t*)(&buffer))[0], ((uint8_t*)(&buffer))[1]);
	memcpy(&(*headerStr)[4], &NbrCharacter, 2);
	printf("compressed size: %u\r\n", (*headerStr)[4]);

	for (int i = 0; i < 256; ++i) {
			if(tab[i] != 0){
				*(&(*headerStr)[6] + cursor) = i;
				*(&(*headerStr)[7] + cursor) = (uint8_t)charTab[i].tailleCode;

				uint8_t sizeCodeInBytes = (uint8_t)(charTab[i].tailleCode / 8) + (uint8_t)((charTab[i].tailleCode % 8 != 0)? 1 : 0 );
				memcpy((&(*headerStr)[8] + cursor), &charTab[i].code, sizeCodeInBytes);
				cursor += 2 + sizeCodeInBytes;
			}
		}

}
