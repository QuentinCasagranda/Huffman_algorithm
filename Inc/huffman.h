/*
 * huffman.h
 *
 *  Created on: Dec 1, 2026
 *      Author: Quentin Casagranda
 */

#ifndef HUFFMAN_H_
#define HUFFMAN_H_

	#define TAILLE_MAX_COMPRESS 500

	#define DEBUG_LEVEL 4

	struct noeud{
		uint8_t c;
		uint32_t occurence;
		uint32_t code;
		uint32_t tailleCode;
		struct noeud *gauche, *droite;
	};

	struct charCode{
		uint32_t code;
		uint32_t tailleCode;
	};

	//Texte non compressé
	extern uint8_t texte[];

	//Texte compressé
	extern uint8_t texteCompress[TAILLE_MAX_COMPRESS];

	//Tableau du nombre d'occurence de chaques caractère
	extern uint32_t tabCaractere[256];

	// Nombre de caractère total dans le texte non compressé
	extern uint32_t nbrCaractereTotal;

	//Nombre de caractère différent dans le texte non compressé
	extern uint32_t nbrCaractereDifferent;

	// Arbre de Huffman
	extern struct noeud* arbreHuffman[256];

	// Table of compressed character codes
	extern struct charCode compressedChar[256];

	// size of compressed text
	extern uint32_t sizeCompressedText;

	// Root of huffman tree
	extern struct noeud* racine;

	// Header buffer
	extern uint8_t* headerBuffer;

	void occurence (uint8_t* chaine, uint32_t tab[256]);
	void creerFeuille(struct noeud* arbre[256], uint32_t tab[256]);
	void afficherTabArbreHuffman(struct noeud* arbre[256], uint32_t taille);
	void triArbre(struct noeud* arbre[256], uint32_t taille);
	void mergeNodesToRoot(struct noeud* arbre[256], uint32_t taille, struct noeud** racine);
	void displayHuffmanNode(struct noeud* node);
	void parcourirArbre(struct noeud* ptrNoeud);
	void creerCode(struct noeud* ptrNoeud, uint32_t code, uint32_t taille);
	void createCompressedText(uint8_t* compressedstr, uint32_t size, struct charCode tab[256], uint8_t* str);
	void createTransmitHeader(uint8_t* compressedstr, uint32_t size, uint32_t NbrCharacter, struct charCode charTab[256], uint32_t tab[256], uint8_t** headerStr);

#endif /* HUFFMAN_H_ */
