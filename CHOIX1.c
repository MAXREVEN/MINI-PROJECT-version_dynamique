#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "FUNCTION.h"

Conteneur saisir_conteneur(){
    Conteneur c;
    printf("saisir l'id du conteneur =");
    scanf("%d",&c.id_cont);
    printf("saisir l'emplacement du conteneur =");
    scanf(" %59[^\n]",c.emplacement);
    printf("saisir la valeur maximuim d'occupation =");
    scanf("%f",&c.max_occup_cont);
    printf("saisir la valeur valeur seuil =");
    scanf("%f",&c.val_notif_cont);
    printf("saisir la valeur d'occupation actuelle =");
    scanf("%f",&c.val_occup_cont);
    printf("saisir la id de zone =");
    scanf("%d",&c.id_zone);
    printf("saisir l'etat du conteneur =");
    scanf("%d",&c.etat);
    //if ((c.etat!= 0) && (c.etat!=1));
    return c;}

void afficher_conteneur(Conteneur c){
    printf("l'id du conteneur : %d\n", c.id_cont);
    printf("l'emplacement du conteneur : %s\n", c.emplacement);
    printf("la valeur maximale d'occupation : %.2f\n", c.max_occup_cont);
    printf("la valeur seuil : %.2f\n", c.val_notif_cont);
    printf("la valeur d'occupation actuelle : %.2f\n", c.val_occup_cont);
    printf("la zone du conteneur : %d\n", c.id_zone);
    printf("l'etat du conteneur : %d\n", c.etat);
    if (c.val_occup_cont >= c.val_notif_cont)
    {
        printf("----ALERTE !!! le taux d'occupation du conteneur identifie par l'id %d est trop eleve !! veuillez faire un vidage ---\n", c.id_cont);
    }
}
Conteneur *rechercher_conteneur(ListeConteneur *l,int id) {
    if (l==NULL || l->tete==NULL) return NULL;
    ElementConteneur *parc=l->tete;
    while (parc!=NULL){
        if (parc->data.id_cont==id){
            return &(parc->data);}
        parc = parc->suiv;}
    return NULL;
}

void initialiser_liste_conteneur(ListeConteneur *l) {l->tete=NULL;}

void afficher_conteneurs(ListeConteneur *l){
    if (l->tete==NULL) printf("la liste est vide\n");
    ElementConteneur* c=l->tete;
    while(c!=NULL){
        afficher_conteneur(c->data);
        c=c->suiv;}
}
void ajouter_conteneur_en_tete(ListeConteneur *l,ListeZone z){
    ElementConteneur *e;
    Conteneur c;
    int rep=0;
    do
    {   c=saisir_conteneur();
        while (rechercher_conteneur(l,c.id_cont)!=NULL || rechercher_zone(*z,c.id_zone)==NULL){
                printf("veuillez saisir un autre conteneur!\n");
                c=saisir_conteneur();}
        e=(ElementConteneur*)malloc(sizeof(ElementConteneur));
        e->data=c;
        e->suiv=l->tete;
        l->tete=e;
        printf("Voulez vous ajouter un conteneur? 1 si oui 0 sinon :");
        scanf("%d",&rep);
    }while(rep==1);}

