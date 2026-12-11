#include <stdio.h>
#include <stdlib.h>
#include "FUNCTION.h"





#define TRI_ASC  0
#define TRI_DESC 1


#define ZONE_ID           0
#define ZONE_NOM          1
#define ZONE_DESCRIPTION  2


#define CONT_ID           0
#define CONT_EMPLACEMENT  1
#define CONT_TAUX         2
#define CONT_OCCUPATION   3
#define CONT_ZONE         4
#define CONT_ETAT         5


#define CAM_ID            0
#define CAM_MATRICULE     1
#define CAM_TAUX          2
#define CAM_CHARGE        3
#define CAM_ZONE          4
#define CAM_DISPONIBILITE 5


#define COLL_ID           0
#define COLL_DATE         1
#define COLL_VOLUME       2
#define COLL_CONT         3
#define COLL_CAM          4

/* ============================================================
 *  ZONES
 * ============================================================ */

void trier_zones(ListeZone *lz, int critere, int ordre)
{
    if (lz == NULL || lz->debut == NULL || lz->debut->suiv == NULL) return;

    ElementZone *courant = lz->debut->suiv;
    while (courant != NULL) {
        ElementZone *suivantCourant = courant->suiv;

        ElementZone *p = lz->debut;
        
        while (p != courant) {
            int r = 0;  
            switch (critere) {
                case ZONE_ID:
                    r = p->data.id_zone - courant->data.id_zone;
                    break;
                case ZONE_NOM:
                    r = strcmp(p->data.nom_zone, courant->data.nom_zone);
                    break;
                case ZONE_DESCRIPTION:
                    r = strcmp(p->data.description, courant->data.description);
                    break;
            }
            if (ordre == TRI_DESC) r = -r;
            if (r > 0) break;
            p = p->suiv;
        }
        
        while (p != courant) {
            Zone temp = p->data;
            p->data = courant->data;
            courant->data = temp;
            p = p->suiv;
        }
        courant = suivantCourant;
    }
}



void trier_conteneurs(ListeConteneur *lc, int critere, int ordre)
{
    if (lc == NULL || lc->debut == NULL || lc->debut->suiv == NULL) return;

    ElementConteneur *courant = lc->debut->suiv;
    while (courant != NULL) {
        ElementConteneur *suivantCourant = courant->suiv;

        ElementConteneur *p = lc->debut;
        while (p != courant) {
            int r = 0;
            switch (critere) {
                case CONT_ID:
                    r = p->data.id_cont - courant->data.id_cont;
                    break;
                case CONT_EMPLACEMENT:
                    r = strcmp(p->data.emplacement, courant->data.emplacement);
                    break;
                case CONT_TAUX: {
                    float tp = 0.0f, tc = 0.0f;
                    if (p->data.max_occup_cont > 0)
                        tp = p->data.val_occup_cont / p->data.max_occup_cont;
                    if (courant->data.max_occup_cont > 0)
                        tc = courant->data.val_occup_cont / courant->data.max_occup_cont;
                    r = (tp > tc) - (tp < tc);
                    break;
                }
                case CONT_OCCUPATION:
                    r = (p->data.val_occup_cont > courant->data.val_occup_cont)
                      - (p->data.val_occup_cont < courant->data.val_occup_cont);
                    break;
                case CONT_ZONE:
                    r = p->data.id_zone - courant->data.id_zone;
                    break;
                case CONT_ETAT:
                    r = p->data.etat - courant->data.etat;
                    break;
            }
            if (ordre == TRI_DESC) r = -r;
            if (r > 0) break;
            p = p->suiv;
        }
        while (p != courant) {
            Conteneur temp = p->data;
            p->data = courant->data;
            courant->data = temp;
            p = p->suiv;
        }
        courant = suivantCourant;
    }
}



