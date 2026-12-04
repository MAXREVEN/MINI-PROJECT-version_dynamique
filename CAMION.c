#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "FUNCTION.h"

Camion saisir_camion(){
    Camion c;
    printf("saisir l'id du camion =");
    scanf("%d",&c.id_cam);
    printf("saisir la matricule du camion =");
    scanf("%19s",c.matricule);
    printf("saisir le maximum d'occupation du camion =");
    scanf("%f",&c.max_occup_cam);
    while (c.max_occup_cam <= 0) {
        printf("le maximum d'occupation doit etre strictement positif ");
        scanf("%f",&c.max_occup_cam);}
    printf("saisir la valuer d'occupation actuelle du camion =");
    scanf("%f",&c.val_occup_cam);
    while (c.val_occup_cam < 0 || c.val_occup_cam > c.max_occup_cam) {
        printf("l'occupation actuelle doit etre <= %.2f",c.max_occup_cam);
        scanf("%f",&c.val_occup_cam);}
    printf("saisir l'id de la zone du camion =");
    scanf("%d",&c.id_zone);
    printf("saisir l'etat du camion =");
    scanf("%d",&c.etat_dispo);
    while (c.etat_dispo != 0 && c.etat_dispo != 1){  // 1=disponible , 0=occupe
        printf("l'etat doit etre 0 ou 1 ");
        scanf("%d",&c.etat_dispo);}
    return c;}

void afficher_camion(Camion c){
        printf("l'id du camion : %d\n",c.id_cam);
        printf("matricule : %19s\n",c.matricule);
        printf("la valeur maximale d'occupation : %.2f\n",c.max_occup_cam);
        printf("la valeur d'occupation actuelle : %.2f\n",c.val_occup_cam);
        printf("la zone du camion : %d\n",c.id_zone);
        printf("l'etat du camion : %d\n",c.etat_dispo);
        float t =(c.max_occup_cam>0)?c.val_occup_cam/c.max_occup_cam:0;
        printf("le taux de remplissage du camion :%.2f\n",t*100);
        if (t>=1){
                printf("----ALERTE !!! le taux de remplissage du camion identifie par %d est trop eleve !! veuillez faire une decharge ---\n",c.id_cam);}
}
Camion *rechercher_camion(ListeCamion *l,int id_cam) {
    if (l==NULL || l->debut==NULL) return NULL;
    ElementCamion *parc=l->debut;
    while (parc!=NULL){
        if (parc->data.id_cam==id_cam){
            return &(parc->data);}
        parc = parc->suiv;}
    return NULL;
}

int zone_existe(ListeZone *l,int id_zone){
    ElementZone *parc=l->debut;
    while (parc!=NULL){
        if (parc->data.id_zone==id_zone) return 1;
        parc = parc->suiv;}
    return 0;
}

void initialiser_liste_Camion(ListeCamion *l) {l->debut=NULL;}

void afficher_Camions(ListeCamion *l){
    if (l->debut==NULL) {
            printf("la liste est vide\n");
            return;}
    ElementCamion* c=l->debut;
    while(c!=NULL){
        afficher_camion(c->data);
        c=c->suiv;}
}

void ajouter_camion_en_tete(ListeCamion *l,ListeZone *z){
    ElementCamion *e;
    Camion c;
    int rep=0;
    do
    {   c=saisir_camion();
        while (rechercher_camion(l,c.id_cam)!=NULL || zone_existe(z,c.id_zone)==0){
                printf("veuillez saisir un autre camion!\n");
                c=saisir_camion();}
        e=(ElementCamion*)malloc(sizeof(ElementCamion));
        e->data=c;
        e->suiv=l->debut;
        l->debut=e;
        printf("Voulez vous ajouter un camion ? 1 si oui 0 sinon :");
        scanf("%d",&rep);
    }while(rep==1);}


void ajouter_camion_en_fin(ListeCamion *l,ListeZone *z){
    Camion c;
    int rep=0;
    do
    {   c=saisir_camion();
        while (rechercher_camion(l,c.id_cam)!=NULL || zone_existe(z,c.id_zone)==0){
            printf("veuillez saisir un autre camion !\n");
            c=saisir_camion();}
        ElementCamion *e=(ElementCamion*)malloc(sizeof(ElementCamion));
        e->data=c;
        e->suiv=NULL;
        if (l->debut == NULL) {l->debut = e;}
        else {
            ElementCamion *parc = l->debut;
            while (parc->suiv!=NULL){
                parc = parc->suiv;}
            parc->suiv = e;}
        printf("Voulez vous ajouter un camion ? 1 si oui 0 sinon : ");
        scanf("%d", &rep);
    }while(rep==1);
}


