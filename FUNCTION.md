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

typedef struct ElementZone *ListeZone;

/* --- Conteneurs --- */
typedef struct ElementConteneur {
    Conteneur data;
    struct ElementConteneur *suiv;
} ElementConteneur;

typedef struct ElementConteneur *ListeConteneur ;

/* --- Camions --- */
typedef struct ElementCamion {
    Camion data;
    struct ElementCamion *suiv;
} ElementCamion;

typedef struct ElementCamion *ListeCamion ;

/* --- Historique des collectes --- */
typedef struct ElementCollecte {
    Collecte data;
    struct ElementCollecte *suiv;
} ElementCollecte;

typedef struct ElementCollecte *ListeCollecte ;
/* ============================================================
 *  3. PROTOTYPES - GESTION DES LISTES (V2)
 * ============================================================ */



/* ---- Conteneurs ---- */
Conteneur saisir_conteneur();
ListeConteneur* creation_liste_conteneur(ListeConteneur *l);
ElementConteneur*  ajouter_conteneur(ListeConteneur *l);
ElementConteneur*  supprimer_conteneur(ListeConteneur *l);
ElementConteneur *chercher_conteneur(ListeConteneur *l, int id_cont);
void afficher_conteneur(Conteneur c);
void afficher_conteneurs(ListeConteneur *l);
void afficher_conteneur_par_zone(ListeConteneur *l, int id_zone);
void afficher_conteneurs_filtres_par_zones(ListeZone *lz, ListeConteneur *lc);

/* ---- Camions ---- */
Camion saisir_camion();
ElementCamion*  ajouter_camion(ListeCamion *l, Camion c);
ElementCamion*  modifier_camion(ListeCamion *l, int id_cam);
ElementCamion*  supprimer_camion(ListeCamion *l, int id_cam);
ElementCamion *chercher_camion(ListeCamion *l, int id_cam);
ElementCamion *chercher_camion_disponible(ListeCamion *l, float volume);
void afficher_camion(Camion c);
void afficher_camions(ListeCamion *l);
void afficher_camion_par_zone(ListeCamion *l, int id_zone);

/* ---- Zones ---- */
Zone saisir_zone();
ElementZone*  ajouter_zone(ListeZone *l, Zone z);
ElementZone*  modifier_zone(ListeZone *l, int id_zone);
ElementZone*  supprimer_zone(ListeZone *l, int id_zone);
ElementZone *chercher_zone(ListeZone *l, int id_zone);
void afficher_zone(ListeZone *l);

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
