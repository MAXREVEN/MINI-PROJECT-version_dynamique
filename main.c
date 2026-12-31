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
    /* activer les couleurs ANSI dans la console Windows */
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (GetConsoleMode(console, &mode))
        SetConsoleMode(console, mode | 0x0004); /* ENABLE_VIRTUAL_TERMINAL_PROCESSING */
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
    while (!quitter)
    {
        printf(C_NUM "1." C_RESET " Gestion des zones et conteneurs\n");
        printf(C_NUM "2." C_RESET " Gestion des camions de collecte\n");
        printf(C_NUM "3." C_RESET " Opérations de collecte et vidage\n");
        printf(C_NUM "4." C_RESET " Statistiques et alertes\n");
        printf(C_NUM "5." C_RESET " afficher le tableau de bord\n");
        printf(C_QUIT "0." C_RESET " Quitter\n" );
        printf(C_PROMPT "Donner votre choix: " C_RESET);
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
                printf(C_NUM "1." C_RESET " Ajouter un conteneur / une zone\n");
                printf(C_NUM "2." C_RESET " Modifier les informations d'un conteneur\n");
                printf(C_NUM "3." C_RESET " Supprimer un conteneur\n");
                printf(C_NUM "4." C_RESET " Afficher la liste des conteneurs\n");
                printf(C_NUM "5." C_RESET " Afficher les conteneurs filtres par zone\n");
                printf(C_QUIT "0." C_RESET " precedent\n" );
                printf(C_PROMPT "Donner votre choix: " C_RESET);
                scanf("%d", &choix);
                switch (choix)
                {
                case 1:
                {
                    int c;
                    printf(C_NUM "1." C_RESET " Ajouter une zone\n");
                    printf(C_NUM "2." C_RESET " Ajouter un conteneur\n");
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
                printf(C_NUM "1." C_RESET " Ajouter un camion\n");
                printf(C_NUM "2." C_RESET " Modifier les informations d'un camion\n");
                printf(C_NUM "3." C_RESET " Supprimer un camion\n");
                printf(C_NUM "4." C_RESET " Afficher tous les camions et leur taux de remplissage\n");
                printf(C_NUM "5." C_RESET " Afficher camions filtres par zones \n");
                printf(C_QUIT "0." C_RESET " precedent\n");
                printf(C_PROMPT "Donner votre choix = " C_RESET);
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
                printf(C_NUM "1." C_RESET " Vider un conteneur\n");
                printf(C_NUM "2." C_RESET " Décharger un camion\n");
                printf(C_NUM "3." C_RESET " Afficher l'historique complet des opérations de collecte\n");
                printf(C_QUIT "0." C_RESET " precedent\n");
                printf(C_PROMPT "Donner votre choix: " C_RESET);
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
                printf(C_NUM "1." C_RESET " Afficher la liste prioritaire des conteneurs saturés ou en alerte\n");
                printf(C_NUM "2." C_RESET " Statistiques de remplissage et de volume collecté par zone\n");
                printf(C_NUM "3." C_RESET " Statistiques par camion\n");
                printf(C_NUM "4." C_RESET " Tri des conteneurs ou des opérations\n");
                printf(C_NUM "5." C_RESET " Recherche d'un conteneur ou d'un camion par ID, emplacement ou zone\n");
                printf(C_QUIT "0." C_RESET " precedent\n");

                printf(C_PROMPT "Donner votre choix: " C_RESET);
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
                    printf(C_NUM "1." C_RESET "tri liste de zone\n");
                    printf(C_NUM "2." C_RESET "tri liste de conteneurs\n");
                    printf(C_NUM "3." C_RESET "tri liste de camions\n");
                    printf(C_NUM "4." C_RESET "tri liste de collecte\n");
                    scanf("%d",&choix);
                    printf(C_PROMPT "critere: " C_RESET);
                    scanf("%d",&critere);  // depends de choix precedent
                    printf(C_PROMPT "\nordre: \n" C_RESET);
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
