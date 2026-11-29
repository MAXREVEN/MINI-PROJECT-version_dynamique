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
    if (!((c==0)&&(c==1))) printf("invalide input!");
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
ListeConteneur*  creation_liste_conteneur(ListeConteneur *l){
    ElementConteneur *e;
    conteneur *c;
    int rep=0;
    do 
    {
        c=saisir_conteneur();
        e= (ElementConteneur*)malloc(sizeof(ElementConteneur));
        e->data=e;
        e->suiv=l;
        l=e;
        printf("Voulez vous ajouter un conteneur? 1 for yes 0 for no else :");
        scanf("%d",&rep);
    }while(rep==1);    
    return l 
}
void afficher_conteneurs(ListeConteneur *l){
    ElementConteneur* i=l;
    while(i!=NULL)
    {
        afficher_conteneur(i->data);
        i=i->suiv;
    }
}
ListeConteneur* ajout_en_tete(ListeConteneur *l){
    ElementConteneur*n;
    conteneur c=saisir_conteneur();
    n=(ElementConteneur*)malloc(sizeof(ElementConteneur));
    n->data=c;
    n->suiv=l;
    l=n;
    return l;

}
ListeConteneur* ajout_en_queue(ListeConteneur *l){
    ElementConteneur* n;
    conteneur c=saisir_conteneur();
    n=(ElementConteneur*)malloc(sizeof(ElementConteneur));
    n->data=c;
    n->suiv=NULL;
    if (l==NULL)
        l=n;
    ElementConteneur* courant=l;
    while(courant!=NULL)
    {
        courant=courant->suiv;    
    }
    courant->suiv=n->suiv;
    return l;
}
ListeConteneur* ajout_par_position(ListeConteneur *l,int pos){
    if (pos<0){
        printf("invalide input!\n");
        return l;
    }
    ElementConteneur* N=malloc(sizeof(ElementConteneur)); 
    if (N==NULL)
    {
        printf("Allocation Erreur\n");
        return(l);
    }
    N->data=c;
    if (pos == 0 || l == NULL) {
        N->suiv=l;
        return N;
    }   
    ElementConteneur* courant=l;
    int i=0;
    while (i< pos -1 && courant->suiv != NULL)
    {
        courant=courant->suiv;
        i++;
    }
    N->suiv=courant->suiv;
    courant->suiv=N;
    return l;
}
ListeConteneur*  ajouter_conteneur(ListeConteneur *l){
    int choix;
    printf ("1. ajout en tete\n");
    printf ("2. ajout en queue\n");
    printf ("3. ajout par position\n");
    scanf("%d",&choix);
    switch (choix)
    {
        case 1: ajout_en_tete(ListeConteneur *l);break;
        case 2: ajout_en_queue(ListeConteneur *l);break;
        case 3: {
            printf("position input require: \n");
            scanf("%d",&pos);
            ajout_par_position(l, pos);break;}
        default: printf("no update required\n");
    }
}
ListeConteneur *chercher_conteneur(ListeConteneur *l){      //par id_cont
    ElementConteneur* courant=l;
    int id_cont ;
    printf("ID input required : \n");
    scanf("%d",&id_cont);
    while(courant!=NULL)
    {
        if(id_cont==courant->data.id_cont)
            return courant;
        courant=courant->suiv;
    }
    return NULL;
}
ListeConteneur* supp_tete(ListeConteneur *l){
    ElementConteneur* inter;
    if (l==NULL)
        return l;
    inter==l;
    l=l->suiv;
    free(inter);
    return (l);
}
ListeConteneur* supp_queue(ListeConteneur *l){
    ElementConteneur* courant,precedant; 
    if (l==NULL)
        return l;
    if (l->suiv==NULL){
        free(l);
        l=NULL;
        return l;
    }
    precedant=l;
    courant =l->suiv;
    while(courant->suiv != NULL)
    {
        precedant=courant;
        courant =courant->suiv;
    }
    precedant->suiv= NULL;
    free(courant);
    return l;
}
ListeConteneur* supp_par_position(ListeConteneur *l,int pos){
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
    free(a_supp);
    return l;


}
ListeConteneur*  supprimer_conteneur(ListeConteneur *l){
    int choix;
    printf ("1. supp  tete\n");
    printf ("2. supp  queue\n");
    printf ("3. supp par position\n");
    scanf("%d",&choix);
    switch (choix)
    {
        case 1: supp_tete(ListeConteneur *l);break;
        case 2: supp_queue(ListeConteneur *l);break;
        case 3: {
            printf("position input require: \n");
            scanf("%d",&pos);
            supp_par_position(l,pos);break;}
        default: printf("no update required\n");
    }
}
void valide_zone(ListeConteneur* l,int id_zone){
    ElementConteneur* courant=l;
    while(courant->suiv != NULL)
    {
        if (courant->data.id_zone == id_zone)
            printf("zone existed OK \n");
    }
    printf("inexisting zone !\n");

}
void afficher_conteneur_par_zone(ListeConteneur *l, int id_zone){
    valide_zone(l,id_zone);
    ElementConteneur* courant=l;
    while (courant->suiv != NULL)
    {
        if (courant->data.id_zone == id_zone)
            afficher_conteneur(courant->data);

    }
    printf("inexisting zone !\n");
}
void afficher_conteneurs_filtres_par_zones(ListeZone *lz, ListeConteneur *lc){
    ElementZone* courantZ=lz;
    while(courantZ->suiv != NULL)
    {
      afficher_conteneur_par_zone(lc , courantZ->data.id_zone) 
        
    }
}
/*=======================================
                ZONE                     
=========================================*/



