#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "FUNCTION.h"

ListeConteneur copier_liste_conteneur(ListeConteneur l){
    ListeConteneur copie;
    init_ListeConteneur(&copie);
    if (l.debut==NULL){
        printf("aucun conteneur existant !\n");
        return copie;}
    for (ElementConteneur *p=l.debut;p!=NULL;p=p->suiv){
        ElementConteneur *e=(ElementConteneur *)malloc(sizeof(ElementConteneur));
        e->data=p->data;
        e->suiv=NULL;
        if (copie.debut==NULL) copie.debut=e;
        else {
                ElementConteneur *parc=copie.debut;
                ElementConteneur *preced=NULL;
                while (parc!=NULL){
                        preced=parc;
                        parc=parc->suiv;}
                preced->suiv=e;}
    }
    return copie;
}
void trier_Listeconteneur(ListeConteneur *l){
    if (l->debut==NULL) printf("aucun conteneur existant !\n");
    int echange;
    do {
        echange=0;
        for (ElementConteneur *p=l->debut; p->suiv!=NULL ;p=p->suiv){
            float a=(p->data.val_occup_cont/p->data.max_occup_cont);
            float b=(p->suiv->data.val_occup_cont/p->suiv->data.max_occup_cont);
            if (a<b || (a==b) && (p->data.val_occup_cont < p->suiv->data.val_occup_cont)){
                Conteneur aux=p->data;
                p->data=p->suiv->data;
                p->suiv->data=aux;
                echange=1;}
        }
    }while(echange==1);
}
void liste_prioritaire(ListeConteneur l){
    if (l.debut==NULL) {
        printf("aucun conteneur existant !\n");
        return;
    }
    ListeConteneur copie=copier_liste_conteneur(l);
    trier_Listeconteneur(&copie);
    afficher_conteneurs(&copie);
    liberer_ListeConteneur(&copie);
}
float historique_collecte_conteneur(ListeCollecte *lco,int id_cont){
    if (lco==NULL) return 0;
    float v=0;
    for (ElementCollecte *e=lco->debut; e!=NULL; e=e->suiv){
        if (e->data.id_cont==id_cont) v+=e->data.volume_collecte;
    }
    return v;
}
void stat_par_zone(ListeZone *lz, ListeCollecte *lco, ListeConteneur *lc){
    if (lz->debut==NULL) {
        printf("aucune zone existante !\n");
        return;
    }
    const char *ligne = "+--------+----------------+------------+------------+----------+------------+\n";
    printf("%s", ligne);
    printf(C_NUM "| %-6s | %-14s | %-10s | %-10s | %-8s | %-10s |\n" C_RESET,
           "Zone","Nom","Conteneurs","Occupation","Taux","Collecte");
    printf("%s", ligne);
    for (ElementZone *e=lz->debut; e!=NULL; e=e->suiv){
        float somme_occup=0,somme_max=0,volume=0;
        int nb=0;
        for (ElementConteneur *c=lc->debut; c!=NULL; c=c->suiv){
            if (c->data.id_zone==e->data.id_zone){
                somme_occup+=c->data.val_occup_cont;
                somme_max+=c->data.max_occup_cont;
                nb++;
                volume+=historique_collecte_conteneur(lco,c->data.id_cont);
            }
        }
        float t = (somme_max>0) ? 100*(somme_occup/somme_max) : 0;
        printf("| %-6d | %-14.14s | %10d | %10.2f | %7.1f%% | %10.2f |\n",
               e->data.id_zone, e->data.nom_zone, nb, somme_occup, t, volume);
    }
    printf("%s", ligne);
}
