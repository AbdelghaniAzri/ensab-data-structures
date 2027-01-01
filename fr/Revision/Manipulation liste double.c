#include <stdio.h>
#include <stdlib.h>

typedef struct NoeudDouble {
    int valeur;
    struct NoeudDouble *precedent;
    struct NoeudDouble *suivant;
} NoeudDouble;

typedef struct {
    NoeudDouble *tete;
    NoeudDouble *queue;
    int nbElements;
} ListeDouble;

/* Prototypes */
NoeudDouble* creerNoeudDouble(int val);
ListeDouble creerListeDouble(void);
void insererTeteDouble(ListeDouble *l, int val);
void insererApresDouble(ListeDouble *l, NoeudDouble *p, int val);
void insererFinDouble(ListeDouble *l, int val);
void supprimerTeteDouble(ListeDouble *l);
void supprimerValeurDouble(ListeDouble *l, int val);
void supprimerFinDouble(ListeDouble *l);
void parcourirAvant(ListeDouble l);
void parcourirArriere(ListeDouble l);
void afficher(ListeDouble l);
void libererListeDouble(ListeDouble *l);

int main(void) {
    ListeDouble l = creerListeDouble();

    /* Insertions */
    insererTeteDouble(&l, 10);
    insererTeteDouble(&l, 20);
    insererFinDouble(&l, 30);
    insererApresDouble(&l, l.tete, 15);   /* après 20 */

    printf("Après insertions :\n");
    afficher(l);

    /* Suppressions */
    supprimerTeteDouble(&l);
    printf("Après suppression tête :\n");
    afficher(l);

    supprimerValeurDouble(&l, 15);
    printf("Après suppression valeur 15 :\n");
    afficher(l);

    supprimerFinDouble(&l);
    printf("Après suppression fin :\n");
    afficher(l);

    libererListeDouble(&l);
    return 0;
}

/* Création d'un nœud */
NoeudDouble* creerNoeudDouble(int val) {
    NoeudDouble *n = malloc(sizeof(NoeudDouble));
    if (n == NULL) return NULL;
    n->valeur = val;
    n->precedent = NULL;
    n->suivant = NULL;
    return n;
}

/* Création d'une liste vide */
ListeDouble creerListeDouble(void) {
    ListeDouble l;
    l.tete = NULL;
    l.queue = NULL;
    l.nbElements = 0;
    return l;
}

/* 1. Insertion en tête — O(1) */
void insererTeteDouble(ListeDouble *l, int val) {
    NoeudDouble *n = creerNoeudDouble(val);
    if (n == NULL) return;
    n->suivant = l->tete;
    if (l->tete != NULL)
        l->tete->precedent = n;
    else
        l->queue = n;   /* liste vide */
    l->tete = n;
    l->nbElements++;
}

/* 2. Insertion après un nœud p — O(1) */
void insererApresDouble(ListeDouble *l, NoeudDouble *p, int val) {
    if (p == NULL) return;
    NoeudDouble *n = creerNoeudDouble(val);
    if (n == NULL) return;
    n->suivant = p->suivant;
    n->precedent = p;
    if (p->suivant != NULL)
        p->suivant->precedent = n;
    else
        l->queue = n;   /* insertion en fin */
    p->suivant = n;
    l->nbElements++;
}

/* 3. Insertion en fin — O(1) (grâce à `queue`) */
void insererFinDouble(ListeDouble *l, int val) {
    NoeudDouble *n = creerNoeudDouble(val);
    if (n == NULL) return;
    n->precedent = l->queue;
    if (l->queue != NULL)
        l->queue->suivant = n;
    else
        l->tete = n;    /* liste vide */
    l->queue = n;
    l->nbElements++;
}

/* 1. Suppression en tête — O(1) */
void supprimerTeteDouble(ListeDouble *l) {
    if (l->tete == NULL) return;
    NoeudDouble *tmp = l->tete;
    l->tete = tmp->suivant;
    if (l->tete != NULL)
        l->tete->precedent = NULL;
    else
        l->queue = NULL;   /* liste vide */
    free(tmp);
    l->nbElements--;
}

/* 2. Suppression par valeur (début, milieu, fin) — O(n) */
void supprimerValeurDouble(ListeDouble *l, int val) {
    NoeudDouble *courant = l->tete;
    while (courant != NULL && courant->valeur != val)
        courant = courant->suivant;
    if (courant == NULL) return;   /* Absent */

    /* Décrochage */
    if (courant->precedent != NULL)
        courant->precedent->suivant = courant->suivant;
    else
        l->tete = courant->suivant;       /* Début */

    if (courant->suivant != NULL)
        courant->suivant->precedent = courant->precedent;
    else
        l->queue = courant->precedent;    /* Fin */

    free(courant);
    l->nbElements--;
}

/* 3. Suppression en fin — O(1) (grâce à `queue`) */
void supprimerFinDouble(ListeDouble *l) {
    if (l->queue == NULL) return;
    NoeudDouble *tmp = l->queue;
    l->queue = tmp->precedent;
    if (l->queue != NULL)
        l->queue->suivant = NULL;
    else
        l->tete = NULL;   /* liste vide */
    free(tmp);
    l->nbElements--;
}

/* Parcours avant (tete -> queue) */
void parcourirAvant(ListeDouble l) {
    NoeudDouble *courant = l.tete;
    while (courant != NULL) {
        printf("%d ", courant->valeur);
        courant = courant->suivant;
    }
    printf("\n");
}

/* Parcours arrière (queue -> tete) */
void parcourirArriere(ListeDouble l) {
    NoeudDouble *courant = l.queue;
    while (courant != NULL) {
        printf("%d ", courant->valeur);
        courant = courant->precedent;
    }
    printf("\n");
}

/* Affichage formaté */
void afficher(ListeDouble l) {
    printf("[");
    NoeudDouble *courant = l.tete;
    while (courant != NULL) {
        printf("%d", courant->valeur);
        if (courant->suivant != NULL) printf(" <-> ");
        courant = courant->suivant;
    }
    printf(" -> NULL]\n");
    printf("Taille : %d\n", l.nbElements);
}

/* Libération complète */
void libererListeDouble(ListeDouble *l) {
    NoeudDouble *courant = l->tete;
    while (courant != NULL) {
        NoeudDouble *tmp = courant;
        courant = courant->suivant;
        free(tmp);
    }
    l->tete = NULL;
    l->queue = NULL;
    l->nbElements = 0;
}