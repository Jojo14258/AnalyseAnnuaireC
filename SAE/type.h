#ifndef TYPE_H_INCLUDED
#define TYPE_H_INCLUDED

typedef struct {
	char *prenom;
	char *nom;
	char *ville;
	char *cp;
	char *telephone;
	char *adresse_mel;
	char *profession;
	char date_naissance[11];
	char age[4];
} Client;

#endif // TYPE_H_INCLUDED
