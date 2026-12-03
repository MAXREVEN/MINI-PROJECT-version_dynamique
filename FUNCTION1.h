#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct{
    int id_zone;
    char nom_zone[50];
    char description[100];
}Zone;

typedef struct{
    int id_cont;
    char emplacement[60];
    float max_occup_cont, val_notif_cont, val_occup_cont;
    int id_zone;
    int etat;            // 0 = actif, 1 = hors service, ...
}Conteneur;

typedef struct{
    int id_cam;
    char matricule[20];
    float max_occup_cam, val_occup_cam;
    int id_zone;
    int etat_dispo;      // 1 = disponible
}Camion;

typedef struct{
    int id_collecte, id_cont, id_cam;
    char date_hr_collecte[20];        // "JJ/MM/AAAA HH:MM"
    float volume_collecte;
}Collecte;

typedef struct ElementZone {
    Zone data;
    struct ElementZone *suiv;
} ElementZone;

typedef struct ListeZone{
    ElementZone *tete;
}ListeZone;

typedef struct ElementConteneur {
    Conteneur data;
    struct ElementConteneur *suiv;
} ElementConteneur;

typedef struct ListeConteneur{
    ElementConteneur *tete;
}ListeConteneur;

typedef struct ElementCamion{
    Camion data;
    struct ElementCamion *suiv;
}ElementCamion;

typedef struct ListeCamion{
    ElementCamion *tete;
}ListeCamion;

typedef struct ElementCollecte{
    Collecte data;
    struct ElementCollecte *suiv;
}ElementCollecte;

typedef struct ListeCollecte{
    ElementCollecte *tete;
}ListeCollecte;

Conteneur saisir_conteneur();
void afficher_conteneur(Conteneur c);
Conteneur *chercher_conteneur(Conteneur tab[], int n, int id);
void initialiser_liste_conteneur(ListeConteneur *l);
void afficher_conteneurs(ListeConteneur *l);
void ajouter_conteneur_en_tete(ListeConteneur *l, ListeZone z);
void ajouter_conteneur_en_fin(ListeConteneur *l, ListeZone z);
void ajouter_conteneur_par_position(ListeConteneur *l, ListeZone z, int pos);
void ajouter_conteneur(ListeConteneur *l);
ElementConteneur *chercher_ElementConteneur(ListeConteneur *l, int id_cont);
void supprimer_conteneur_tete(ListeConteneur *l);
void supprimer_conteneur_fin(listeConteneur *l);
void supprimer_conteneur_par_position(ListeConteneur *l, int pos);
void supprimer_conteneur(ListeConteneur *l);
int valide_zone(ListeConteneur *l, int id_zone);
void afficher_conteneur_par_zone(ListeConteneur *l, int id_zone);
void afficher_conteneurs_filtres_par_zones(ListeZone *lz, ListeConteneur *lc);
Camion saisir_camion();
ElementCamion*  ajouter_camion(ListeCamion *l,Camion c);
ElementCamion*  modifier_camion(ListeCamion *l,int id_cam);
ElementCamion*  supprimer_camion(ListeCamion *l,int id_cam);
ElementCamion *chercher_camion(ListeCamion *l,int id_cam);
ElementCamion *chercher_camion_disponible(ListeCamion *l,float volume);
void afficher_camion(Camion c);
void afficher_camions(ListeCamion *l);
void afficher_camion_par_zone(ListeCamion *l,int id_zone);
Zone saisir_zone();
ElementZone*  ajouter_zone(ListeZone *l,Zone z);
ElementZone*  modifier_zone(ListeZone *l,int id_zone);
ElementZone*  supprimer_zone(ListeZone *l,int id_zone);
ElementZone *chercher_zone(ListeZone *l,int id_zone);
void afficher_zone(ListeZone *l);
struct tm maintenant(void);
void date(char *buf, size_t size);
Collecte format(Conteneur a, Camion b, float z);
void vider_conteneur(ListeConteneur *lc,ListeCamion *lcam,ListeCollecte *lcoll);
void dech_camion(ListeCamion *l);
