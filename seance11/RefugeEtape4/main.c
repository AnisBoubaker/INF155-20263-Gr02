#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "animal.h"
#include "refuge.h"


int main(void) {

    // Animal* a1 = animal_creer(1, "Max");
    // strcpy(a1->espece, "Chien");
    // a1->date_naiss.jour = 20;
    // a1->date_naiss.mois = 7;
    // a1->date_naiss.annee = 2022;
    // a1->poids = 25;
    // a1->est_disponible = 1;
    //
    // Animal* a2 = animal_creer(15, "Minou");
    // strcpy(a2->espece, "Chat");
    // a2->date_naiss.jour = 12;
    // a2->date_naiss.mois = 5;
    // a2->date_naiss.annee = 2025;
    // a2->poids = 2.5;
    // a2->est_disponible = 1;

    //animal_afficher(a1);

    //Refuge *mon_refuge = refuge_creer(1);
    // refuge_ajouter(mon_refuge, a1);
    // refuge_ajouter(mon_refuge, a2);

    Refuge* mon_refuge = refuge_ouvrir("../mon_refuge.txt");
    refuge_afficher(mon_refuge);
    // On ajoute, supprime des animaux...
    refuge_sauvegarder(mon_refuge, "../mon_refuge.txt");

    //animal_liberer(a1);

    return 0;
}
