#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "FUNCTION.h"

Zone saisir_zone(){
    Zone z;
    printf("saisir l'id de la zone = ");
    scanf("%d",&z.id_zone);
    printf("saisir le nom de la zone =");
    scanf(" %49[^\n]",z.nom_zone);
    printf("saisir la description de la zone =");
    scanf(" %99[^\n]",z.description);
    return z;
}
void init_ListeZone(ListeZone* lz){
    lz->debut = NULL;
}
void ajoutZone_en_debut(ListeZone*lz,Zone z){
    ElementZone* nouvZ;
    nouvZ=(ElementZone*)malloc(sizeof(ElementZone));
    nouvZ->data=z;
    if (lz->debut==NULL) {
            nouvZ->suiv=NULL;
            lz->debut=nouvZ;
    }
    else {
        nouvZ->suiv=lz->debut;
        lz->debut=nouvZ;
    }
}
void ajoutZone_en_fin(ListeZone *lz, Zone z){
    ElementZone *nouvZ = malloc(sizeof(ElementZone));
    if (nouvZ == NULL) return;
    nouvZ->data = z;
    nouvZ->suiv = NULL;
    if (lz->debut == NULL) {
        lz->debut = nouvZ;
        return;
    }
    ElementZone *parc = lz->debut;
    while (parc->suiv != NULL)
        parc = parc->suiv;
    parc->suiv = nouvZ;
}
int valider_zoneZ(ListeZone *lz,Zone z){
    if (lz->debut == NULL) return 1;
    ElementZone* parc;
    parc=lz->debut;
    while (parc!=NULL){
        if (z.id_zone==parc->data.id_zone) return 0;
        parc=parc->suiv;
    }
    return 1;
}
void ajouter_zone(ListeZone*lz,Zone z){
    if (valider_zoneZ(lz,z)==0) printf("Zone Inexistante !\n");
    else
    {
        int choix;
        printf (C_NUM "1." C_RESET " ajout en tete\n");
        printf (C_NUM "2." C_RESET " ajout en queue\n");
        printf(C_PROMPT "choix d'ajout: \n" C_RESET);
        scanf("%d",&choix);
        switch(choix)
        {
            case 1: ajoutZone_en_debut(lz,z);break;
            case 2: ajoutZone_en_fin(lz,z);break;
            default: printf("choix invalide!\n");
        }
    }
}
void suppr_zone_Z(ListeZone *lz, Zone z){
    ElementZone *parc = lz->debut, *preced = NULL;
    while (parc != NULL && parc->data.id_zone != z.id_zone) {
        preced = parc;
        parc = parc->suiv;
    }
    if (parc == NULL) return;
    if (preced == NULL)
        lz->debut = parc->suiv;
    else
        preced->suiv = parc->suiv;
    free(parc);
}
void supprimer_zone(ListeZone *lz, Zone z){
    if (lz->debut==NULL) return;
    if (valider_zoneZ(lz,z)==1) printf("Zone Inexistante !\n");
    else {
        suppr_zone_Z(lz,z);
    }
}
#define LIGNE_ZONE "+------+----------------------+------------------------------------------+\n"

/* une ligne du tableau */
void afficher_Zone(Zone z){
    printf("| %-4d | %-20.20s | %-40.40s |\n", z.id_zone, z.nom_zone, z.description);
}
void afficher_ListeZone(ListeZone*lz){
    if (lz->debut==NULL){
        printf("la liste est vide!\n");
        return;
    }
    printf(LIGNE_ZONE);
    printf(C_NUM "| %-4s | %-20s | %-40s |\n" C_RESET, "ID","Nom","Description");
    printf(LIGNE_ZONE);
    for (ElementZone *parc=lz->debut; parc!=NULL; parc=parc->suiv)
        afficher_Zone(parc->data);
    printf(LIGNE_ZONE);
}
void liberer_ListeZone(ListeZone*lz){
    if (lz->debut==NULL) return;
    else {
        ElementZone*tmp;
        tmp=lz->debut;
        lz->debut=lz->debut->suiv;
        free(tmp);
        liberer_ListeZone(lz);
    }
}

int zone_existe(ListeZone *l,int id_zone){
    ElementZone *parc=l->debut;
    while (parc!=NULL){
        if (parc->data.id_zone==id_zone) return 1;
        parc = parc->suiv;}
    return 0;
}
