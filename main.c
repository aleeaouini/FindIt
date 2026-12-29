#include <stdio.h>
#include <stdlib.h>
#include "objet.h"

#define FICHIER_PERDUS  "perdus.txt"
#define FICHIER_TROUVES "trouves.txt"

static void afficherMenu(void) {
    printf("\n========================================\n");
    printf("   FindIt - Objets perdus et trouves\n");
    printf("========================================\n");
    printf(" 1. Declarer un objet PERDU\n");
    printf(" 2. Declarer un objet TROUVE\n");
    printf(" 3. Afficher les objets perdus\n");
    printf(" 4. Afficher les objets trouves\n");
    printf(" 5. Rechercher (type / lieu / date)\n");
    printf(" 6. Modifier un objet\n");
    printf(" 7. Supprimer un objet\n");
    printf(" 8. Correspondances (matching)\n");
    printf(" 9. Restituer un objet\n");
    printf("10. Statistiques\n");
    printf("11. Sauvegarder\n");
    printf("12. Charger\n");
    printf(" 0. Quitter\n");
    printf("----------------------------------------\n");
}

static int choisirListe(void) {
    int c;
    do {
        c = lireEntier("  Liste (1 = perdus, 2 = trouves) : ");
    } while (c != 1 && c != 2);
    return c;
}

static void declarer(Objet **liste, const char *nom) {
    printf("\n  --- Declaration d'un objet %s ---\n", nom);
    Objet *o = saisirObjet(prochainId(*liste));
    if (o == NULL) return;
    ajouterObjet(liste, o);
    printf("  Objet enregistre avec l'ID #%d.\n", o->id);
}

static void rechercher(Objet *perdus, Objet *trouves) {
    int liste = choisirListe();
    char type[30], lieu[50];
    Date d = {0, 0, 0};

    printf("  (tapez - pour ignorer un critere)\n");
    lireLigne("  Type : ", type, sizeof type);
    lireLigne("  Lieu : ", lieu, sizeof lieu);
    int filtrerDate = lireEntier("  Filtrer par date ? (1 = oui, 0 = non) : ") == 1;
    if (filtrerDate) d = lireDate();

    printf("\n");
    int nb = rechercherMulticritere(liste == 1 ? perdus : trouves,
                                    type, lieu, filtrerDate, d);
    if (nb == 0) printf("  Aucun resultat.\n");
    else         printf("  %d resultat(s).\n", nb);
}

static void modifier(Objet *perdus, Objet *trouves) {
    int liste = choisirListe();
    int id = lireEntier("  ID de l'objet a modifier : ");
    Objet *o = trouverParId(liste == 1 ? perdus : trouves, id);
    if (o == NULL) {
        printf("  Objet introuvable.\n");
        return;
    }
    afficherObjet(o);
    modifierObjet(o);
}

static void supprimer(Objet **perdus, Objet **trouves) {
    int liste = choisirListe();
    int id = lireEntier("  ID de l'objet a supprimer : ");
    int ok;
    if (liste == 1) ok = supprimerObjetLie(perdus, *trouves, id);
    else            ok = supprimerObjetLie(trouves, *perdus, id);
    printf(ok ? "  Objet supprime.\n" : "  Objet introuvable.\n");
}

static void restituer(Objet *perdus, Objet *trouves) {
    int id = lireEntier("  ID de l'objet PERDU a restituer : ");
    Objet *p = trouverParId(perdus, id);
    if (p == NULL) {
        printf("  Objet introuvable.\n");
        return;
    }
    if (p->statut == RESTITUE) {
        printf("  Cet objet a deja ete restitue.\n");
        return;
    }
    if (p->lien == 0) {
        printf("  Aucune correspondance validee : utilisez d'abord l'option 8.\n");
        return;
    }
    Objet *t = trouverParId(trouves, p->lien);
    p->statut = RESTITUE;
    if (t != NULL) t->statut = RESTITUE;
    printf("  Restitution enregistree !\n");
    printf("  Contact proprietaire : %s\n", p->contact);
    if (t != NULL) printf("  Contact trouveur     : %s\n", t->contact);
}

static void sauvegarder(Objet *perdus, Objet *trouves) {
    int a = sauvegarderListe(FICHIER_PERDUS, perdus);
    int b = sauvegarderListe(FICHIER_TROUVES, trouves);
    if (a && b) printf("  Donnees sauvegardees (%s, %s).\n", FICHIER_PERDUS, FICHIER_TROUVES);
    else        printf("  Erreur lors de la sauvegarde.\n");
}

static void charger(Objet **perdus, Objet **trouves) {
    libererListe(perdus);
    libererListe(trouves);
    int a = chargerListe(FICHIER_PERDUS, perdus);
    int b = chargerListe(FICHIER_TROUVES, trouves);
    if (a < 0 && b < 0) printf("  Aucun fichier de sauvegarde trouve.\n");
    else printf("  %d objet(s) perdu(s) et %d objet(s) trouve(s) charges.\n",
                a < 0 ? 0 : a, b < 0 ? 0 : b);
}

/* ------------------------------------------------------------------ */

int main(void) {
    Objet *perdus  = NULL;
    Objet *trouves = NULL;
    int choix;

    charger(&perdus, &trouves);

    do {
        afficherMenu();
        choix = lireEntier("Votre choix : ");
        printf("\n");

        switch (choix) {
            case 1:  declarer(&perdus, "perdu");   break;
            case 2:  declarer(&trouves, "trouve"); break;
            case 3:  afficherListe(perdus);        break;
            case 4:  afficherListe(trouves);       break;
            case 5:  rechercher(perdus, trouves);  break;
            case 6:  modifier(perdus, trouves);    break;
            case 7:  supprimer(&perdus, &trouves); break;
            case 8:  menuCorrespondances(perdus, trouves); break;
            case 9:  restituer(perdus, trouves);   break;
            case 10: afficherStatistiques(perdus, trouves); break;
            case 11: sauvegarder(perdus, trouves); break;
            case 12: charger(&perdus, &trouves);   break;
            case 0:  break;
            default: printf("  Choix invalide.\n");
        }
    } while (choix != 0);

    sauvegarder(perdus, trouves);
    libererListe(&perdus);
    libererListe(&trouves);
    printf("Au revoir !\n");
    return 0;
}
