#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "FUNCTION.h"

int ajouter_collecte(ListeCollecte *l, Collecte c){
    ElementCollecte *dernier = NULL;
    for (ElementCollecte *p = l->debut; p != NULL; p = p->suiv) {
        if (p->data.id_collecte == c.id_collecte) return 0;
        dernier = p;
    }
    ElementCollecte *n = malloc(sizeof(ElementCollecte));
    if (n == NULL) return 0;
    n->data = c;
    n->suiv = NULL;
    if (dernier == NULL) l->debut = n;
    else dernier->suiv = n;
    return 1;
}

Collecte format(Conteneur a,Camion b,float z)
{
    Collecte x;
    x.id_cont=a.id_cont;
    x.id_cam=b.id_cam;
    printf("ID:");
    scanf("%d",&x.id_collecte);
    date(x.date_hr_collecte, sizeof x.date_hr_collecte);
    x.volume_collecte=z;
    return x;
}
struct tm maintenant(void) {
    time_t secondes;
    time(&secondes);
    return *localtime(&secondes);
}
void date(char *d, size_t s)
{
    struct tm t = maintenant();
    snprintf(d, s, "%02d/%02d/%d %02d:%02d:%02d",
             t.tm_mday, t.tm_mon + 1, t.tm_year + 1900,
             t.tm_hour, t.tm_min, t.tm_sec);
}
