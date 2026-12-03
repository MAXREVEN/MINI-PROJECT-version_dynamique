#ifndef function_H_INCLUDED
#define function_H_INCLUDED

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* ============================================================
 *  1. STRUCTURES DE DONNEES (inchangees par rapport a la V1)
 * ============================================================ */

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
    int etat;            // 0 = actif, 1 = hors service, ...
} Conteneur;

typedef struct {
    int id_cam;
    char matricule[20];
    float max_occup_cam, val_occup_cam;
    int id_zone;
    int etat_dispo;      // 1 = disponible
} Camion;

typedef struct {
    int id_collecte, id_cont, id_cam;
    char date_hr_collecte[20];        // "JJ/MM/AAAA HH:MM"
    float volume_collecte;
} Collecte;

/* ============================================================
 *  2. STRUCTURES POUR LES LISTES CHAINEES (V2)
 *     Un Element = une donnee + un pointeur vers le suivant
 *     Une Liste  = un pointeur de tete + le nombre d'elements
 * ============================================================ */

/* --- Zones --- */
typedef struct ElementZone {
    Zone data;
    struct ElementZone *suiv;
} ElementZone;

typedef struct ListeZone{
    ElementZone * debut;
}ListeZone;

/* --- Conteneurs --- */
typedef struct ElementConteneur {
    Conteneur data;
    struct ElementConteneur *suiv;
} ElementConteneur;

typedef struct ListeConteneur{
    ElementConteneur * debut;
}ListeConteneur;

/* --- Camions --- */
typedef struct ElementCamion {
    Camion data;
    struct ElementCamion *suiv;
} ElementCamion;

typedef struct ListeCamion{
    ElementCamion* debut;
}ListeCamion;


/* --- Historique des collectes --- */
typedef struct ElementCollecte {
    Collecte data;
    struct ElementCollecte *suiv;
} ElementCollecte;
typedef struct ListeCollecte{
    ElementCollecte* debut;
}ListeCollecte;



typedef struct ElementCollecte *ListeCollecte ;
/* ============================================================
 *  3. PROTOTYPES - GESTION DES LISTES (V2)
 * ============================================================ */



/* ---- Conteneurs ---- */
Conteneur saisir_conteneur();
void ajout_en_tete(ListeConteneur *lc,Conteneur c);
void ajout_en_queue(ListeConteneur *lc,Conteneur c);
void ajout_Conteneur_selon_max_occup(ListeConteneur*lc,Conteneur c);
void  ajouter_conteneur(ListeConteneur *lc,Conteneur c);
void  supprimer_conteneur(ListeConteneur *lc,Conteneur c);
ElementConteneur *chercher_conteneur(ListeConteneur *lc, Conteneur c);
int valide_zoneC(ListeConteneur* lc,int idz);
void afficher_conteneur(Conteneur c);
void afficher_conteneurs(ListeConteneur *lc);
void afficher_conteneur_par_zone(ListeConteneur *lc, Zone z);
void afficher_conteneurs_filtres_par_zones(ListeZone *lz, ListeConteneur *lc);
void liberer_ListeConteneur(ListeConteneur* lc);

/* ---- Camions ---- */
Camion saisir_camion();
void ajouter_camion(ListeCamion *lcam, Camion c);
void  modifier_camion(ListeCamion *lcam, Camion c);
void  supprimer_camion(ListeCamion *lcam, Camion c);
ElementCamion *chercher_camion(ListeCamion *lcam, Camion c);
ElementCamion *chercher_camion_disponible(ListeCamion *lcam, Camion c);
void afficher_camion(Camion c);
void afficher_camions(ListeCamion *lcam);
void afficher_camion_par_zone(ListeCamion *lcam, ListeZone *lz);

/* ---- Zones ---- */
Zone saisir_zone();
void init_ListeZone(ListeZone* lz);
void ajoutZone_en_debut(ListeZone*lz,Zone z);
void ajoutZone_en_fin(ListeZone*lz,Zone z);
void ajouter_zone(ListeZone *lz, Zone z);
int valider_zoneZ(ListeZone*lz,Zone z);
void supprimer_zone(ListeZone *lz, Zone z);
void afficher_Zone(Zone z);
void afficher_ListeZone(ListeZone *lz);
void liberer_ListeZone(ListeZone*lz);

/* ---- Operations de collecte et vidage ---- */
struct tm maintenant(void);
void date(char *buf, size_t size);
Collecte format(Conteneur a, Camion b, float z);
void vider_conteneur(ListeConteneur *lc, ListeCamion *lcam, ListeCollecte *lcoll);
void dech_camion(ListeCamion *l);
void hist_collecte(ListeCollecte *l);
int  ajouter_collecte(ListeCollecte *l, Collecte c);

/* ---- Statistiques et alertes ---- */
void afficher_conteneurs_alerte(ListeConteneur *l);
void stats_par_zone(ListeZone *lz, ListeConteneur *lc, ListeCollecte *lcoll);
void stats_par_camion(ListeCamion *lcam, ListeCollecte *lcoll);
void trier_conteneurs_taux(ListeConteneur *l);
void trier_collectes_date(ListeCollecte *l);

/* ---- Fichiers texte (persistance) ---- */
int sauvegarder_zones(ListeZone *l, const char *nom_fichier);
int sauvegarder_conteneurs(ListeConteneur *l, const char *nom_fichier);
int sauvegarder_camions(ListeCamion *l, const char *nom_fichier);
int sauvegarder_collectes(ListeCollecte *l, const char *nom_fichier);

int charger_zones(ListeZone *l, const char *nom_fichier);
int charger_conteneurs(ListeConteneur *l, const char *nom_fichier);
int charger_camions(ListeCamion *l, const char *nom_fichier);
int charger_collectes(ListeCollecte *l, const char *nom_fichier);

#endif
