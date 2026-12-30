#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "FUNCTION.h"
#define x_max 100.0
#define y_max 100.0


Conteneur saisir_conteneur(ListeZone *z){
    Conteneur c;
    printf("saisir l'id du conteneur = ");
    scanf("%d",&c.id_cont);
    printf("saisir l'emplacement du conteneur = ");
    scanf(" %59[^\n]",c.emplacement);
    printf("saisir la valeur maximum d'occupation = ");
    scanf("%f",&c.max_occup_cont);
    while (c.max_occup_cont<=0){
        printf("le maximum d'occupation doit etre strictement positif");
        scanf("%f",&c.max_occup_cont);}
    printf("saisir la valeur seuil = ");
    scanf("%f",&c.val_notif_cont);
    while (c.val_notif_cont<0 || c.val_notif_cont>c.max_occup_cont) {
        printf("la valeur seuil doit etre comprise entre 0 et %.2f", c.max_occup_cont);
        scanf("%f",&c.val_notif_cont);}
    printf("saisir la valeur d'occupation actuelle = ");
    scanf("%f",&c.val_occup_cont);
    while (c.val_occup_cont < 0 || c.val_occup_cont > c.max_occup_cont) {
        printf("l'occupation actuelle doit etre <= %.2f : ", c.max_occup_cont);
        scanf("%f",&c.val_occup_cont);}
    printf("saisir la id de zone = ");
    scanf("%d",&c.id_zone);
    while(zone_existe(z,c.id_zone)==0){
        printf("zone inexistante veuillez ressayez =");
        scanf("%d",&c.id_zone);}
    printf("saisir l'etat du conteneur = ");
    scanf("%d",&c.etat);
    while (c.etat!=0 && c.etat!=1) {
        printf("l'etat doit etre 0 ou 1");
        scanf("%d",&c.etat);}
    printf("saisir les coordonnees du conteneur (x entre 0 et %f, y entre 0 et %f)= ",x_max,y_max);
    while(scanf("%f %f",&c.x,&c.y)!=2||c.x<0||c.x>x_max||c.y<0||c.y>y_max){
        while(getchar()!='\n');
        printf("coordonnees hors limites!");}
    return c;
}
void afficher_conteneur(Conteneur c){
        printf("l'id du conteneur : %d\n",c.id_cont);
        printf("l'emplacement du conteneur : %59s\n",c.emplacement);
        printf("la valeur maximale d'occupation : %.2f\n", c.max_occup_cont);
        printf("la valeur seuil : %.2f\n",c.val_notif_cont);
        printf("la valeur d'occupation actuelle : %.2f\n",c.val_occup_cont);
        printf("la zone du conteneur : %d\n",c.id_zone);
        printf("l'etat du conteneur : %d\n",c.etat);
        printf("la position du conteneur : (%.2f,%.2f)\n",c.x,c.y);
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
void ajout_en_queue(ListeConteneur *lc, Conteneur c){
    ElementConteneur *n = malloc(sizeof(ElementConteneur));
    if (n == NULL) return;
    n->data = c;
    n->suiv = NULL;
    if (lc->debut == NULL) {
        lc->debut = n;
        return;
    }
    ElementConteneur *courant = lc->debut;
    while (courant->suiv != NULL)
        courant = courant->suiv;
    courant->suiv = n;
}
void ajout_Conteneur_selon_max_occup(ListeConteneur *lc, Conteneur c){
    ElementConteneur *n = malloc(sizeof(ElementConteneur));
    if (n == NULL) return;
    n->data = c;
    if (lc->debut == NULL || lc->debut->data.max_occup_cont > c.max_occup_cont) {
        n->suiv = lc->debut;
        lc->debut = n;
        return;
    }
    ElementConteneur *preced = lc->debut;
    while (preced->suiv != NULL && preced->suiv->data.max_occup_cont <= c.max_occup_cont)
        preced = preced->suiv;
    n->suiv = preced->suiv;
    preced->suiv = n;
}
void ajouter_conteneur(ListeConteneur *lc,Conteneur c){
    if (chercher_conteneur(lc, c.id_cont) != NULL) printf("conteneur existe deja !\n");
    else{
      int choix;
      do{
        printf("1. ajout en tete\n");
        printf("2. ajout en queue\n");
        printf("3. ajout selon maximum d'occupation\n");
        if(scanf("%d",&choix)!=1){
            while(getchar()!='\n');
            choix=0;}
        switch(choix)
        {
          case 1: ajout_en_tete(lc,c);break;
          case 2: ajout_en_queue(lc,c);break;
          case 3: ajout_Conteneur_selon_max_occup(lc,c);break;
          default: printf("choix invalide!\n");
        }
      }while(choix<1||choix>3);
    }
}
ElementConteneur* chercher_conteneur(ListeConteneur *lc,int id_cont){
    if (lc->debut==NULL) return NULL;
    else {
        ElementConteneur* parc=lc->debut;
        while (parc!=NULL){
            if (parc->data.id_cont==id_cont){
                return parc;
            }
            parc=parc->suiv;
        }
        return parc;
    }
}
void supprimer_conteneur(ListeConteneur *lc, int id_cont){
    ElementConteneur *ptr = chercher_conteneur(lc, id_cont);
    if (ptr == NULL) {
        printf("conteneur introuvable !\n");
        return;
    }
    if (lc->debut == ptr)
        lc->debut = ptr->suiv;
    else {
        ElementConteneur *preced = lc->debut;
        while (preced->suiv != ptr)
            preced = preced->suiv;
        preced->suiv = ptr->suiv;
    }
    free(ptr);
}
int valide_zoneC(ListeConteneur* lc,int idz){    //0 for inexisted Zone 1 for existed Zone
    if (lc->debut==NULL) return 0;
    else {
        ElementConteneur* courant=lc->debut;
        while(courant!= NULL)
        {
            if (courant->data.id_zone == idz)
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
            if (parc->data.id_zone==z.id_zone) afficher_conteneur(parc->data);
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
void liberer_ListeConteneur(ListeConteneur *lc){
    while (lc->debut != NULL) {
        ElementConteneur *tmp = lc->debut;
        lc->debut = tmp->suiv;
        free(tmp);
    }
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
    printf("7. modifier la position du conteneur\n");
    printf("Donner votre choix: ");
    scanf("%d", &choix);
    switch (choix){
        case 1:{
            printf("saisir le nouvelle emplacement =");
            scanf(" %59[^\n]",e->data.emplacement);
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
            e->data.val_notif_cont=nouvelle_vale;
            break;}
        case 5:{
            Zone nouvelle_zone;
            printf("saisir la nouvelle zone =");
            scanf("%d",&nouvelle_zone.id_zone);
            if (zone_existe(lz,nouvelle_zone.id_zone)==1) e->data.id_zone=nouvelle_zone.id_zone;
            else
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
        case 7:{
            float nouvel_y,nouvel_x;
            printf("saisir les coordonnees du conteneur (x entre 0 et %f, y entre 0 et %f)",x_max,y_max);
            scanf("%f\n%f",&nouvel_x,&nouvel_y);
            while (nouvel_x<0 || nouvel_x>x_max || nouvel_y<0 || nouvel_y>y_max){
                    printf("coordonnees hors limites !");
                    scanf("%f\n%f",&nouvel_x,&nouvel_y);}
            e->data.x=nouvel_x;
            e->data.y=nouvel_y;
            break;}
        default:{
            printf("choix errone!\n");}
    }
}

Conteneur *rechercher_conteneur(ListeConteneur *l,int id_cont){
    if (l==NULL || l->debut==NULL) return NULL;
    ElementConteneur *parc=l->debut;
    while (parc!=NULL){
        if (parc->data.id_cont==id_cont){
            return &(parc->data);}
        parc = parc->suiv;}
    return NULL;
}
