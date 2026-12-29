#include <stdio.h>
#include <stdlib.h>
#include "FUNCTION.h"

/* 1 = ajoutee, 0 = echec (ID deja utilise ou memoire insuffisante) */
int ajouter_collecte(ListeCollecte *l, Collecte c){
    ElementCollecte *dernier = NULL;
    for (ElementCollecte *p = l->debut; p != NULL; p = p->suiv) {
        if (p->data.id_collecte == c.id_collecte) return 0;
        dernier = p;
    }
    ElementCollecte *n = malloc(sizeof(ElementCollecte));
    if (n == NULL) return 0;
    n->data = c;
    n->suiv = NULL;
    if (dernier == NULL) l->debut = n;
    else dernier->suiv = n;
    return 1;
}

/* ---------- zones ---------- */
int sauvegarder_zones(ListeZone *l, const char *nom_fichier){
    FILE *f = fopen(nom_fichier, "wb");
    if (f == NULL) return 0;
    int ok = 1;
    for (ElementZone *p = l->debut; p != NULL && ok; p = p->suiv)
        ok = fwrite(&p->data, sizeof(Zone), 1, f) == 1;
    if (fclose(f) != 0) ok = 0;
    return ok;
}

/* a appeler sur une liste vide */
int charger_zones(ListeZone *l, const char *nom_fichier){
    FILE *f = fopen(nom_fichier, "rb");
    if (f == NULL) return 0;
    Zone x;
    ElementZone *dernier = NULL;
    int ok = 1;
    while (fread(&x, sizeof(Zone), 1, f) == 1) {
        ElementZone *n = malloc(sizeof(ElementZone));
        if (n == NULL) { ok = 0; break; }
        n->data = x;
        n->suiv = NULL;
        if (dernier == NULL) l->debut = n;
        else dernier->suiv = n;
        dernier = n;
    }
    if (ferror(f)) ok = 0;
    fclose(f);
    return ok;
}

/* ---------- conteneurs ---------- */
int sauvegarder_conteneurs(ListeConteneur *l, const char *nom_fichier){
    FILE *f = fopen(nom_fichier, "wb");
    if (f == NULL) return 0;
    int ok = 1;
    for (ElementConteneur *p = l->debut; p != NULL && ok; p = p->suiv)
        ok = fwrite(&p->data, sizeof(Conteneur), 1, f) == 1;
    if (fclose(f) != 0) ok = 0;
    return ok;
}

/* a appeler sur une liste vide */
int charger_conteneurs(ListeConteneur *l, const char *nom_fichier){
    FILE *f = fopen(nom_fichier, "rb");
    if (f == NULL) return 0;
    Conteneur x;
    ElementConteneur *dernier = NULL;
    int ok = 1;
    while (fread(&x, sizeof(Conteneur), 1, f) == 1) {
        ElementConteneur *n = malloc(sizeof(ElementConteneur));
        if (n == NULL) { ok = 0; break; }
        n->data = x;
        n->suiv = NULL;
        if (dernier == NULL) l->debut = n;
        else dernier->suiv = n;
        dernier = n;
    }
    if (ferror(f)) ok = 0;
    fclose(f);
    return ok;
}

/* ---------- camions ---------- */
int sauvegarder_camions(ListeCamion *l, const char *nom_fichier){
    FILE *f = fopen(nom_fichier, "wb");
    if (f == NULL) return 0;
    int ok = 1;
    for (ElementCamion *p = l->debut; p != NULL && ok; p = p->suiv)
        ok = fwrite(&p->data, sizeof(Camion), 1, f) == 1;
    if (fclose(f) != 0) ok = 0;
    return ok;
}

/* a appeler sur une liste vide */
int charger_camions(ListeCamion *l, const char *nom_fichier){
    FILE *f = fopen(nom_fichier, "rb");
    if (f == NULL) return 0;
    Camion x;
    ElementCamion *dernier = NULL;
    int ok = 1;
    while (fread(&x, sizeof(Camion), 1, f) == 1) {
        ElementCamion *n = malloc(sizeof(ElementCamion));
        if (n == NULL) { ok = 0; break; }
        n->data = x;
        n->suiv = NULL;
        if (dernier == NULL) l->debut = n;
        else dernier->suiv = n;
        dernier = n;
    }
    if (ferror(f)) ok = 0;
    fclose(f);
    return ok;
}

/* ---------- collectes ---------- */
int sauvegarder_collectes(ListeCollecte *l, const char *nom_fichier){
    FILE *f = fopen(nom_fichier, "wb");
    if (f == NULL) return 0;
    int ok = 1;
    for (ElementCollecte *p = l->debut; p != NULL && ok; p = p->suiv)
        ok = fwrite(&p->data, sizeof(Collecte), 1, f) == 1;
    if (fclose(f) != 0) ok = 0;
    return ok;
}

/* a appeler sur une liste vide */
int charger_collectes(ListeCollecte *l, const char *nom_fichier){
    FILE *f = fopen(nom_fichier, "rb");
    if (f == NULL) return 0;
    Collecte x;
    ElementCollecte *dernier = NULL;
    int ok = 1;
    while (fread(&x, sizeof(Collecte), 1, f) == 1) {
        ElementCollecte *n = malloc(sizeof(ElementCollecte));
        if (n == NULL) { ok = 0; break; }
        n->data = x;
        n->suiv = NULL;
        if (dernier == NULL) l->debut = n;
        else dernier->suiv = n;
        dernier = n;
    }
    if (ferror(f)) ok = 0;
    fclose(f);
    return ok;
}
