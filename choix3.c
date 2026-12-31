#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "FUNCTION.h"
#include <math.h>

void vider_conteneur(ListeConteneur *lc, ListeCamion *lcam, ListeCollecte *lcoll)
{
    if (lc->debut == NULL) {
        printf("aucun conteneur\n");
        return;
    }

    for (ElementConteneur *p = lc->debut; p != NULL; p = p->suiv)
        printf("conteneur id %d: valeur d'occupation: %.2f\n",p->data.id_cont, p->data.val_occup_cont);

    int id;
    printf("choisir l'id du conteneur a vider : ");
    if (scanf("%d", &id) != 1) {
        while (getchar() != '\n');
        printf("saisie invalide\n");
        return;
    }

    Conteneur *c=rechercher_conteneur(lc,id);
    if (c==NULL){
        printf("Conteneur invalide\n");
        return;}
    if (c->etat != 1) { printf("conteneur hors service\n"); return; }
    float vol = c->val_occup_cont;
    if (vol == 0) {
        printf("conteneur deja vide\n");
        return;
    }

    /*ElementCamion *ecam = lcam->debut;
    while (ecam != NULL && !(ecam->data.etat_dispo == 1 && ecam->data.max_occup_cam - ecam->data.val_occup_cam >= vol))
        ecam = ecam->suiv;
    if (ecam == NULL) {
        printf("aucun camion disponible\n");
        return;
    }*/
    Camion *ca=chercher_camion_proche(lcam,*c);
    if (ca==NULL) {
        printf("Aucun camion disponible\n");
        return; }

    Collecte col = format(*c, *ca, vol);
    if (!ajouter_collecte(lcoll, col)) {
        printf("erreur lors de l'ajout de la collecte\n");
        return;
    }
    ca->val_occup_cam+=vol;
    c->val_occup_cont = 0;
}

void dech_camion(ListeCamion *l)
{
    if (l->debut == NULL) {
        printf("aucun camion\n");
        return;
    }

    for (ElementCamion *p = l->debut; p != NULL; p = p->suiv)
        printf("camion id %d (%s): valeur d'occupation: %.2f\n",p->data.id_cam, p->data.matricule, p->data.val_occup_cam);

    int id;
    printf("choisir l'id du camion a vider : ");
    if (scanf("%d", &id) != 1) {
        while (getchar() != '\n');
        printf("saisie invalide\n");
        return;
    }

    ElementCamion *e = l->debut;
    while (e != NULL && e->data.id_cam != id)
        e = e->suiv;
    if (e == NULL) {
        printf("camion invalide\n");
        return;
    }

    e->data.val_occup_cam = 0;
}

void hist_collecte(ListeCollecte *l)
{
    if (l->debut == NULL) {
        printf("aucune collecte\n");
        return;
    }

    const char *ligne = "+----------+------------+--------+------------------+----------+\n";
    printf("%s", ligne);
    printf(C_NUM "| %-8s | %-10s | %-6s | %-16s | %-8s |\n" C_RESET,
           "Collecte","Conteneur","Camion","Date","Volume");
    printf("%s", ligne);
    for (ElementCollecte *p = l->debut; p != NULL; p = p->suiv)
        printf("| %-8d | %-10d | %-6d | %-16.16s | %8.2f |\n",
               p->data.id_collecte, p->data.id_cont, p->data.id_cam,
               p->data.date_hr_collecte, p->data.volume_collecte);
    printf("%s", ligne);
}
