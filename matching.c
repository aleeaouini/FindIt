#include <stdio.h>
#include <stdlib.h>
#include "objet.h"

typedef struct {
    Objet *perdu;
    Objet *trouve;
    int    score;
} Paire;

int calculerScore(const Objet *perdu, const Objet *trouve) {
    int score = 0;
    if (egalesIgnoreCase(perdu->type,    trouve->type))    score += 40;
    if (egalesIgnoreCase(perdu->couleur, trouve->couleur)) score += 25;
    if (egalesIgnoreCase(perdu->lieu,    trouve->lieu))    score += 25;

    int ecart = ecartJours(perdu->date, trouve->date);
    if (ecart <= 3)      score += 10;
    else if (ecart <= 7) score += 5;
    return score;
}

static int comparerPaires(const void *a, const void *b) {
    return ((const Paire *)b)->score - ((const Paire *)a)->score;
}

void menuCorrespondances(Objet *perdus, Objet *trouves) {
    int nb = 0;
    for (Objet *p = perdus; p != NULL; p = p->suivant) {
        if (p->statut != EN_ATTENTE) continue;
        for (Objet *t = trouves; t != NULL; t = t->suivant) {
            if (t->statut != EN_ATTENTE) continue;
            if (calculerScore(p, t) >= SEUIL_MATCH) nb++;
        }
    }
    if (nb == 0) {
        printf("  Aucune correspondance possible pour le moment.\n");
        return;
    }

    Paire *tab = (Paire *)malloc(nb * sizeof(Paire));
    if (tab == NULL) {
        printf("Erreur : memoire insuffisante.\n");
        return;
    }
    int i = 0;
    for (Objet *p = perdus; p != NULL; p = p->suivant) {
        if (p->statut != EN_ATTENTE) continue;
        for (Objet *t = trouves; t != NULL; t = t->suivant) {
            if (t->statut != EN_ATTENTE) continue;
            int s = calculerScore(p, t);
            if (s >= SEUIL_MATCH) {
                tab[i].perdu  = p;
                tab[i].trouve = t;
                tab[i].score  = s;
                i++;
            }
        }
    }
    qsort(tab, nb, sizeof(Paire), comparerPaires);

    printf("\n  === Correspondances possibles (score >= %d) ===\n", SEUIL_MATCH);
    for (i = 0; i < nb; i++) {
        printf("\n  Score %d%%\n", tab[i].score);
        printf("   PERDU  :"); afficherObjet(tab[i].perdu);
        printf("   TROUVE :"); afficherObjet(tab[i].trouve);
    }
    free(tab);

    printf("\n");
    int idP = lireEntier("  ID perdu a valider (0 pour passer) : ");
    if (idP == 0) return;
    int idT = lireEntier("  ID trouve correspondant            : ");

    Objet *p = trouverParId(perdus, idP);
    Objet *t = trouverParId(trouves, idT);
    if (p == NULL || t == NULL) {
        printf("  ID introuvable.\n");
        return;
    }
    if (p->statut != EN_ATTENTE || t->statut != EN_ATTENTE) {
        printf("  Un des deux objets est deja traite.\n");
        return;
    }
    p->statut = CORRESPONDANCE;  p->lien = t->id;
    t->statut = CORRESPONDANCE;  t->lien = p->id;
    printf("  Correspondance validee ! Contact proprietaire : %s | contact trouveur : %s\n",
           p->contact, t->contact);
}
