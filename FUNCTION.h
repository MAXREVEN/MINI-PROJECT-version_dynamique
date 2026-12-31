#ifndef function_H_INCLUDED
#define function_H_INCLUDED

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* couleurs ANSI pour les menus */
#define C_RESET  "\033[0m"
#define C_NUM    "\033[1;36m"   /* cyan : numero d'option */
#define C_QUIT   "\033[1;31m"   /* rouge : retour / quitter */
#define C_PROMPT "\033[1;33m"   /* jaune : saisie du choix */

#define F_zone      "zones.dat"
#define F_conteneur "conteneurs.dat"
#define F_camion    "camions.dat"
#define F_collectes "collectes.dat"
typedef struct
{
    int id_zone;
    char nom_zone[50];
    char description[100];
} Zone;

typedef struct {
    int id_cont;
    char emplacement[60];
    float max_occup_cont, val_notif_cont, val_occup_cont;
    int id_zone;
    int etat;            // 1 = actif , 0 = hors service
    float x,y;
} Conteneur;

typedef struct {
    int id_cam;
    char matricule[20];
    float max_occup_cam, val_occup_cam;
    int id_zone;
    int etat_dispo;      // 1 = disponible , 0 = indisponible
    float x,y;
} Camion;

typedef struct {
    int id_collecte, id_cont, id_cam;
    char date_hr_collecte[20];        // "JJ/MM/AAAA HH:MM"
    float volume_collecte;
} Collecte;


typedef struct ElementZone {
    Zone data;
    struct ElementZone *suiv;
} ElementZone;

typedef struct ListeZone{
    ElementZone * debut;
}ListeZone;

typedef struct ElementConteneur {
    Conteneur data;
    struct ElementConteneur *suiv;
} ElementConteneur;

typedef struct ListeConteneur{
    ElementConteneur * debut;
}ListeConteneur;

typedef struct ElementCamion {
    Camion data;
    struct ElementCamion *suiv;
} ElementCamion;

typedef struct ListeCamion{
    ElementCamion* debut;
}ListeCamion;


typedef struct ElementCollecte {
    Collecte data;
    struct ElementCollecte *suiv;
} ElementCollecte;
typedef struct ListeCollecte{
    ElementCollecte* debut;
}ListeCollecte;

Conteneur saisir_conteneur(ListeZone *z);
void init_ListeConteneur(ListeConteneur* lc);
void ajout_en_tete(ListeConteneur *lc,Conteneur c);
void ajout_en_queue(ListeConteneur *lc,Conteneur c);
void ajout_Conteneur_selon_max_occup(ListeConteneur*lc,Conteneur c);
void  ajouter_conteneur(ListeConteneur *lc,Conteneur c);
void  modifier_conteneur(ListeConteneur *lc,ListeZone *lz, int id_cont);
void  supprimer_conteneur(ListeConteneur *lc,int id_cont);
ElementConteneur *chercher_conteneur(ListeConteneur *lc, int id_cont);
Conteneur *rechercher_conteneur(ListeConteneur *l,int id_cont);
int valide_zoneC(ListeConteneur* lc,int idz);
void afficher_conteneur(Conteneur c);
void afficher_conteneurs(ListeConteneur *lc);
void afficher_conteneur_par_zone(ListeConteneur *lc, Zone z);
void afficher_conteneurs_filtres_par_zones(ListeZone *lz, ListeConteneur *lc);
void liberer_ListeConteneur(ListeConteneur* lc);

Camion saisir_camion(ListeZone *z);
void afficher_camion(Camion c);
Camion *rechercher_camion(ListeCamion *l, int id);
void initialiser_liste_Camion(ListeCamion *l);
void afficher_Camions(ListeCamion *l);
void ajouter_camion_en_tete(ListeCamion *l, ListeZone *z);
void ajouter_camion_en_fin(ListeCamion *l, ListeZone *z);
void ajouter_camion(ListeCamion *l,ListeZone *z);
ElementCamion *chercher_ElementCamion(ListeCamion *l, int id_cam);
void supprimer_camion_tete(ListeCamion *l);
void supprimer_camion_fin(ListeCamion *l);
void supprimer_camion_par_id(ListeCamion *l,int id_cam);
void supprimer_camion(ListeCamion *l);
int valider_zone_camion(ListeCamion *l, int id_zone);
void afficher_camion_par_zone(ListeCamion *l, int id_zone);
void afficher_camion_filtres_par_zones(ListeZone *lz, ListeCamion *lc);
Camion *chercher_camion_disponible(ListeCamion *l);
void  modifier_camion(ListeCamion *l,ListeZone *z, int id_cam);
Camion *chercher_camion_proche(ListeCamion *l,Conteneur c);
float distance(float x1, float y1, float x2, float y2);
void afficher_carte(ListeZone *lz, ListeConteneur *lc, ListeCamion *lcam);

Zone saisir_zone();
void init_ListeZone(ListeZone* lz);
void ajoutZone_en_debut(ListeZone*lz,Zone z);
void ajoutZone_en_fin(ListeZone*lz,Zone z);
void ajouter_zone(ListeZone *lz, Zone z);
int valider_zoneZ(ListeZone*lz,Zone z);
void suppr_zone_Z(ListeZone *lz,Zone z);
int zone_existe(ListeZone *l,int id_zone);
void supprimer_zone(ListeZone *lz, Zone z);
void afficher_Zone(Zone z);
void afficher_ListeZone(ListeZone *lz);
void liberer_ListeZone(ListeZone*lz);

struct tm maintenant(void);
void date(char *buf, size_t size);
Collecte format(Conteneur a, Camion b, float z);
void vider_conteneur(ListeConteneur *lc, ListeCamion *lcam, ListeCollecte *lcoll);
void dech_camion(ListeCamion *l);
void hist_collecte(ListeCollecte *l);
int  ajouter_collecte(ListeCollecte *l, Collecte c);

ListeConteneur copier_liste_conteneur(ListeConteneur l);
void trier_Listeconteneur(ListeConteneur *l);
void liste_prioritaire(ListeConteneur l);
float historique_collecte_conteneur(ListeCollecte *lco, int id_cont);
void stat_par_zone(ListeZone *lz, ListeCollecte *lco, ListeConteneur *lc);
void afficher_conteneurs_alerte(ListeConteneur *l);
void stats_par_zone(ListeZone *lz, ListeConteneur *lc, ListeCollecte *lcoll);
void stats_par_camion(ListeCamion *lcam, ListeCollecte *lcoll);
void trier_conteneurs_taux(ListeConteneur *l);
void trier_collectes_date(ListeCollecte *l);

int sauvegarder_zones(ListeZone *l, const char *nom_fichier);
int sauvegarder_conteneurs(ListeConteneur *l, const char *nom_fichier);
int sauvegarder_camions(ListeCamion *l, const char *nom_fichier);
int sauvegarder_collectes(ListeCollecte *l, const char *nom_fichier);

int charger_zones(ListeZone *l, const char *nom_fichier);
int charger_conteneurs(ListeConteneur *l, const char *nom_fichier);
int charger_camions(ListeCamion *l, const char *nom_fichier);
int charger_collectes(ListeCollecte *l, const char *nom_fichier);

void recherche_cam_cont(ListeConteneur lcont,ListeCamion lcam);

void stats_par_camion(ListeCamion *lcam, ListeCollecte *lcoll);
void trier_zones(ListeZone *lz, int critere, int ordre);
void trier_conteneurs(ListeConteneur *lc, int critere, int ordre);
void trier_camions(ListeCamion *lcam, int critere, int ordre);
void trier_collectes(ListeCollecte *l, int critere, int ordre);

#endif
