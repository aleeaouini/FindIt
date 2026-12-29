#include <stdio.h>
#include <stdlib.h>
#include "objet.h"


int sauvegarderListe(const char *nom, const Objet *tete) {
    FILE *f = fopen(nom, "w");
    if (f == NULL) return 0;
    for (; tete != NULL; tete = tete->suivant) {
        fprintf(f, "%d;%s;%s;%s;%s;%d;%d;%d;%s;%d;%d\n",
                tete->id, tete->type, tete->description, tete->couleur,
                tete->lieu, tete->date.jour, tete->date.mois, tete->date.annee,
                tete->contact, tete->statut, tete->lien);
    }
    fclose(f);
    return 1;
}
int chargerListe(const char *nom, Objet **tete) {
    FILE *f = fopen(nom, "r");
    if (f == NULL) return -1;

    char ligne[512];
    int nb = 0;
    while (fgets(ligne, sizeof ligne, f) != NULL) {
        Objet *o = (Objet *)malloc(sizeof(Objet));
        if (o == NULL) break;
        int lus = sscanf(ligne,
                         "%d;%29[^;];%99[^;];%19[^;];%49[^;];%d;%d;%d;%49[^;];%d;%d",
                         &o->id, o->type, o->description, o->couleur, o->lieu,
                         &o->date.jour, &o->date.mois, &o->date.annee,
                         o->contact, &o->statut, &o->lien);
        if (lus == 11 && o->statut >= EN_ATTENTE && o->statut <= RESTITUE) {
            ajouterObjet(tete, o);
            nb++;
        } else {
            free(o);
        }
    }
    fclose(f);
    return nb;
}
