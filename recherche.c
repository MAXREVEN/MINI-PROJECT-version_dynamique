#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>
#include "FUNCTION.h"

void recherche_cam_cont(ListeConteneur lcont,ListeCamion lcam)
{
    int choix1,choix2,choix3;
    printf(C_NUM "1." C_RESET " recherche des conteneures\n");
    printf(C_NUM "2." C_RESET " recherche des camion\n");
    scanf("%d", &choix1);
    switch(choix1)
    {
    case 1:
    {
        printf(C_NUM "1." C_RESET " recherche par ID\n");
        printf(C_NUM "2." C_RESET " recherche par emplacement\n");
        printf(C_NUM "3." C_RESET " recherche par zone\n");
        scanf("%d",&choix2);
        switch(choix2)
        {
        case 1:
        {
            int x;
            ElementConteneur* parc=lcont.debut;
            printf("donner l'id du conteneur : \n");
            scanf("%d",&x);
            while(parc!=NULL && parc->data.id_cont!=x)
            {
                parc=parc->suiv;
            }
            if (parc!=NULL)
            {printf("conteneur existe! :) \n");}
            else
            {printf("conteneur n'existe pas :( \n");}
            break;
        }
        case 2:
        {
            char x[60];
            ElementConteneur* parc=lcont.debut;
            printf("donner l'emplacement du conteneur : \n");
            scanf(" %59[^\n]", x);
            while(parc!=NULL && strcmp(parc->data.emplacement, x)!=0)
            {
                parc=parc->suiv;
            }
            if (parc!=NULL)
            {printf("conteneur existe! :) \n");}
            else
            {printf("conteneur n'existe pas :( \n");}
            break;
        }
        case 3:
        {
            int x;
            ElementConteneur* parc=lcont.debut;
            printf("donner l'id de la zone ou se trouve le conteneur : \n");
            scanf("%d",&x);
            while(parc!=NULL && parc->data.id_zone!=x)
            {
                parc=parc->suiv;
            }
            if (parc!=NULL)
            {printf("conteneur existe! :) \n");}
            else
            {printf("conteneur n'existe pas :( \n");}
            break;
        }
        default:
            printf("choix invalide\n");
            break;
        }
        break;
    }
    case 2:
    {
        printf(C_NUM "1." C_RESET " recherche par ID\n");
        printf(C_NUM "2." C_RESET " recherche par matricule\n");
        printf(C_NUM "3." C_RESET " recherche par zone\n");
        scanf("%d",&choix3);
        switch(choix3)
        {
        case 1:
        {
            int x;
            ElementCamion* parc=lcam.debut;
            printf("donner l'id du camion : \n");
            scanf("%d",&x);
            while(parc!=NULL && parc->data.id_cam!=x)
            {
                parc=parc->suiv;
            }
            if (parc!=NULL)
            {printf("camion existe! :) \n");}
            else
            {printf("camion n'existe pas :( \n");}
            break;
        }
        case 2:
        {
            char x[20];
            ElementCamion* parc=lcam.debut;
            printf("donner la matricule du camion : \n");
            scanf(" %19[^\n]", x);
            while(parc!=NULL && strcmp(parc->data.matricule, x)!=0)
            {
                parc=parc->suiv;
            }
            if (parc!=NULL)
            {printf("camion existe! :) \n");}
            else
            {printf("camion n'existe pas :( \n");}
            break;
        }
        case 3:
        {
            int x;
            ElementCamion* parc=lcam.debut;
            printf("donner l'id de la zone ou se trouve le camion : \n");
            scanf("%d",&x);
            while(parc!=NULL && parc->data.id_zone!=x)
            {
                parc=parc->suiv;
            }
            if (parc!=NULL)
            {printf("camion existe! :) \n");}
            else
            {printf("camion n'existe pas :( \n");}
            break;
        }
        default:
            printf("choix invalide\n");
            break;
        }
        break;
    }
    }
    return;
}
