#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "objet.h"

#define MAX_CAT 100
#define TOP     5

typedef struct {
    char nom[50];
    int  nb;
} Compteur;

enum { PAR_TYPE, PAR_LIEU };

static int compter(const Objet *tete, int champ, Compteur tab[]) {
    int n = 0;
    for (; tete != NULL; tete = tete->suivant) {
        const char *valeur = (champ == PAR_TYPE) ? tete->type : tete->lieu;
        int i;
        for (i = 0; i < n; i++) {
            if (egalesIgnoreCase(tab[i].nom, valeur)) {
                tab[i].nb++;
                break;
            }
        }
        if (i == n && n < MAX_CAT) {
            strncpy(tab[n].nom, valeur, sizeof tab[n].nom - 1);
            tab[n].nom[sizeof tab[n].nom - 1] = '\0';
            tab[n].nb = 1;
            n++;
        }
    }
    return n;
}

static int comparerCompteurs(const void *a, const void *b) {
    return ((const Compteur *)b)->nb - ((const Compteur *)a)->nb;
}

static void afficherTop(const char *titre, const Objet *tete, int champ) {
    Compteur tab[MAX_CAT];
    int n = compter(tete, champ, tab);
    printf("\n  %s\n", titre);
    if (n == 0) {
        printf("   (aucune donnee)\n");
        return;
    }
    qsort(tab, n, sizeof(Compteur), comparerCompteurs);
    for (int i = 0; i < n && i < TOP; i++)
        printf("   %d. %-20s : %d\n", i + 1, tab[i].nom, tab[i].nb);
}

static int compterObjets(const Objet *tete, int statut) {
    int nb = 0;
    for (; tete != NULL; tete = tete->suivant)
        if (statut < 0 || tete->statut == statut) nb++;
    return nb;
}

void afficherStatistiques(const Objet *perdus, const Objet *trouves) {
    int nbPerdus   = compterObjets(perdus, -1);
    int nbTrouves  = compterObjets(trouves, -1);
    int nbRestitues = compterObjets(perdus, RESTITUE);
    int nbCorresp   = compterObjets(perdus, CORRESPONDANCE);

    printf("\n  ===== STATISTIQUES =====\n");
    printf("  Objets perdus declares   : %d\n", nbPerdus);
    printf("  Objets trouves declares  : %d\n", nbTrouves);
    printf("  Correspondances en cours : %d\n", nbCorresp);
    printf("  Objets restitues         : %d\n", nbRestitues);
    if (nbPerdus > 0)
        printf("  Taux de restitution      : %.1f %%\n",
               100.0 * nbRestitues / nbPerdus);
    else
        printf("  Taux de restitution      : -\n");

    afficherTop("Types d'objets les plus perdus :", perdus, PAR_TYPE);
    afficherTop("Lieux de perte les plus frequents :", perdus, PAR_LIEU);
}
