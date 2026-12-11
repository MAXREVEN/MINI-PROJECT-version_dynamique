#include <stdio.h>
#include <stdlib.h>
#include "FUNCTION.h"



void stats_par_camion(ListeCamion *lcam, ListeCollecte *lcoll)
{
    float volume_global = 0.0f;
    int   rotations_globales = 0;

    printf("\n===== STATISTIQUES PAR CAMION =====\n");

    if (lcam == NULL || lcam->debut == NULL) {
        printf("Aucun camion enregistre.\n");
        return;
    }


    for (ElementCamion *ec = lcam->debut; ec != NULL; ec = ec->suiv) {
        Camion *cam = &ec->data;
        float volume_total = 0.0f;
        float charge_sim   = 0.0f;   
        int   nb_collectes = 0;
        int   nb_rotations = 0;

        if (lcoll != NULL) {
            for (ElementCollecte *ecol = lcoll->debut; ecol != NULL; ecol = ecol->suiv) {
                if (ecol->data.id_cam != cam->id_cam)
                    continue;

                float v = ecol->data.volume_collecte;
                volume_total += v;
                nb_collectes++;

                /* Le camion ne rentre plus : passage a la decharge centrale */
                if (charge_sim > 0.0f && charge_sim + v > cam->max_occup_cam) {
                    nb_rotations++;
                    charge_sim = 0.0f;
                }
                charge_sim += v;
            }
        }

        float taux = (cam->max_occup_cam > 0)
                     ? (cam->val_occup_cam / cam->max_occup_cam) * 100.0f
                     : 0.0f;

        printf("%-5d %-14s %-6d %-12.2f %-10d %-10d %-14.2f %-7.1f%%\n",
               cam->id_cam, cam->matricule, cam->id_zone,
               volume_total, nb_collectes, nb_rotations,
               cam->val_occup_cam, taux);

        volume_global     += volume_total;
        rotations_globales += nb_rotations;
    }

    printf("Total : volume collecte = %.2f | rotations = %d\n",
           volume_global, rotations_globales);
}
