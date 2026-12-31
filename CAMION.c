#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "FUNCTION.h"
#include <math.h>
#define x_max 100.0
#define y_max 100.0

Camion saisir_camion(ListeZone *z){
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
    while(zone_existe(z,c.id_zone)==0){
        printf("zone inexistante veuillez ressayez =");
        scanf("%d",&c.id_zone);}
    printf("saisir l'etat du camion =");
    scanf("%d",&c.etat_dispo);
    while (c.etat_dispo != 0 && c.etat_dispo != 1){  // 1=disponible , 0=occupe
        printf("l'etat doit etre 0 ou 1 ");
        scanf("%d",&c.etat_dispo);}
    printf("saisir les coordonnees du camion (x entre 0 et %f, y entre 0 et %f)= ",x_max,y_max);
    while(scanf("%f %f",&c.x,&c.y)!=2||c.x<0||c.x>x_max||c.y<0||c.y>y_max){
        while(getchar()!='\n');
        printf("coordonnees hors limites!");}
    return c;}

#define LIGNE_CAM "+------+--------------+------+--------------+-------------------+--------+-----------------+\n"

static void entete_camions(void){
    printf(LIGNE_CAM);
    printf(C_NUM "| %-4s | %-12s | %-4s | %-12s | %-17s | %-6s | %-15s |\n" C_RESET,
           "ID","Matricule","Zone","Etat","Occupation / Max","Taux","Position (x,y)");
    printf(LIGNE_CAM);
}

/* une ligne du tableau */
void afficher_camion(Camion c){
    float t = (c.max_occup_cam>0) ? c.val_occup_cam/c.max_occup_cam : 0;
    printf("| %-4d | %-12.12s | %-4d | %-12s | %7.2f / %7.2f | %5.1f%% | (%5.1f, %5.1f)  |",
           c.id_cam, c.matricule, c.id_zone,
           c.etat_dispo==1 ? "disponible" : "indisponible",
           c.val_occup_cam, c.max_occup_cam, t*100, c.x, c.y);
    if (t>=1) printf(C_QUIT " PLEIN : a decharger" C_RESET);
    printf("\n");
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

void initialiser_liste_Camion(ListeCamion *l) {l->debut=NULL;}

void afficher_Camions(ListeCamion *l){
    if (l==NULL || l->debut==NULL){
        printf("la liste est vide\n");
        return;
    }
    entete_camions();
    for (ElementCamion *c=l->debut; c!=NULL; c=c->suiv)
        afficher_camion(c->data);
    printf(LIGNE_CAM);
}

void ajouter_camion_en_tete(ListeCamion *l,ListeZone *z){
    ElementCamion *e;
    Camion c;
    int rep=0;
    do
    {   c=saisir_camion(z);
        while (rechercher_camion(l,c.id_cam)!=NULL || zone_existe(z,c.id_zone)==0){
                printf("veuillez saisir un autre camion!\n");
                c=saisir_camion(z);}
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
    {   c=saisir_camion(z);
        while (rechercher_camion(l,c.id_cam)!=NULL || zone_existe(z,c.id_zone)==0){
            printf("veuillez saisir un autre camion !\n");
            c=saisir_camion(z);}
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
    printf (C_NUM "1." C_RESET " ajout en tete\n");
    printf (C_NUM "2." C_RESET " ajout en queue\n");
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

void supprimer_camion_par_id(ListeCamion *l,int id_cam){
    ElementCamion *ptr=chercher_ElementCamion(l,id_cam);
    if(ptr==NULL){
        printf("camion introuvable !\n");
        return;
    }
    if(l->debut==ptr)
        l->debut=ptr->suiv;
    else{
        ElementCamion *preced=l->debut;
        while(preced->suiv!=ptr)
            preced=preced->suiv;
        preced->suiv=ptr->suiv;
    }
    free(ptr);
}

void  supprimer_camion(ListeCamion *l){
    int choix;
    printf ("1. supprimer par tete\n");
    printf ("2. supprimer par queue\n");
    printf ("3. supprimer selon l'id\n");
    scanf("%d",&choix);
    switch (choix){
        case 1: supprimer_camion_tete(l);break;
        case 2: supprimer_camion_fin(l);break;
        case 3:
            int id;
            printf("saisir l'id du camion a supprimer =");
            scanf("%d",&id);
            supprimer_camion_par_id(l,id);break;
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
    if (valider_zone_camion(l,id_zone)==0){
        printf("aucun camion dans cette zone\n");
        return;
    }
    entete_camions();
    for (ElementCamion *parc=l->debut; parc!=NULL; parc=parc->suiv)
        if (parc->data.id_zone==id_zone) afficher_camion(parc->data);
    printf(LIGNE_CAM);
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
    printf(C_NUM "1." C_RESET " modifier la matricule du camion\n ");
    printf(C_NUM "2." C_RESET " modifier le maximuim d'occupation\n");
    printf(C_NUM "3." C_RESET " modifier la valeur d'occupation actuelle\n");
    printf(C_NUM "4." C_RESET " modfidier la zone du camion\n" );
    printf(C_NUM "5." C_RESET " modfidier l'etat  du camion\n" );
    printf(C_NUM "6." C_RESET " modifier la position du camion\n");
    printf(C_PROMPT "Donner votre choix: " C_RESET);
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
            else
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
        case 6:{
            float nouvel_x,nouvel_y;
            printf("saisir les coordonnees du camion (x entre 0 et %f, y entre 0 et %f)",x_max,y_max);
            scanf("%f\n%f",&nouvel_x,&nouvel_y);
            while (nouvel_x<0 || nouvel_x>x_max || nouvel_y<0 || nouvel_y>y_max){
                    printf("coordonnees hors limites !");
                    scanf("%f\n%f",&nouvel_x,&nouvel_y);}
            e->data.x=nouvel_x;
            e->data.y=nouvel_y;}
            break;
        default:{
            printf("choix errone!\n");}
    }
}

float distance(float x1, float y1, float x2, float y2){ return sqrt((x1-x2)*(x1-x2)+(y1-y2)*(y1-y2));}

Camion *chercher_camion_proche(ListeCamion *l,Conteneur c){
    if (l==NULL) return NULL;
    Camion *meilleur=NULL;
    float d_min=distance(0,0,x_max,y_max);
    ElementCamion *parc=l->debut;
    while (parc!=NULL){
        Camion *cam=&parc->data;
        if (cam->etat_dispo==1 && cam->max_occup_cam-cam->val_occup_cam>=c.val_occup_cont){
            float d=distance(cam->x,cam->y,c.x,c.y);
            if (d<d_min){
                meilleur=cam;
                d_min =d;}
        }
        parc = parc->suiv;
    }
    return meilleur;
}