void ajouter_conteneur_en_fin(ListeConteneur *l, ListeZone z){
    Conteneur c;
    do
    {   c=saisir_conteneur();
        while (rechercher_conteneur(*l,c.id_cont)!=NULL || rechercher_zone(*z,c.id_zone)==NULL){
                printf(" veuillez saisir un autre conteneur!\n");
                c=saisir_conteneur();}
    ElementConteneur *e=(ElementConteneur*)malloc(sizeof(ElementConteneur));
    e->data=c;
    e->suiv=NULL;
    if (l->tete==NULL) {l->tete = e;}
    ElementConteneur *parc=l->tete;
    while (parc->suiv!=NULL)
            parc=parc->suiv;
    parc->suiv=e;}

void ajouter_conteneur_par_position(ListeConteneur *l,ListeZone z,int pos){
    Conteneur c;
    ElementConteneur *parc,*preced;
    int i=0;
    do
    {   c=saisir_conteneur();
        while (rechercher_conteneur(*l,c.id_cont)!=NULL || rechercher_zone(*z,c.id_zone)==NULL){
                printf(" veuillez saisir un autre conteneur!\n");
                c=saisir_conteneur();}
    ElementConteneur *e=(ElementConteneur*)malloc(sizeof(ElementConteneur));
    e->data=c;
    if (pos==0 || l->tete==NULL){
    e->suiv=l->tete;
    l->tete=e;}
    ElementConteneur *parc=l->tete;
    while (parc!=NULL && i<pos){
        preced = parc;
        parc=parc->suiv;
        i++;}
    e->suiv=parc;
    preced->suiv=e;}
}

void ajouter_conteneur(ListeConteneur *l){
    int choix;
    printf ("1. ajout en tete\n");
    printf ("2. ajout en queue\n");
    printf ("3. ajout par position\n");
    scanf("%d",&choix);
    switch (choix)
    {
        case 1: ajout_en_tete(ListeConteneur *l);
                break;
        case 2: ajout_en_queue(ListeConteneur *l);
                break;
        case 3:{
            printf("saisir la position d'insertion =");
            scanf("%d",&pos);
            ajouter_par_position(l,z,pos)
            break;}
        default:
            printf("choix errone!\n");
    }
}
ElementConteneur *chercher_ElementConteneur(ListeConteneur *l,int id_cont){
    if (l->tete==NULL) printf("la liste est vide\n");
    ElementConteneur *parc=l->tete;
    while(parc!=NULL){
        if (parc->data.id_cont==id_cont) return parc;
        parc=parc->suiv;}
    return NULL;
}
void supprimer_conteneur_tete(ListeConteneur *l){
    if (l->tete==NULL){
            printf("la liste est vide\n");
            return;}
    ElementConteneur *n=tete->tete;
    l->tete=l->tete->suiv;
    free(n);}

void supprimer_conteneur_fin(listeConteneur *l){
    ElementConteneur *parc,*preced;
    if (l->tete==NULL) printf("la liste est vide\n");
    else if (l->tete->suiv==NULL){
        free(l->tete);
        l->tete=NULL;}
    else{
        parc=l->tete;
        while(parc->suiv!=NULL){
            preced=parc;
            parc=parc->suiv;}
        free(parc);
        preced->suiv=NULL;}}

void supprimer_conteneur_par_position(ListeConteneur *l,int pos){
    ElementConteneur* a_supp,precedant;
    if (pos < 0 || l== NULL)
        return l;
    if (pos == 0) {
        supp_tete(l);
    }
    precedant=l;
    int i=0;
    while(i< pos-1 && precedant->suiv!=NULL)
    {
        precedant=precedant->suiv;
        i++;
    }
    if (precedant->suiv == NULL){
        printf("invalid position\n");
        return l;
    }
    a_supp=precedant->suiv;
    precedant->suiv=a_supp->suiv;
    free(a_supp);}

void  supprimer_conteneur(ListeConteneur *l){
    int choix;
    printf ("1. supprimer par tete\n");
    printf ("2. supprimer par queue\n");
    printf ("3. supprimer par position\n");
    scanf("%d",&choix);
    switch (choix){
        case 1: supprimer_conteneur_tete(ListeConteneur *l);break;
        case 2: supprimer_conteneur_fin(ListeConteneur *l);break;
        case 3: {
            printf("saisir la postion = \n");
            scanf("%d",&pos);
            supprimer_conteneur_par_position(l,pos);
            break;}
        default:
            printf("choix errone!\n");
    }
}

int valide_zone(ListeConteneur *l,int id_zone){
    ElementConteneur *parc=l->tete;
    while (parc!=NULL){
        if (parc->data.id_zone==id_zone) return 1;
        parc = parc->suiv;}
    return 0;
}
void afficher_conteneur_par_zone(ListeConteneur *l, int id_zone){
    if (l->tete==NULL) {
            printf("La liste est vide\n");
            return;}
    if (valide_zone(l,id_zone)==0) {
            printf("cette zone est introuvable !!");
            return;}
    ElementConteneur *parc=l->tete;
    while (parc!= NULL){
        if (parc->data.id_zone==id_zone)
            afficher_conteneur(parc->data);
        parc=parc->suiv;}
}
void afficher_conteneurs_filtres_par_zones(ListeZone *lz,ListeConteneur *lc){
    if (lc->tete==NULL) printf("la liste est vide\n");
    ElementZone* parc=lz->tete;
    while(parc!=NULL){
        printf("--- les informations du conteneur identifie par %d ---\n", parc->data.id_zone);
        afficher_conteneur_par_zone(lc,parc->data.id_zone);
        parc=parc->suiv;}
}
