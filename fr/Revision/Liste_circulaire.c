#include <stdio.h>
#include <stdlib.h>

typedef struct Noeud {
    int valeur;
    struct Noeud *suivant;
} Noeud;

typedef struct {
    Noeud *tete;
    Noeud *queue;   /* recommandé pour O(1) */
    int nbElements;
} ListeCirculaire;

/* Prototypes */
Noeud* creerNoeud(int val);
ListeCirculaire creerListeCirculaire(void);
void insererTeteCirc(ListeCirculaire *l, int val);
void insererFinCirc(ListeCirculaire *l, int val);
void supprimerTeteCirc(ListeCirculaire *l);
void supprimerValeurCirc(ListeCirculaire *l, int val);
void parcourirCirculaire(ListeCirculaire *l);
void afficherCirculaire(ListeCirculaire *l);
void libererCirculaire(ListeCirculaire *l);

int main(void) {
    ListeCirculaire l = creerListeCirculaire();

    /* Insertions */
    insererTeteCirc(&l, 10);
    insererTeteCirc(&l, 20);
    insererFinCirc(&l, 30);
    insererFinCirc(&l, 40);

    printf("Après insertions :\n");
    afficherCirculaire(&l);

    /* Suppressions */
    supprimerTeteCirc(&l);
    printf("Après suppression tête :\n");
    afficherCirculaire(&l);

    supprimerValeurCirc(&l, 30);
    printf("Après suppression valeur 30 :\n");
    afficherCirculaire(&l);

    libererCirculaire(&l);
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

/* Création d'une liste circulaire vide */
ListeCirculaire creerListeCirculaire(void) {
    ListeCirculaire l;
    l.tete = NULL;
    l.queue = NULL;
    l.nbElements = 0;
    return l;
}

/* 1. Insertion en tête — O(1) (grâce à queue) */
void insererTeteCirc(ListeCirculaire *l, int val) {
    Noeud *n = creerNoeud(val);
    if (n == NULL) return;
    if (l->tete == NULL) {
        l->tete = n;
        l->queue = n;
        n->suivant = n;
    } else {
        n->suivant = l->tete;
        l->queue->suivant = n;
        l->tete = n;
    }
    l->nbElements++;
}

/* 2. Insertion en fin — O(1) (grâce à queue) */
void insererFinCirc(ListeCirculaire *l, int val) {
    Noeud *n = creerNoeud(val);
    if (n == NULL) return;
    if (l->tete == NULL) {
        l->tete = n;
        l->queue = n;
        n->suivant = n;
    } else {
        n->suivant = l->tete;
        l->queue->suivant = n;
        l->queue = n;
    }
    l->nbElements++;
}

/* 3. Suppression en tête — O(1) */
void supprimerTeteCirc(ListeCirculaire *l) {
    if (l->tete == NULL) return;
    if (l->tete == l->queue) {
        /* Un seul élément */
        free(l->tete);
        l->tete = NULL;
        l->queue = NULL;
        l->nbElements = 0;
        return;
    }
    Noeud *tmp = l->tete;
    l->tete = tmp->suivant;
    l->queue->suivant = l->tete;
    free(tmp);
    l->nbElements--;
}

/* 4. Suppression par valeur (début, milieu, fin) — O(n) */
void supprimerValeurCirc(ListeCirculaire *l, int val) {
    if (l->tete == NULL) return;
    Noeud *courant = l->tete;
    Noeud *prec = NULL;

    /* Cas particulier : un seul élément */
    if (l->tete == l->queue) {
        if (l->tete->valeur == val) {
            free(l->tete);
            l->tete = NULL;
            l->queue = NULL;
            l->nbElements = 0;
        }
        return;
    }

    /* Recherche du nœud et du précédent */
    do {
        if (courant->valeur == val) break;
        prec = courant;
        courant = courant->suivant;
    } while (courant != l->tete);

    if (courant->valeur != val) return;  /* Absent */

    /* Décrochage */
    if (prec == NULL) {
        /* Début */
        l->tete = courant->suivant;
        l->queue->suivant = l->tete;
    } else {
        /* Milieu ou fin */
        prec->suivant = courant->suivant;
        if (courant == l->queue)
            l->queue = prec;
    }
    free(courant);
    l->nbElements--;
}

/* Parcours circulaire */
void parcourirCirculaire(ListeCirculaire *l) {
    if (l->tete == NULL) return;
    Noeud *courant = l->tete;
    do {
        printf("%d ", courant->valeur);
        courant = courant->suivant;
    } while (courant != l->tete);
    printf("\n");
}

/* Affichage formaté */
void afficherCirculaire(ListeCirculaire *l) {
    if (l->tete == NULL) {
        printf("[VIDE]\n");
        return;
    }
    printf("[");
    Noeud *courant = l->tete;
    do {
        printf("%d", courant->valeur);
        if (courant->suivant != l->tete) printf(" -> ");
        courant = courant->suivant;
    } while (courant != l->tete);
    printf(" -> (retour tete)]\n");
    printf("Taille : %d\n", l->nbElements);
}

/* Libération complète */
void libererCirculaire(ListeCirculaire *l) {
    if (l->tete == NULL) return;
    Noeud *courant = l->tete->suivant;
    while (courant != l->tete) {
        Noeud *tmp = courant;
        courant = courant->suivant;
        free(tmp);
    }
    free(l->tete);
    l->tete = NULL;
    l->queue = NULL;
    l->nbElements = 0;
}