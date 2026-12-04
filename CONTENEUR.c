#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "FUNCTION.h"
/*====================================================
                  CONTENEUR                           
====================================================== */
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
    if (!((c.etat==0)&&(c.etat==1))) printf("invalide input!");
    return c;}
void afficher_conteneur(Conteneur c){
        printf("l'id du conteneur : %d\n",c.id_cont);
        printf("l'emplacement du conteneur : %59s\n",c.emplacement);
        printf("la valeur maximale d'occupation : %.2f\n", c.max_occup_cont);
        printf("la valeur seuil : %.2f\n",c.val_notif_cont);
        printf("la valeur d'occupation actuelle : %.2f\n",c.val_occup_cont);
        printf("la zone du conteneur : %d\n",c.id_zone);
        printf("l'etat du conteneur : %d\n",c.etat);
        if (c.val_occup_cont>=c.val_notif_cont){
            printf("----ALERTE !!! le taux d'occupation du conteneur identifie par l'id %d est trop eleve !! veuillez faire un vidage ---\n",c.id_cont);
        }
}
void afficher_conteneurs(ListeConteneur *lc){
    if (lc->debut==NULL) printf("la liste est vide!\n");
    else {
        ElementConteneur* i=lc->debut;
        while(i!=NULL)
        {
            afficher_conteneur(i->data);
            i=i->suiv;
        }
    }
}
void init_ListeConteneur(ListeConteneur* lc){
    lc->debut=NULL;
}
void ajout_en_tete(ListeConteneur *lc,Conteneur c){
    ElementConteneur*n;
    n=(ElementConteneur*)malloc(sizeof(ElementConteneur));
    n->data=c;
    n->suiv=lc->debut;
    lc->debut=n;
}
void ajout_en_queue(ListeConteneur *lc,Conteneur c){
    ElementConteneur* n;
    n=(ElementConteneur*)malloc(sizeof(ElementConteneur));
    n->data=c;
    n->suiv=NULL;
    if (lc->debut==NULL)
        lc->debut=n;
    else{
        ElementConteneur* courant=lc->debut;
        while(courant!=NULL)
        {
            courant=courant->suiv;    
        }
        courant->suiv=n;
    }
}
void ajout_Conteneur_selon_max_occup(ListeConteneur*lc,Conteneur c){
    ElementConteneur* n;
    n=(ElementConteneur*)malloc(sizeof(ElementConteneur));
    n->data=c;
    if (lc->debut==NULL) lc->debut=n;
    else if (lc->debut->suiv==NULL && lc->debut->max_occup_cont > c.max_occup_cont){
        n->suiv=lc->debut;
        lc->debut=n;
    }
    else {
        ElementConteneur*parc=lc->debut,*preced;
        while (parc!=NULL && parc->data->max_occup_cont<=c.max_occup_cont){
            preced=parc;
            parc=parc->suiv;
        }
        preced->suiv=n;
        n->suiv=parc;
    }
}  
void  ajouter_conteneur(ListeConteneur *lc,Conteneur c){
    if (valide_zoneC(lc,c.id_zone)==1) printf("conteneur exist !\n");
    else{
      int choix;
      printf ("1. ajout en tete\n");
      printf ("2. ajout en queue\n");
      printf ("3. ajout selon maximum d'occupation\n");
      scanf("%d",&choix);
      switch (choix)
      {
        case 1: ajout_en_tete(lc,c);break;
        case 2: ajout_en_queue(lc,c);break;
        case 3: ajout_Conteneur_selon_max_occup(lc,c);break;
        default: printf("choix invalide!\n");
      }
    }
}
ElementConteneur* chercher_conteneur(ListeConteneur *lc,Conteneur c){
    if (lc->debut==NULL) return NULL;
    else {
        ElementConteneur* parc=lc->debut;
        while (parc!=NULL){
            if (parc->data->id_cont==c.id_cont){
                return parc;
            }
            parc=parc->suiv
        }
        return parc;
    }
}
void  supprimer_conteneur(ListeConteneur *lc,Conteneur c){ 
    ElementConteneur* ptr=chercher_conteneur(lc,c);
    if (lc->debut==NULL) return;
    if (lc->debut==ptr) lc->debut=ptr->suiv;
    else {
        ElementConteneur*preced=lc->debut;
        while (preced!=NULL && preced->suiv!=ptr){
            preced=preced->suiv;
        }
        preced->suiv=ptr->suiv;
    }
    free(ptr);
}
int valide_zoneC(ListeConteneur* lc,int idz){    //0 for inexisted Zone 1 for existed Zone
    if (lc->debut==NULL) return 0;   
    else {
        ElementConteneur* courant=lc->debut;
        while(courant!= NULL)
        {
            if (courant->data->id_zone == idz)
                return 1;
            courant=courant->suiv;
        }
        return 0;
    }
}    
void afficher_conteneur_par_zone(ListeConteneur *lc, Zone z){
    if (valide_zoneC(lc,z.id_zone)==0) printf ("Inexisted Zone!\n");
    else {
        ElementConteneur* parc=lc->debut;
        while (parc!=NULL){
            if (parc->data->id_zone==z.id_zone) afficher_conteneur(parc->data);
            parc=parc->suiv;
        }
    }
}
void afficher_conteneurs_filtres_par_zones(ListeZone *lz, ListeConteneur *lc){
    if (lz->debut==NULL) printf("Pas de Zones!\n");
    else {
        ElementZone* courantZ=lz->debut;
        while(courantZ!= NULL)
        {
            afficher_conteneur_par_zone(lc , courantZ->data);
            courantZ=courantZ->suiv;
        }
    }
}
void liberer_ListeConteneur(ListeConteneur* lc){
    if (lc->debut) return;
    ElementConteneur* tmp;
    tmp=lc->debut;
    lc->debut=lc->debut->suiv;
    free(tmp);
    liberer_ListeConteneur(lc);
} 
void  modifier_conteneur(ListeConteneur *lc,ListeZone *lz, int id_cont){
    if (lc->debut==NULL) {
            printf("la liste est vide !\n");
            return;}
    ElementConteneur *e=chercher_conteneur(lc,id_cont);
    if (e==NULL) {
            printf("aucun camion existant !");
            return;}
    int choix;
    printf("1. modifier l'emplacement de conteneur\n ");
    printf("2. modifier le maximuim d'occupation\n");
    printf("3. modifier la valeur d'occupation actuelle\n");
    printf("4. modifier la valeur notif actuelle\n");
    printf("5. modfidier la zone du conteneur\n" );
    printf("6. modfidier l'etat  du conteneur\n" );
    printf("Donner votre choix: ");
    scanf("%d", &choix);
    switch (choix){
        case 1:{
            printf("saisir le nouvelle emplacement =");
            scanf(" %59[\n]",e->data.emplacement);
            break;}
        case 2:{
            printf("saisir le nouvel maximuim d'occupation =");
            scanf("%f",&e->data.max_occup_cont);
                break;}
        case 3:{
            float nouvelle_val;
            printf("saisir la nouvelle valeur d'occupation actuelle =");
            scanf("%f",&nouvelle_val);
            while (nouvelle_val < 0 || nouvelle_val > e->data.max_occup_cont) {
                printf("l'occupation doit etre <= %.2f",e->data.max_occup_cont);
                scanf("%f",&nouvelle_val);}
            e->data.val_occup_cont=nouvelle_val;
            break;}
        case 4:{
            float nouvelle_vale;
            printf("saisir la nouvelle valeur notif d'occupation actuelle =");
            scanf("%f",&nouvelle_vale);
            while (nouvelle_vale < 0 || nouvelle_vale > e->data.max_occup_cont) {
                printf("l'occupation doit etre <= %.2f",e->data.max_occup_cont);
                scanf("%f",&nouvelle_vale);}
            e->data.val_notif_cont=nouvelle_val;
            break;}   
        case 5:{
            Zone nouvelle_zone;
            printf("saisir la nouvelle zone =");
            scanf("%d",&nouvelle_zone.id_zone);
            if (valider_zoneZ(lz,nouvelle_zone.id_zone)==1) e->data.id_zone=nouvelle_zone.id_zone;
            printf("aucune zone existante !");
            break;}
        case 6:{
            int nouvel_etat;
            printf("saisir le nouvel etat =");
            scanf("%d",&nouvel_etat);
            while (nouvel_etat!=0 && nouvel_etat!=1){
                    printf("l'etat doit etre 0 ou 1");
                    scanf("%d",&nouvel_etat);}
            e->data.etat=nouvel_etat;
            break;}
        default:{
            printf("choix errone!\n");}
    }
}
