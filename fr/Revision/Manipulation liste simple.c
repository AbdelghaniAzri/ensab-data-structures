#include <stdio.h>
#include <stdlib.h>

typedef struct Noeud {
    int valeur;
    struct Noeud *suivant;
} Noeud;

typedef struct {
    Noeud *tete;
    int nbElements;   /* suivi en O(1) */
} Liste;

/* Prototypes */
Noeud* creerNoeud(int val);
Liste creerListe(void);
void insererTete(Liste *l, int val);
void insererApres(Liste *l, Noeud *p, int val);
void insererFin(Liste *l, int val);
void supprimerTete(Liste *l);
void supprimerValeur(Liste *l, int val);
void supprimerFin(Liste *l);
void parcourir(Liste l);
void afficher(Liste l);
void libererListe(Liste *l);

int main(void) {
    Liste l = creerListe();

    /* Insertions */
    insererTete(&l, 10);
    insererTete(&l, 20);
    insererFin(&l, 30);
    insererApres(&l, l.tete, 15);   /* après 20 */

    printf("Après insertions :\n");
    afficher(l);

    /* Suppressions */
    supprimerTete(&l);
    printf("Après suppression tête :\n");
    afficher(l);

    supprimerValeur(&l, 15);
    printf("Après suppression valeur 15 :\n");
    afficher(l);

    supprimerFin(&l);
    printf("Après suppression fin :\n");
    afficher(l);

    libererListe(&l);
    return 0;
}

/* Création d'un nœud */
Noeud* creerNoeud(int val) {
    Noeud *n = malloc(sizeof(Noeud));
    if (n == NULL) return NULL;
    n->valeur = val;
    n->suivant = NULL;
    return n;
}

/* Création d'une liste vide */
Liste creerListe(void) {
    Liste l;
    l.tete = NULL;
    l.nbElements = 0;
    return l;
}

/* 1. Insertion en tête — O(1) */
void insererTete(Liste *l, int val) {
    Noeud *n = creerNoeud(val);
    if (n == NULL) return;
    n->suivant = l->tete;
    l->tete = n;
    l->nbElements++;
}

/* 2. Insertion après un nœud p — O(1) */
void insererApres(Liste *l, Noeud *p, int val) {
    if (p == NULL) return;
    Noeud *n = creerNoeud(val);
    if (n == NULL) return;
    n->suivant = p->suivant;
    p->suivant = n;
    l->nbElements++;
}

/* 3. Insertion en fin — O(n) */
void insererFin(Liste *l, int val) {
    Noeud *n = creerNoeud(val);
    if (n == NULL) return;
    if (l->tete == NULL) {
        l->tete = n;
    } else {
        Noeud *courant = l->tete;
        while (courant->suivant != NULL)
            courant = courant->suivant;
        courant->suivant = n;
    }
    l->nbElements++;
}

/* 1. Suppression en tête — O(1) */
void supprimerTete(Liste *l) {
    if (l->tete == NULL) return;
    Noeud *tmp = l->tete;
    l->tete = tmp->suivant;
    free(tmp);
    l->nbElements--;
}

/* 2. Suppression par valeur (début, milieu, fin) — O(n) */
void supprimerValeur(Liste *l, int val) {
    Noeud *courant = l->tete;
    Noeud *prec = NULL;

    /* Recherche du nœud et du précédent */
    while (courant != NULL && courant->valeur != val) {
        prec = courant;
        courant = courant->suivant;
    }
    if (courant == NULL) return;  /* Absent */

    /* Décrochage */
    if (prec == NULL)
        l->tete = courant->suivant;      /* Début */
    else
        prec->suivant = courant->suivant; /* Milieu ou fin */

    free(courant);
    l->nbElements--;
}

/* 3. Suppression en fin — O(n) */
void supprimerFin(Liste *l) {
    if (l->tete == NULL) return;
    if (l->tete->suivant == NULL) {
        free(l->tete);
        l->tete = NULL;
        l->nbElements--;
        return;
    }
    Noeud *courant = l->tete;
    while (courant->suivant->suivant != NULL)
        courant = courant->suivant;
    free(courant->suivant);
    courant->suivant = NULL;
    l->nbElements--;
}

/* Parcours (affichage simple) */
void parcourir(Liste l) {
    Noeud *courant = l.tete;
    while (courant != NULL) {
        printf("%d ", courant->valeur);
        courant = courant->suivant;
    }
    printf("\n");
}

/* Affichage formaté */
void afficher(Liste l) {
    printf("[");
    Noeud *courant = l.tete;
    while (courant != NULL) {
        printf("%d", courant->valeur);
        if (courant->suivant != NULL) printf(" -> ");
        courant = courant->suivant;
    }
    printf(" -> NULL]\n");
    printf("Taille : %d\n", l.nbElements);
}

/* Libération complète */
void libererListe(Liste *l) {
    Noeud *courant = l->tete;
    while (courant != NULL) {
        Noeud *tmp = courant;
        courant = courant->suivant;
        free(tmp);
    }
    l->tete = NULL;
    l->nbElements = 0;
}