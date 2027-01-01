#include <stdio.h>
#include <stdlib.h>
#include "FUNCTION.h"
void stats_par_camion(ListeCamion *lcam,ListeCollecte *lcoll){   
    float volume_global =0.0f;
    int rotations_globales=0;
    printf("\n===== STATISTIQUES PAR CAMION =====\n");
    if (lcam ==NULL || lcam->debut ==NULL) {
        printf("Aucun camion enregistre.\n");
        return;}
    const char *ligne = "+--------+----------------+--------+------------+-----------+-----------+------------+----------+\n";
    printf("%s", ligne);
    printf(C_NUM "| %-6s | %-14s | %-6s | %-10s | %-9s | %-9s | %-10s | %-8s |\n" C_RESET,  //%-Xs the '-' aligns the words on the left
           "Camion","Matricule","Zone","Collecte","Collectes","Rotations","Charge","Taux");
    printf("%s", ligne);
    for (ElementCamion *ec = lcam->debut; ec != NULL; ec =ec->suiv) {
        Camion *cam =&ec->data;
        float volume_total =0.0f;
        float charge_sim   =0.0f;
        int nb_collectes =0;
        int nb_rotations =0;
        if (lcoll !=NULL) {
            for (ElementCollecte *ecol = lcoll->debut; ecol !=NULL; ecol=ecol->suiv) {
                if (ecol->data.id_cam != cam->id_cam)
                    continue;
                float v = ecol->data.volume_collecte;
                volume_total += v;
                nb_collectes++;
                if (charge_sim > 0.0f && charge_sim + v>cam->max_occup_cam){
                    nb_rotations++;
                    charge_sim = 0.0f;}
                charge_sim +=v;}}
        float taux = (cam->max_occup_cam > 0)?(cam->val_occup_cam / cam->max_occup_cam) * 100.0f: 0.0f;
        printf("| %-6d | %-14.14s | %-6d | %10.2f | %9d | %9d | %10.2f | %7.1f%% |\n",
               cam->id_cam, cam->matricule, cam->id_zone, volume_total,
               nb_collectes, nb_rotations, cam->val_occup_cam, taux);
        volume_global +=volume_total;
        rotations_globales +=nb_rotations;
    }
    printf("%s", ligne);
    printf("Total : volume collecte = %.2f | rotations = %d\n",volume_global,rotations_globales);
}
