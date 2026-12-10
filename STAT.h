#ifndef STAT
#define STAT

#include "zone.h"
#include "conteneur.h"
#include "camion.h"
#include "collecte.h"

void liste_prioritaire(conteneur tab[],int n)
void stat_par_zone(zone tab[],int n,collect c[],conteneur co[]);
void stat_par_camion(cam tab[],int n,collect c[],conteneur co[]);
void tri_conteneurs(conteneur tab[],int n);
void tri_collect(collecte tab[],collecte hist[],int n);
int rechercher_conteneur_par_emplacement(conteneur tab[],int n,char *emplacement);
int rechercher_conteneur_par_zone(conteneur tab[],int n,int id_zone);
int rechercher_camion_par_emplacement(camion tab[],int n,char *emplacement);
int rechercher_camion_par_id(camion tab[],int n,int id_cam);
void nombre_alertes(conteneur tab[],int n);
void recherche_cam_cont(ListeConteneur lcont,ListeCamion lcam);

#endif

