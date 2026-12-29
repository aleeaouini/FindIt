
#ifndef OBJET_H
#define OBJET_H

/* ===== Statuts d'un objet ===== */
#define EN_ATTENTE      0
#define CORRESPONDANCE  1
#define RESTITUE        2

#define SEUIL_MATCH     60

/* ===== Structures ===== */
typedef struct {
    int jour, mois, annee;
} Date;

typedef struct Objet {
    int  id;
    char type[30];
    char description[100];
    char couleur[20];
    char lieu[50];
    Date date;
    char contact[50];
    int  statut;            /* EN_ATTENTE, CORRESPONDANCE, RESTITUE */
    int  lien;              /* id de l'objet correspondant (0 = aucun) */
    struct Objet *suivant;  /* liste chainee */
} Objet;

extern const char *STATUTS[];

/* ===== objet.c : saisie et utilitaires ===== */
void   lireLigne(const char *invite, char *dest, int taille);
int    lireEntier(const char *invite);
Date   lireDate(void);
int    dateValide(Date d);
int    ecartJours(Date a, Date b);
int    egalesIgnoreCase(const char *a, const char *b);

/* ===== objet.c : liste chainee ===== */
Objet *saisirObjet(int id);
int    prochainId(const Objet *tete);
void   ajouterObjet(Objet **tete, Objet *nouveau);
Objet *trouverParId(Objet *tete, int id);
int    supprimerObjet(Objet **tete, int id);
int    supprimerObjetLie(Objet **liste, Objet *autre, int id);
void   modifierObjet(Objet *o);
void   afficherObjet(const Objet *o);
void   afficherListe(const Objet *tete);
int    rechercherMulticritere(const Objet *tete, const char *type,
                              const char *lieu, int filtrerDate, Date d);
void   libererListe(Objet **tete);

/* ===== matching.c ===== */
int    calculerScore(const Objet *perdu, const Objet *trouve);
void   menuCorrespondances(Objet *perdus, Objet *trouves);

/* ===== fichier.c ===== */
int    sauvegarderListe(const char *nom, const Objet *tete);
int    chargerListe(const char *nom, Objet **tete);

/* ===== stats.c ===== */
void   afficherStatistiques(const Objet *perdus, const Objet *trouves);

#endif
