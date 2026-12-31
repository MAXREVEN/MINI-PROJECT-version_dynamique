#include <stdio.h>
#include <stdlib.h>
#include "FUNCTION.h"
#define x_max 100.0
#define y_max 100.0
#define LARGEUR 20
#define HAUTEUR 6

void afficher_carte(ListeZone *lz, ListeConteneur *lc, ListeCamion *lcam) {
    printf("\n+--------------------------------------------------------------------------+\n");
    printf("|                  TABLEAU DE BORD - VILLE INTELLIGENTE                    |\n");
    printf("+--------------------------------------------------------------------------+\n");
    if (lz==NULL || lz->debut==NULL){
        printf("|                  Aucune zone existante !                                 |\n");
        printf("+--------------------------------------------------------------------------+\n");
    }
    else{
        for (ElementZone *z=lz->debut; z!=NULL; z=z->suiv){
            int nc=0,nt=0;
            if (lc!=NULL){
                for (ElementConteneur *c=lc->debut; c!=NULL; c=c->suiv){
                    if (c->data.id_zone==z->data.id_zone) nc++;
                }
            }
            if (lcam!=NULL){
                for (ElementCamion *t=lcam->debut; t!=NULL; t=t->suiv){
                    if (t->data.id_zone==z->data.id_zone) nt++;
                }
            }
            printf("| ZONE %d : %s | CONTENEURS: %d | CAMIONS: %d |\n",z->data.id_zone,z->data.nom_zone,nc,nt);
            printf("|--------------------------------------------------------------------------|\n");
            if (lc!=NULL){
                for (ElementConteneur *c=lc->debut; c!=NULL; c=c->suiv){
                    if (c->data.id_zone==z->data.id_zone){
                        float r=(c->data.max_occup_cont>0)?(c->data.val_occup_cont/c->data.max_occup_cont)*100.0f:0.0f;
                        printf("| C%d %s (%.2f,%.2f) [%.2f %%] (%.2f/%.2f) |\n",c->data.id_cont,c->data.emplacement,c->data.x,c->data.y,r,c->data.val_occup_cont,c->data.max_occup_cont);
                    }
                }
            }
            if (lcam!=NULL){
                for (ElementCamion *t=lcam->debut; t!=NULL; t=t->suiv){
                    if (t->data.id_zone==z->data.id_zone){
                        float r=(t->data.max_occup_cam>0)?(t->data.val_occup_cam/t->data.max_occup_cam)*100.0f:0.0f;
                        printf("| T%d %s (%.2f,%.2f) [%.2f %%] (%.2f/%.2f) |\n",t->data.id_cam,t->data.matricule,t->data.x,t->data.y,r,t->data.val_occup_cam,t->data.max_occup_cam);
                    }
                }
            }
            if (nc==0 && nt==0) printf("| Aucun conteneur ni camion existant dans cette zone\n");
            printf("|--------------------------------------------------------------------------|\n\n");
        }
    }
    printf("                     5 MINI-CARTE (C=conteneur, T=camion)\n\n");
    for(int y=HAUTEUR-1;y>=0;y--){
        printf(" %3.0f | ",(y*y_max)/(HAUTEUR-1));
        for(int x=0;x<LARGEUR;x++){
            char symbole='.';
            if(lc!=NULL){
                for(ElementConteneur *c=lc->debut;c!=NULL;c=c->suiv){
                    int px=(int)(c->data.x/x_max*(LARGEUR-1));
                    int py=(int)(c->data.y/y_max*(HAUTEUR-1));
                    if(px==x&&py==y){
                        symbole='C';
                        break;
                    }
                }
            }
            if(lcam!=NULL){
                for(ElementCamion *t=lcam->debut;t!=NULL;t=t->suiv){
                    int px=(int)(t->data.x/x_max*(LARGEUR-1));
                    int py=(int)(t->data.y/y_max*(HAUTEUR-1));
                    if(px==x&&py==y){
                        symbole='T';
                        break;
                    }
                }
            }
            printf("%c",symbole);
        }
        printf("\n");
    }
    printf("     +------------------------------------------------------------> x\n");
    printf("       0        25        50        75       100\n");
    printf("\n\n");
}
