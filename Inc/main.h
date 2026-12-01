
#ifndef MAIN_H_
#define MAIN_H_

	#define INPUT_MODE 	0
	#define OUTPUT_MODE	1
	#define ALT_MODE 	2
	#define ANALOG_MODE	3

	#define BITMASK_1BITS	0b1
	#define BITMASK_2BITS	0b11
	#define BITMASK_3BITS	0b111
	#define BITMASK_4BITS	0b1111
	#define BITMASK_5BITS	0b11111

	#define TAILLE_MAX_COMPRESS 500

	#define DEBUG_LEVEL 4

	struct noeud{
		uint8_t c;
		uint32_t occurence;
		uint32_t code;
		uint32_t tailleCode;
		struct noeud *gauche, *droite;
	};


	void occurence (uint8_t* chaine, uint32_t tab[256]);
	void creerFeuille(struct noeud* arbre[256], uint32_t tab[256]);

#endif