void trier_camions(ListeCamion *lcam, int critere, int ordre)
{
    if (lcam == NULL || lcam->debut == NULL || lcam->debut->suiv == NULL) return;

    ElementCamion *courant = lcam->debut->suiv;
    while (courant != NULL) {
        ElementCamion *suivantCourant = courant->suiv;

        ElementCamion *p = lcam->debut;
        while (p != courant) {
            int r = 0;
            switch (critere) {
                case CAM_ID:
                    r = p->data.id_cam - courant->data.id_cam;
                    break;
                case CAM_MATRICULE:
                    r = strcmp(p->data.matricule, courant->data.matricule);
                    break;
                case CAM_TAUX: {
                    float tp = 0.0f, tc = 0.0f;
                    if (p->data.max_occup_cam > 0)
                        tp = p->data.val_occup_cam / p->data.max_occup_cam;
                    if (courant->data.max_occup_cam > 0)
                        tc = courant->data.val_occup_cam / courant->data.max_occup_cam;
                    r = (tp > tc) - (tp < tc);
                    break;
                }
                case CAM_CHARGE:
                    r = (p->data.val_occup_cam > courant->data.val_occup_cam)
                      - (p->data.val_occup_cam < courant->data.val_occup_cam);
                    break;
                case CAM_ZONE:
                    r = p->data.id_zone - courant->data.id_zone;
                    break;
                case CAM_DISPONIBILITE:
                    r = p->data.etat_dispo - courant->data.etat_dispo;
                    break;
            }
            if (ordre == TRI_DESC) r = -r;
            if (r > 0) break;
            p = p->suiv;
        }
        while (p != courant) {
            Camion temp = p->data;
            p->data = courant->data;
            courant->data = temp;
            p = p->suiv;
        }
        courant = suivantCourant;
    }
}



void trier_collectes(ListeCollecte *l, int critere, int ordre)
{
    if (l == NULL || l->debut == NULL || l->debut->suiv == NULL) return;

    ElementCollecte *courant = l->debut->suiv;
    while (courant != NULL) {
        ElementCollecte *suivantCourant = courant->suiv;

        ElementCollecte *p = l->debut;
        while (p != courant) {
            int r = 0;
            switch (critere) {
                case COLL_ID:
                    r = p->data.id_collecte - courant->data.id_collecte;
                    break;
                case COLL_DATE: {
                    
                    int j1, m1, a1, h1, n1, j2, m2, a2, h2, n2;
                    long long k1, k2;
                    sscanf(p->data.date_hr_collecte, "%d/%d/%d %d:%d",
                           &j1, &m1, &a1, &h1, &n1);
                    sscanf(courant->data.date_hr_collecte, "%d/%d/%d %d:%d",
                           &j2, &m2, &a2, &h2, &n2);
                    k1 = (long long)a1 * 100000000LL + m1 * 1000000LL
                       + j1 * 10000LL + h1 * 100LL + n1;
                    k2 = (long long)a2 * 100000000LL + m2 * 1000000LL
                       + j2 * 10000LL + h2 * 100LL + n2;
                    r = (k1 > k2) - (k1 < k2);
                    break;
                }
                case COLL_VOLUME:
                    r = (p->data.volume_collecte > courant->data.volume_collecte)
                      - (p->data.volume_collecte < courant->data.volume_collecte);
                    break;
                case COLL_CONT:
                    r = p->data.id_cont - courant->data.id_cont;
                    break;
                case COLL_CAM:
                    r = p->data.id_cam - courant->data.id_cam;
                    break;
            }
            if (ordre == TRI_DESC) r = -r;
            if (r > 0) break;
            p = p->suiv;
        }
        while (p != courant) {
            Collecte temp = p->data;
            p->data = courant->data;
            courant->data = temp;
            p = p->suiv;
        }
        courant = suivantCourant;
    }
}



void trier_conteneurs_taux(ListeConteneur *l)
{
    trier_conteneurs(l, CONT_TAUX, TRI_DESC);   
}

void trier_collectes_date(ListeCollecte *l)
{
    trier_collectes(l, COLL_DATE, TRI_ASC);     
}