void ajouter_camion(ListeCamion *l,ListeZone *z){
    int choix;
    printf ("1. ajout en tete\n");
    printf ("2. ajout en queue\n");
    scanf("%d",&choix);
    switch (choix)
    {
        case 1: ajouter_camion_en_tete(l,z);
                break;
        case 2: ajouter_camion_en_fin(l,z);
                break;
        default:
            printf("choix errone!\n");
    }
}
ElementCamion *chercher_ElementCamion(ListeCamion *l,int id_cam){
    if (l->debut==NULL) printf("la liste est vide\n");
    ElementCamion *parc=l->debut;
    while(parc!=NULL){
        if (parc->data.id_cam==id_cam) return parc;
        parc=parc->suiv;}
    return NULL;
}
void supprimer_camion_tete(ListeCamion *l){
    if (l->debut==NULL){
            printf("la liste est vide\n");
            return;}
    ElementCamion *n=l->debut;
    l->debut=l->debut->suiv;
    free(n);}

void supprimer_camion_fin(ListeCamion *l){
    ElementCamion *parc,*preced = NULL;
    if (l->debut==NULL) printf("la liste est vide\n");
    else if (l->debut->suiv==NULL){
        free(l->debut);
        l->debut=NULL;}
    else{
        parc=l->debut;
        while(parc->suiv!=NULL){
            preced=parc;
            parc=parc->suiv;}
        free(parc);
        preced->suiv=NULL;}}

void  supprimer_camion(ListeCamion *l){
    int choix;
    printf ("1. supprimer par tete\n");
    printf ("2. supprimer par queue\n");
    scanf("%d",&choix);
    switch (choix){
        case 1: supprimer_camion_tete(l);break;
        case 2: supprimer_camion_fin(l);break;
        default:
            printf("choix errone!\n");
    }
}

int valider_zone_camion(ListeCamion *l,int id_zone){
    ElementCamion *parc=l->debut;
    while (parc!=NULL){
        if (parc->data.id_zone==id_zone) return 1;
        parc = parc->suiv;}
    return 0;
}

void afficher_camion_par_zone(ListeCamion *l, int id_zone){
    if (l->debut==NULL) {
            printf("La liste est vide\n");
            return;}
    if (valider_zone_camion(l,id_zone)==0) {
            printf(" aucunn camion dans cette zone !!");
            return;}
    ElementCamion *parc=l->debut;
    while (parc!= NULL){
        if (parc->data.id_zone==id_zone)
            afficher_camion(parc->data);
        parc=parc->suiv;}
}

void afficher_camion_filtres_par_zones(ListeZone *lz,ListeCamion *lc){
    if (lc->debut==NULL || lz->debut==NULL) {
            printf("la liste est vide\n");
            return;}
    ElementZone* parc=lz->debut;
    while(parc!=NULL){
        printf("--- les informations des camions dans la zone %d ---\n", parc->data.id_zone);
        afficher_camion_par_zone(lc,parc->data.id_zone);
        parc=parc->suiv;}
}
Camion *chercher_camion_disponible(ListeCamion *l){
    if (l->debut==NULL){
            printf("la liste est vide\n");
            return NULL;}
    ElementCamion *parc=l->debut;
    while (parc!=NULL){
        if (parc->data.etat_dispo== 1){
            return &(parc->data);}
        parc = parc->suiv;}
    return NULL;
}

void  modifier_camion(ListeCamion *l,ListeZone *z, int id_cam){
    if (l->debut==NULL) {
            printf("la liste est vide !\n");
            return;}
    ElementCamion *e=chercher_ElementCamion(l,id_cam);
    if (e==NULL) {
            printf("aucun camion existant !");
            return;}
    int choix;
    printf("1. modifier la matricule du camion\n ");
    printf("2. modifier le maximuim d'occupation\n");
    printf("3. modifier la valeur d'occupation actuelle\n");
    printf("4. modfidier la zone du camion\n" );
    printf("5. modfidier l'etat  du camion\n" );
    printf("Donner votre choix: ");
    scanf("%d", &choix);
    switch (choix){
        case 1:{
            printf("saisir la nouvelle matricule =");
            scanf("%19s",e->data.matricule);
            break;}
        case 2:{
            printf("saisir le nouvel maximuim d'occupation =");
            scanf("%f",&e->data.max_occup_cam);
                break;}
        case 3:{
            float nouvelle_val;
            printf("saisir la nouvelle valeur d'occupation actuelle =");
            scanf("%f",&nouvelle_val);
            while (nouvelle_val < 0 || nouvelle_val > e->data.max_occup_cam) {
                printf("l'occupation doit etre <= %.2f",e->data.max_occup_cam);
                scanf("%f",&nouvelle_val);}
            e->data.val_occup_cam=nouvelle_val;
            break;}
        case 4:{
            Zone nouvelle_zone;
            printf("saisir la nouvelle zone =");
            scanf("%d",&nouvelle_zone.id_zone);
            if (zone_existe(z,nouvelle_zone.id_zone)==1) e->data.id_zone=nouvelle_zone.id_zone;
            printf("aucune zone existante !");
            break;}
        case 5:{
            int nouvel_etat;
            printf("saisir le nouvel etat =");
            scanf("%d",&nouvel_etat);
            while (nouvel_etat!=0 && nouvel_etat!=1){
                    printf("l'etat doit etre 0 ou 1");
                    scanf("%d",&nouvel_etat);}
            e->data.etat_dispo=nouvel_etat;
            break;}
        default:{
            printf("choix errone!\n");}
    }
}
