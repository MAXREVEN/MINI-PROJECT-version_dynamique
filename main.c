#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>
#include "FUNCTION.h"
#define x_max 100.0
#define y_max 100.0

int main()
{
    SetConsoleOutputCP(65001);
    int choix, run;
    time_t secondes;
    struct tm instant;
    ListeConteneur lcont={NULL};
    ListeZone lz={NULL};
    ListeCamion lcam={NULL};
    ListeCollecte lcoll={NULL};
    charger_conteneurs(&lcont,F_conteneur);
    charger_zones(&lz,F_zone);
    charger_camions(&lcam,F_camion);
    charger_collectes(&lcoll,F_collectes);
    int quitter = 0;
    while (!quitter) {
    {
        printf("1. Gestion des zones et conteneurs\n");
        printf("2. Gestion des camions de collecte\n");
        printf("3. Opérations de collecte et vidage\n");
        printf("4. Statistiques et alertes\n");
        printf("5. afficher le tableau de bord\n");
        printf("0. Quitter\n" );
        printf("Donner votre choix: ");
        if (scanf("%d",&choix)!=1){
                while(getchar()!='\n');
                printf("Choix errone!\n");
                continue;}
        switch (choix)
        {
        case 1:
        {
            run = 1;
            while (run)
            {
                printf("1. Ajouter un conteneur / une zone\n");
                printf("2. Modifier les informations d'un conteneur\n");
                printf("3. Supprimer un conteneur\n");
                printf("4. Afficher la liste des conteneurs\n");
                printf("5. Afficher les conteneurs filtres par zone\n");
                printf("0. precedent\n" );
                printf("Donner votre choix: ");
                scanf("%d", &choix);
                switch (choix)
                {
                case 1:
                {
                    int c;
                    printf("1. Ajouter une zone\n");
                    printf("2. Ajouter un conteneur\n");
                    scanf("%d", &c);
                    switch (c){
                    case 1:{
                        int rep=0;
                        do{
                        Zone z;
                        z=saisir_zone();
                        ajouter_zone(&lz,z);
                        printf("Voulez vous ajouter une zone? 1 si oui, 0 sinon : \n");
                        scanf("%d",&rep);
                        }while(rep==1);
                        break;}
                    case 2:{
                        if (lz.debut == NULL) { printf("Ajoutez d'abord une zone\n"); break; }
                        int reponse=0;
                        do
                        {
                        Conteneur c;
                        c=saisir_conteneur(&lz);
                        ajouter_conteneur(&lcont,c);
                        printf("Voulez vous ajouter un conteneur? 1 si oui, 0 sinon : \n");
                        scanf("%d",&reponse);
                        }while (reponse==1);
                        break;}
                    default:
                        printf("choix errone!\n");
                    }
                    break;
                }
                case 2:
                {   printf("Saisir l'id du conteneur = ");
                    int id;
                    scanf("%i",&id);
                    modifier_conteneur(&lcont,&lz,id);
                    break;
                }
                case 3:
                {   printf("Saisir l'id du conteneur = ");
                    int id_cont;
                    scanf("%i",&id_cont);
                    supprimer_conteneur(&lcont,id_cont);
                    break;
                }
                case 4:
                {
                    afficher_conteneurs(&lcont);
                    break;
                }
                case 5:
                {
                    afficher_conteneurs_filtres_par_zones(&lz,&lcont);
                    break;
                }
                case 0:
                    run = 0;
                    break;
                default:
                    printf("choix errone!\n");
                }
            }
            break;
        }
        case 2:
        {
            run = 1;
            while (run)
            {
                printf("1. Ajouter un camion\n");
                printf("2. Modifier les informations d'un camion\n");
                printf("3. Supprimer un camion\n");
                printf("4. Afficher tous les camions et leur taux de remplissage\n");
                printf("5. Afficher camions filtres par zones \n");
                printf("0. precedent\n");
                printf("Donner votre choix = ");
                scanf("%d",&choix);
                switch (choix)
                {
                case 1:
                    {
                        ajouter_camion(&lcam,&lz);
                        break;
                    }
                case 2:
                    {
                        int id_cam;
                        printf("Saisir l'id du camion = ");
                        scanf("%d",&id_cam);
                        modifier_camion(&lcam,&lz,id_cam);
                        break;
                    }
                case 3:
                    {
                        supprimer_camion(&lcam);
                        break;
                    }
                case 4:
                    {
                        afficher_Camions(&lcam);
                        break;
                    }
                case 5:
                    {
                        afficher_camion_filtres_par_zones(&lz,&lcam);
                        break;
                    }
                case 0:
                    run=0;
                    break;
                default:
                    printf("choix errone!\n");
                }
            }
            break;
        }
        case 3:
        {
            run = 1;
            while (run)
            {
                printf("1. Vider un conteneur\n");
                printf("2. Décharger un camion\n");
                printf("3. Afficher l'historique complet des opérations de collecte\n");
                printf("0. precedent\n");
                printf("Donner votre choix: ");
                if (scanf("%d", &choix) != 1) {
                    while (getchar() != '\n');
                        continue;
                }
                switch (choix)
                {
                case 1:
                    vider_conteneur(&lcont, &lcam, &lcoll);
                    break;
                case 2:
                    dech_camion(&lcam);
                    break;
                case 3:
                    hist_collecte(&lcoll);
                    break;
                case 0:
                    run = 0;
                    break;
                }
            }
            break;
        }
        case 4:
        {
            run = 1;
            while (run)
            {
                printf("1. Afficher la liste prioritaire des conteneurs saturés ou en alerte\n");
                printf("2. Statistiques de remplissage et de volume collecté par zone\n");
                printf("3. Statistiques par camion\n");
                printf("4. Tri des conteneurs ou des opérations\n");
                printf("5. Recherche d'un conteneur ou d'un camion par ID, emplacement ou zone\n");
                printf("0. precedent\n");

                printf("Donner votre choix: ");
                scanf("%d", &choix);
                switch (choix)
                {
                case 1:
                {
                    liste_prioritaire(lcont);
                    break;
                }
                case 2:
                {
                    stat_par_zone(&lz, &lcoll, &lcont);
                    break;
                }
                case 3:
                {
                    stats_par_camion(&lcam, &lcoll);
                    break;
                }
                case 4:
                {
                    int choix,critere,ordre;
                    printf("1.tri liste de zone\n");
                    printf("2.tri liste de conteneurs\n");
                    printf("3.tri liste de camions\n");
                    printf("4.tri liste de collecte\n");
                    scanf("%d",&choix);
                    printf("critere: ");
                    scanf("%d",&critere);  // depends de choix precedent
                    printf("\nordre: \n");
                    scanf("%d",&ordre); // 0 asc et 1 dec
                    switch(choix){
                        case 1: {
                            trier_zones(&lz, critere, ordre);
                            break;}
                        case 2: {
                            trier_conteneurs(&lcont, critere, ordre);
                            break;}
                        case 3: {
                            trier_camions(&lcam, critere, ordre);
                            break;}
                        case 4: {
                            trier_collectes(&lcoll, critere, ordre);
                            break;}
                        default: printf("choix invalide!\n");
                    }
                    break;
                }
                case 5:
                {
                    recherche_cam_cont(lcont,lcam);
                    break;
                }
                case 0:{
                    run = 0;
                    break;
                }
                }
            }
            break;
        }
        case 5:
            afficher_carte(&lz,&lcont,&lcam);
            break;
        case 0:
            case 0:
                quitter = 1;
                break;
        default:
            printf("Choix errone!\n");
        }
    }
    sauvegarder_conteneurs(&lcont,F_conteneur);
    sauvegarder_zones(&lz,F_zone);
    sauvegarder_camions(&lcam,F_camion);
    sauvegarder_collectes(&lcoll,F_collectes);
    return 0;
}

