#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "objet.h"

const char *STATUTS[] = {"En attente", "Correspondance trouvee", "Restitue"};


static void viderReste(const char *buf) {
    if (strchr(buf, '\n') == NULL) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) { }
    }
}

void lireLigne(const char *invite, char *dest, int taille) {
    printf("%s", invite);
    if (fgets(dest, taille, stdin) == NULL) {
        printf("\nFin de saisie. Au revoir.\n");
        exit(0);
    }
    viderReste(dest);
    dest[strcspn(dest, "\n")] = '\0';
    for (char *p = dest; *p; p++)
        if (*p == ';') *p = ',';
    if (dest[0] == '\0') strcpy(dest, "-");
}

int lireEntier(const char *invite) {
    char buf[32];
    char *fin;
    int n;
    while (1) {
        printf("%s", invite);
        if (fgets(buf, sizeof buf, stdin) == NULL) {
            printf("\nFin de saisie. Au revoir.\n");
            exit(0);
        }
        viderReste(buf);
        n = (int)strtol(buf, &fin, 10);
        if (fin != buf && (*fin == '\n' || *fin == '\0')) return n;
        printf("Entree invalide, tapez un nombre.\n");
    }
}

int dateValide(Date d) {
    return d.annee >= 2000 && d.annee <= 2100 &&
           d.mois  >= 1    && d.mois  <= 12   &&
           d.jour  >= 1    && d.jour  <= 31;
}

Date lireDate(void) {
    Date d;
    do {
        d.jour  = lireEntier("  Jour  : ");
        d.mois  = lireEntier("  Mois  : ");
        d.annee = lireEntier("  Annee : ");
        if (!dateValide(d)) printf("Date invalide, recommencez.\n");
    } while (!dateValide(d));
    return d;
}

static time_t versTime(Date d) {
    struct tm t;
    memset(&t, 0, sizeof t);
    t.tm_mday = d.jour;
    t.tm_mon  = d.mois - 1;
    t.tm_year = d.annee - 1900;
    t.tm_hour = 12;
    return mktime(&t);
}

int ecartJours(Date a, Date b) {
    double s = difftime(versTime(a), versTime(b));
    int j = (int)(s / 86400.0 + (s >= 0 ? 0.5 : -0.5));
    return j < 0 ? -j : j;
}

int egalesIgnoreCase(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) return 0;
        a++; b++;
    }
    return *a == '\0' && *b == '\0';
}

static int contientTexte(const char *texte, const char *motif) {
    char t[128], m[128];
    size_t i;
    for (i = 0; texte[i] && i < sizeof t - 1; i++) t[i] = (char)tolower((unsigned char)texte[i]);
    t[i] = '\0';
    for (i = 0; motif[i] && i < sizeof m - 1; i++) m[i] = (char)tolower((unsigned char)motif[i]);
    m[i] = '\0';
    return strstr(t, m) != NULL;
}


Objet *saisirObjet(int id) {
    Objet *o = (Objet *)malloc(sizeof(Objet));
    if (o == NULL) {
        printf("Erreur : memoire insuffisante.\n");
        return NULL;
    }
    o->id = id;
    lireLigne("  Type (cle, telephone, carte...) : ", o->type, sizeof o->type);
    lireLigne("  Description                     : ", o->description, sizeof o->description);
    lireLigne("  Couleur                         : ", o->couleur, sizeof o->couleur);
    lireLigne("  Lieu                            : ", o->lieu, sizeof o->lieu);
    printf("  Date :\n");
    o->date = lireDate();
    lireLigne("  Contact (tel / email)           : ", o->contact, sizeof o->contact);
    o->statut  = EN_ATTENTE;
    o->lien    = 0;
    o->suivant = NULL;
    return o;
}

int prochainId(const Objet *tete) {
    int max = 0;
    for (; tete != NULL; tete = tete->suivant)
        if (tete->id > max) max = tete->id;
    return max + 1;
}

void ajouterObjet(Objet **tete, Objet *nouveau) {
    nouveau->suivant = NULL;
    if (*tete == NULL) {
        *tete = nouveau;
        return;
    }
    Objet *courant = *tete;
    while (courant->suivant != NULL)
        courant = courant->suivant;
    courant->suivant = nouveau;
}

Objet *trouverParId(Objet *tete, int id) {
    while (tete != NULL && tete->id != id)
        tete = tete->suivant;
    return tete;
}

int supprimerObjet(Objet **tete, int id) {
    Objet *prec = NULL, *courant = *tete;
    while (courant != NULL && courant->id != id) {
        prec = courant;
        courant = courant->suivant;
    }
    if (courant == NULL) return 0;
    if (prec == NULL) *tete = courant->suivant;
    else              prec->suivant = courant->suivant;
    free(courant);
    return 1;
}

int supprimerObjetLie(Objet **liste, Objet *autre, int id) {
    Objet *o = trouverParId(*liste, id);
    if (o == NULL) return 0;
    if (o->lien != 0) {
        Objet *lie = trouverParId(autre, o->lien);
        if (lie != NULL) {
            lie->lien = 0;
            if (lie->statut == CORRESPONDANCE) lie->statut = EN_ATTENTE;
        }
    }
    return supprimerObjet(liste, id);
}

void modifierObjet(Objet *o) {
    printf("  1.Type  2.Description  3.Couleur  4.Lieu  5.Date  6.Contact  0.Annuler\n");
    int choix = lireEntier("  Champ a modifier : ");
    switch (choix) {
        case 1: lireLigne("  Nouveau type        : ", o->type, sizeof o->type); break;
        case 2: lireLigne("  Nouvelle description: ", o->description, sizeof o->description); break;
        case 3: lireLigne("  Nouvelle couleur    : ", o->couleur, sizeof o->couleur); break;
        case 4: lireLigne("  Nouveau lieu        : ", o->lieu, sizeof o->lieu); break;
        case 5: o->date = lireDate(); break;
        case 6: lireLigne("  Nouveau contact     : ", o->contact, sizeof o->contact); break;
        default: printf("  Modification annulee.\n"); return;
    }
    printf("  Objet modifie.\n");
}

void afficherObjet(const Objet *o) {
    printf("  [#%d] %s | %s | couleur: %s | lieu: %s | %02d/%02d/%04d | contact: %s | %s\n",
           o->id, o->type, o->description, o->couleur, o->lieu,
           o->date.jour, o->date.mois, o->date.annee, o->contact,
           STATUTS[o->statut]);
}

void afficherListe(const Objet *tete) {
    if (tete == NULL) {
        printf("  (liste vide)\n");
        return;
    }
    for (; tete != NULL; tete = tete->suivant)
        afficherObjet(tete);
}

int rechercherMulticritere(const Objet *tete, const char *type,
                           const char *lieu, int filtrerDate, Date d) {
    int nb = 0;
    for (; tete != NULL; tete = tete->suivant) {
        if (strcmp(type, "-") != 0 && !contientTexte(tete->type, type)) continue;
        if (strcmp(lieu, "-") != 0 && !contientTexte(tete->lieu, lieu)) continue;
        if (filtrerDate && ecartJours(tete->date, d) != 0) continue;
        afficherObjet(tete);
        nb++;
    }
    return nb;
}

void libererListe(Objet **tete) {
    Objet *courant = *tete;
    while (courant != NULL) {
        Objet *suivant = courant->suivant;
        free(courant);
        courant = suivant;
    }
    *tete = NULL;
}
