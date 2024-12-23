#ifndef TYPE_H_INCLUDED
#define TYPE_H_INCLUDED

typedef struct {
	char prenom[50];
	char nom[50];
	char ville_cp[50];
	char telephone[15];
	char adresse_mel[70];
	char profession[50];
	char date_naissance[11];
} Client;

#endif // TYPE_H_INCLUDED
