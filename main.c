#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include<float.h>
typedef struct Note {
    float NoteMod;
    char NomMod[50];
    struct Note *suivantNote;
}Note;
typedef struct Etudiant{
    int idEt;
    char nomEt[50];
    char prenomEt[50];
    int ageEt;
    Note* notes;
    float moyenneEt;
    struct Etudiant* suivantEt;
}Etudiant;
typedef struct ListeEt{
    Etudiant* tete;
    Etudiant* queue;
    int nombreEtudiants;
}ListeEt;
Etudiant* creerEtudiant(){
    Etudiant* ElementEt;
    ElementEt=(Etudiant*)malloc(sizeof(Etudiant));
    ElementEt->ageEt=0;
    ElementEt->idEt=0;
    strcpy(ElementEt->nomEt, "");
    strcpy(ElementEt->prenomEt, "");
    ElementEt->suivantEt=NULL;
    ElementEt->notes=NULL;
    ElementEt->moyenneEt=0;
    return(ElementEt);
}
ListeEt* creerListeEtudiant(){
    ListeEt* listeEt;
    listeEt=(ListeEt*)malloc(sizeof(ListeEt));
    listeEt->tete=NULL;
    listeEt->queue=NULL;
    listeEt->nombreEtudiants=0;
    return(listeEt);
}
void ajouterEtudiant(ListeEt* listeEt) {
    Etudiant* etudiantAjoute=creerEtudiant();
    if (listeEt==NULL || etudiantAjoute==NULL) {
        exit(EXIT_FAILURE);
    }
    printf("Veuillez entrer ces informations de l\'etudiant a ajouter\n");
    printf("L\'identifiant :");
    while (scanf("%d",&etudiantAjoute->idEt)!= 1) {
        printf("Erreur : veuillez entrer un identifiant valide (Entier). Essayez encore : ");
        while (getchar() != '\n');
    }
    getchar();
    printf("Le nom :");
    scanf("%[^\n]",etudiantAjoute->nomEt);
    getchar();
    printf("Le prenom :");
    scanf("%[^\n]",etudiantAjoute->prenomEt);
    printf("L\'age :");
    while (scanf("%d",&etudiantAjoute->ageEt)!=1){
        printf("Erreur : veuillez entrer un age valide (Entier). Essayez encore : ");
        while (getchar() != '\n');
        }
    if (listeEt->tete==NULL) {
        listeEt->tete=etudiantAjoute;
        listeEt->queue=etudiantAjoute;
    }else {
        listeEt->queue->suivantEt=etudiantAjoute;
        listeEt->queue=etudiantAjoute;
    }
    listeEt->nombreEtudiants++;
    printf("\nEtudiant ajoute avec succes !\n");
}
void sauvegarderEtudiants(ListeEt* liste, const char* nomFichier) {
    if (liste == NULL) {
        printf("Erreur d\'allocation memoire\n");
        exit(EXIT_FAILURE);
    }
    FILE* fichier = fopen(nomFichier, "a");
    if (fichier == NULL) {
        printf("Erreur : Impossible d\'ouvrir le fichier %s en mode ecriture.\n",nomFichier);
        return;
    }
    Etudiant* etudiant = liste->tete;
    while (etudiant != NULL) {
        fprintf(fichier,"L\'identifiant : %d\nLe nom : %s\nLe prenom : %s\nL\'age : %d ans\n", etudiant->idEt, etudiant->nomEt, etudiant->prenomEt, etudiant->ageEt);
        Note* note = etudiant->notes;
        while (note != NULL) {
            fprintf(fichier, "Le nom de module : %s->%.2f\n", note->NomMod, note->NoteMod);
            note = note->suivantNote;
        }
        fprintf(fichier, "END\n");
        etudiant = etudiant->suivantEt;
    }
    fclose(fichier);
}
void chargerEtudiants(ListeEt* liste, const char* nomFichier) {
    if (liste == NULL) {
        printf("Erreur d\'allocation memoire\n");
        exit(EXIT_FAILURE);
    }
    FILE* fichier = fopen(nomFichier, "r");
    if (fichier == NULL) {
        printf("Erreur : Impossible d\'ouvrir le fichier %s en mode lecture.\n", nomFichier);
        return;
    }

    while (!feof(fichier)) {
        Etudiant* nouvelEtudiant = creerEtudiant();
        if (fscanf(fichier, "L\'identifiant : %d\n Le nom : %[^\n]\nLe prenom : %[^\n]\n L\'age : %d ans\n", &nouvelEtudiant->idEt,nouvelEtudiant->nomEt,nouvelEtudiant->prenomEt,&nouvelEtudiant->ageEt) != 4) {
            free(nouvelEtudiant);
            break;
        }
        nouvelEtudiant->notes = NULL ;
        Note* derniereNote = NULL;
        while (1) {
            char ligne[100];
            if (fgets(ligne, sizeof(ligne), fichier)==NULL) {
                break;
            }
            if (strcasecmp(ligne, "END\n") == 0) {
                break;
            }
            Note* nouvelleNote = (Note*)malloc(sizeof(Note));
            if ((sscanf(ligne, "Le nom de module : %[^-]->%f\n", nouvelleNote->NomMod, &nouvelleNote->NoteMod))) {
                nouvelleNote->suivantNote = NULL;
                if (derniereNote == NULL) {
                    nouvelEtudiant->notes = nouvelleNote;
                    derniereNote = nouvelleNote;
                } else {
                    derniereNote->suivantNote= nouvelleNote;
                    derniereNote = nouvelleNote;
                }
            } else {
                free(nouvelleNote);
            }
        }
        if (liste->tete == NULL) {
            liste->tete = nouvelEtudiant;
            liste->queue = nouvelEtudiant;
        } else {
            liste->queue->suivantEt= nouvelEtudiant;
            liste->queue = nouvelEtudiant;
        }
        liste->nombreEtudiants++;
    }
    fclose(fichier);
}
void ModifierEtudiant(ListeEt* Liste, const char* nomFichier) {
    if (Liste == NULL) {
        printf("Erreur : La liste n\'existe pas.\n");
        return;
    }
    if (Liste->tete == NULL) {
        printf("La liste est vide.\n");
        return;
    }
    int id;
    printf("Veuillez saisir l\'identifiant de l\'etudiant a modifier :");
    while (scanf("%d", &id)!=1){
        printf("Erreur : veuillez entrer un identifiant valide (Entier). Essayez encore : ");
        while (getchar() != '\n');
    }
    getchar();
    Etudiant* actuel = Liste->tete;
    int trouve = 0;
    while (actuel != NULL) {
        if (actuel->idEt == id) {
            printf("Etudiant trouve : %s %s, Age : %d\n", actuel->nomEt, actuel->prenomEt, actuel->ageEt);
            printf("Veuillez entrer les nouvelles informations :\n");
            printf("Nouveau nom :");
            scanf("%[^\n]", actuel->nomEt);
            getchar();
            printf("Nouveau prenom :");
            scanf("%[^\n]", actuel->prenomEt);
            getchar();
            printf("Nouvel age :");
            while (scanf("%d", &actuel->ageEt)!=1) {
                printf("Erreur : veuillez entrer un age valide (Entier). Essayez encore : ");
                while (getchar() != '\n');
            }
            printf("Informations mises a jour avec succes !\n");
            trouve = 1;
            break;
        }
        actuel = actuel->suivantEt;
    }
    if (!trouve) {
        printf("L\'etudiant avec l\'identifiant %d n\'existe pas !\n", id);
        return;
    }
    FILE* fichier = fopen(nomFichier, "w");
    if (fichier == NULL) {
        printf("Erreur : Impossible d\'ouvrir le fichier %s pour mise a jour.\n", nomFichier);
        return;
    }
    actuel = Liste->tete;
    while (actuel != NULL) {
        fprintf(fichier, "L\'identifiant : %d\nLe nom : %s\nLe prenom : %s\nL\'age : %d ans\n", actuel->idEt, actuel->nomEt, actuel->prenomEt, actuel->ageEt);
        Note* noteActuelle = actuel->notes;
        while (noteActuelle != NULL) {
            fprintf(fichier, "Le nom de module : %s->%.2f\n", noteActuelle->NomMod, noteActuelle->NoteMod);
            noteActuelle = noteActuelle->suivantNote;
        }
        fprintf(fichier, "END\n");
        actuel = actuel->suivantEt;
    }
    fclose(fichier);
}
void SupprimerEtudiant(ListeEt* Liste, const char* nomFichier) {
    if (Liste == NULL) {
        printf("Erreur : La liste n\'existe pas.\n");
        return;
    }
    if (Liste->tete == NULL) {
        printf("La liste est vide.\n");
        return;
    }
    int id;
    printf("Veuillez entrer l\'identifiant de l\'etudiant a supprimer :");
    while (scanf("%d", &id)!=1) {
        printf("Erreur : veuillez entrer un identifiant valide (Entier). Essayez encore :");
        while (getchar() != '\n');
    }
    Etudiant* actuel = Liste->tete;
    Etudiant* precedent = NULL;
    while (actuel != NULL) {
        if (actuel->idEt == id) {
            if (precedent == NULL) {
                Liste->tete = actuel->suivantEt;
            } else {
                precedent->suivantEt = actuel->suivantEt;
            }
            if (actuel == Liste->queue) {
                Liste->queue = precedent;
            }
            Note* noteActuelle = actuel->notes;
            while (noteActuelle != NULL) {
                Note* noteSuivante = noteActuelle->suivantNote;
                free(noteActuelle);
                noteActuelle = noteSuivante;
            }
            free(actuel);
            Liste->nombreEtudiants--;
            printf("L\'etudiant avec l\'identifiant %d a ete supprime avec succes.\n", id);
            FILE* fichier = fopen(nomFichier, "w");
            if (fichier == NULL) {
                printf("Erreur : Impossible d\'ouvrir le fichier %s pour mise a jour.\n", nomFichier);
                return;
            }
            Etudiant* etudiantActuel = Liste->tete;
            while (etudiantActuel != NULL) {
                fprintf(fichier, "L\'identifiant : %d\nLe nom : %s\nLe prenom : %s\nL\'age : %d ans\n", etudiantActuel->idEt, etudiantActuel->nomEt, etudiantActuel->prenomEt, etudiantActuel->ageEt);
                Note* note = etudiantActuel->notes;
                while (note != NULL) {
                    fprintf(fichier, "Le nom de module : %s->%.2f\n", note->NomMod, note->NoteMod);
                    note = note->suivantNote;
                }
                fprintf(fichier, "END\n");
                etudiantActuel = etudiantActuel->suivantEt;
            }
            fclose(fichier);
            return;
        }
        precedent = actuel;
        actuel = actuel->suivantEt;
    }
    printf("L\'etudiant avec l\'identifiant %d n\'existe pas dans la liste.\n", id);
}
void AjouterNote(ListeEt* Liste, const char* nomFichier) {
    if (Liste == NULL) {
        printf("Erreur : La liste n\'existe pas.\n");
        return;
    }
    if (Liste->tete == NULL) {
        printf("La liste est vide.\n");
        return;
    }
    int id;
    printf("Veuillez entrer l\'identifiant de l\'etudiant a ajouter la note :");
    while (scanf("%d", &id)!=1) {
        printf("Erreur : veuillez entrer un identifiant valide (Entier). Essayez encore :");
        while (getchar() != '\n');
    }
    getchar();
    Etudiant* etudiant = Liste->tete;
    while (etudiant != NULL) {
        if (etudiant->idEt == id) {
            printf("Etudiant trouve : %s %s\n", etudiant->nomEt, etudiant->prenomEt);
            Note* nouvelleNote = (Note*)malloc(sizeof(Note));
            if (nouvelleNote == NULL) {
                printf("Erreur d\'allocation memoire.\n");
                return;
            }
            printf("Veuillez saisir le nom du module :");
            scanf("%[^\n]", nouvelleNote->NomMod);
            getchar();
            printf("Veuillez saisir la note du module (entre 0 et 20) :");
            while (scanf("%f", &nouvelleNote->NoteMod)!=1) {
                    printf("Erreur : veuillez entrer une note valide (Reel). Essayez encore :");
                    while (getchar() != '\n');
            }
            if (nouvelleNote->NoteMod < 0 || nouvelleNote->NoteMod > 20) {
                printf("Erreur : La note doit etre comprise entre 0 et 20.\n");
                free(nouvelleNote);
                return;
            }
            nouvelleNote->suivantNote = etudiant->notes;
            etudiant->notes = nouvelleNote;
            printf("Note ajoutee avec succes au module '%s' avec une note de %.2f \n",
                   nouvelleNote->NomMod, nouvelleNote->NoteMod);
            Note* note = etudiant->notes;
            FILE* fichier = fopen(nomFichier, "w");
            if (fichier == NULL) {
                printf("Erreur : Impossible d\'ouvrir le fichier %s en mode ecriture.\n", nomFichier);
                return;
            }
            Etudiant* etudiantActuel = Liste->tete;
            while (etudiantActuel != NULL) {
                fprintf(fichier, "L\'identifiant : %d\nLe nom : %s\nLe prenom : %s\nL\'age : %d ans\n", etudiantActuel->idEt,
                        etudiantActuel->nomEt, etudiantActuel->prenomEt, etudiantActuel->ageEt);

                Note* note = etudiantActuel->notes;
                while (note != NULL) {
                    fprintf(fichier, "Le nom de module : %s->%.2f\n", note->NomMod, note->NoteMod);
                    note = note->suivantNote;
                }
                fprintf(fichier, "END\n");
                etudiantActuel = etudiantActuel->suivantEt;
            }
            fclose(fichier);
            return;
        }
        etudiant = etudiant->suivantEt;
    }
    printf("Aucun etudiant avec l\'identifiant %d n\'a ete trouve.\n", id);
}
void ModifierNote(ListeEt* Liste, const char* nomFichier) {
    if (Liste == NULL) {
        printf("Erreur : La liste n\'existe pas.\n");
        return;
    }
    if (Liste->tete == NULL) {
        printf("La liste est vide.\n");
        return;
    }
    int id;
    printf("Veuillez entrer l\'identifiant de l\'etudiant a modifier la note :");
    while (scanf("%d", &id)!=1) {
        printf("Erreur : veuillez entrer un identifiant valide (entier). Essayez encore : ");
        while (getchar() != '\n');
    }
    getchar();
    Etudiant* etudiant = Liste->tete;
    while (etudiant != NULL) {
        if (etudiant->idEt == id) {
            printf("Etudiant trouve : %s %s\n", etudiant->nomEt, etudiant->prenomEt);
            if (etudiant->notes == NULL) {
                printf("Aucune note disponible pour cet etudiant.\n");
                return;
            }
            char nomModule[50];
            printf("Veuillez entrer le nom du module :");
            scanf("%[^\n]", nomModule);
            Note* noteActuelle = etudiant->notes;
            while (noteActuelle != NULL) {
                if (strcmp(noteActuelle->NomMod, nomModule) == 0) {
                    printf("Note actuelle pour le module %s : %.2f\n", noteActuelle->NomMod, noteActuelle->NoteMod);
                    printf("Entrez la nouvelle note (entre 0 et 20) : ");
                    float nouvelleNote;
                    while (scanf("%f", &nouvelleNote)!=1) {
                        printf("Erreur : veuillez entrer une note valide (Reel). Essayez encore : ");
                        while (getchar() != '\n');
                    }
                    if (nouvelleNote < 0 || nouvelleNote > 20) {
                        printf("Erreur : La note doit etre comprise entre 0 et 20.\n");
                        return;
                    }
                    noteActuelle->NoteMod = nouvelleNote;
                    printf("La note a ete modifiee avec succes !\n");
                    FILE* fichier = fopen(nomFichier, "w");
                    if (fichier == NULL) {
                        printf("Erreur : Impossible d\'ouvrir le fichier %s en mode ecriture.\n", nomFichier);
                        return;
                    }
                    Etudiant* etudiantActuel = Liste->tete;
                    while (etudiantActuel != NULL) {
                        fprintf(fichier, "L'identifiant : %d\nLe nom : %s\nLe prenom : %s\nL'age : %d ans\n",
                                etudiantActuel->idEt, etudiantActuel->nomEt, etudiantActuel->prenomEt, etudiantActuel->ageEt);
                        Note* note = etudiantActuel->notes;
                        while (note != NULL) {
                            fprintf(fichier, "Le nom de module : %s->%.2f\n", note->NomMod, note->NoteMod);
                            note = note->suivantNote;
                        }
                        fprintf(fichier, "END\n");
                        etudiantActuel = etudiantActuel->suivantEt;
                    }
                    fclose(fichier);
                    return;
                }
                noteActuelle = noteActuelle->suivantNote;
            }
            printf("Module non trouve pour cet etudiant.\n");
            return;
        }
        etudiant = etudiant->suivantEt;
    }
    printf("Aucun etudiant avec l\'identifiant %d n\'a ete trouve.\n", id);
}
void SupprimerNote(ListeEt* Liste, const char* nomFichier) {
    if (Liste == NULL) {
        printf("Erreur : La liste n\'existe pas.\n");
        return;
    }
    if (Liste->tete == NULL) {
        printf("La liste est vide.\n");
        return;
    }
    int id;
    printf("Veuillez entrer l\'identifiant de l\'etudiant a supprimer la note: ");
    while (scanf("%d", &id)!=1) {
        printf("Erreur : veuillez entrer un identifiant valide (Entier). Essayez encore : ");
        while (getchar() != '\n');
    }
    getchar();
    Etudiant* etudiant = Liste->tete;
    while (etudiant != NULL) {
        if (etudiant->idEt == id) {
            printf("Etudiant trouve : %s %s\n", etudiant->nomEt, etudiant->prenomEt);
            if (etudiant->notes == NULL) {
                printf("Aucune note a supprimer pour cet etudiant.\n");
                return;
            }
            char nomModule[50];
            printf("Veuillez entrer le nom du module a supprimer : ");
            scanf("%[^\n]", nomModule);
            Note* actuel = etudiant->notes;
            Note* precedent = NULL;
            while (actuel != NULL) {
                if (strcmp(actuel->NomMod, nomModule) == 0) {
                    if (precedent == NULL) {
                        etudiant->notes = actuel->suivantNote;
                    } else {
                        precedent->suivantNote = actuel->suivantNote;
                    }
                    free(actuel);
                    printf("La note pour le module '%s' a ete supprimee avec succes.\n", nomModule);
                    FILE* fichier = fopen(nomFichier, "w");
                    if (fichier == NULL) {
                        printf("Erreur : Impossible d\'ouvrir le fichier %s en mode ecriture.\n", nomFichier);
                        return;
                    }
                    Etudiant* etudiantActuel = Liste->tete;
                    while (etudiantActuel != NULL) {
                        fprintf(fichier, "L\'identifiant : %d\nLe nom : %s\nLe prenom : %s\nL\'age : %d ans\n",
                                etudiantActuel->idEt, etudiantActuel->nomEt, etudiantActuel->prenomEt, etudiantActuel->ageEt);
                        Note* note = etudiantActuel->notes;
                        while (note != NULL) {
                            fprintf(fichier, "Le nom de module : %s->%.2f\n", note->NomMod, note->NoteMod);
                            note = note->suivantNote;
                        }
                        fprintf(fichier, "END\n");
                        etudiantActuel = etudiantActuel->suivantEt;
                    }
                    fclose(fichier);
                    return;
                }
                precedent = actuel;
                actuel = actuel->suivantNote;
            }
            printf("Module '%s' introuvable pour cet etudiant.\n", nomModule);
            return;
        }
        etudiant = etudiant->suivantEt;
    }
    printf("Aucun etudiant avec l\'identifiant %d n\'a ete trouve.\n", id);
}
Etudiant* rechercheParId(ListeEt* listeEt) {
    int idRecherche;
    if (listeEt==NULL) {
        printf("Erreur d\'allocation memoire\n");
        exit(EXIT_FAILURE);
    }
    if (listeEt->tete==NULL) {
        printf("La liste est vide !");
        return NULL;
    }
    printf("Veuillez entrer l\'identifiant de l\'etudiant a rechercher :");
    while (scanf("%d",&idRecherche)!=1) {
        printf("Erreur : veuillez entrer un identifiant valide (Entier). Essayez encore : ");
        while (getchar() != '\n');
    }
    Etudiant* actuel=listeEt->tete;
    while (actuel!=NULL) {
        if (actuel->idEt==idRecherche) {
            printf("Etudiant trouve :%s %s",actuel->nomEt,actuel->prenomEt);
            return actuel;
        }
        actuel=actuel->suivantEt;
    }
    return NULL;
}
Etudiant* rechercheParNom(ListeEt* listeEt) {
    char nomRecherche[50];
    if (listeEt==NULL) {
        printf("Erreur d\'allocation memoire\n");
        exit(EXIT_FAILURE);
    }
    if (listeEt->tete==NULL) {
        printf("La liste est vide !");
        return NULL;
    }
    printf("Veuillez entrer le nom de l\'etudiant a rechercher :");
    scanf("%[^\n]",&nomRecherche);
    Etudiant* actuel=listeEt->tete;
    while (actuel!=NULL) {
        if (strcmp(actuel->nomEt,nomRecherche)==0) {
            printf("Etudiant trouve :%s %s",actuel->nomEt,actuel->prenomEt);
            return actuel;
        }
        actuel=actuel->suivantEt;
    }
    return NULL;
}
Etudiant* rechercheParAge(ListeEt* listeEt) {
    int ageRecherche;
    if (listeEt==NULL) {
        printf("Erreur d\'allocation memoire\n");
        exit(EXIT_FAILURE);
    }
    if (listeEt->tete==NULL) {
        printf("La liste est vide !");
        return NULL;
    }
    printf("Veuillez entrer l\'age de l\'etudiant a rechercher :");
    while (scanf("%d",&ageRecherche)!=1) {
        printf("Erreur : veuillez entrer un age valide (Entier). Essayez encore : ");
        while (getchar() != '\n');
    }
    Etudiant* actuel=listeEt->tete;
    while (actuel!=NULL) {
        if (actuel->ageEt==ageRecherche) {
            printf("Etudiant trouve :%s %s",actuel->nomEt,actuel->prenomEt);
            return actuel;
        }
        actuel=actuel->suivantEt;
    }
    return NULL;
}
void afficherInformationsEtudiant(ListeEt* liste) {
    int choix;
    int trouve = 0;
    Etudiant* etudiantTrouve = NULL;
    if (liste == NULL) {
        printf("Erreur d\'allocation memoire\n");
        exit(EXIT_FAILURE);
    }
    if (liste->tete == NULL) {
        printf("La liste est vide !\n");
        return;
    }
    printf("Veuillez choisir un critere de recherche:\n");
    printf("1. Rechercher par ID\n");
    printf("2. Rechercher par Nom\n");
    printf("3. Rechercher par Age\n");
    printf("Votre choix : ");
    scanf("%d", &choix);
    switch (choix) {
        case 1:
            etudiantTrouve = rechercheParId(liste);
            if (etudiantTrouve != NULL) {
                trouve = 1;
                printf("\nInformations de l\'etudiant trouve :\n");
                printf("ID : %d\n", etudiantTrouve->idEt);
                printf("Nom : %s\n", etudiantTrouve->nomEt);
                printf("Prenom : %s\n", etudiantTrouve->prenomEt);
                printf("Age : %d ans\n", etudiantTrouve->ageEt);
                printf("Notes de l\'etudiant :\n");
                Note* noteActuelle = etudiantTrouve->notes;
                while (noteActuelle != NULL) {
                    printf("Module : %s -> Note : %.2f\n", noteActuelle->NomMod, noteActuelle->NoteMod);
                    noteActuelle = noteActuelle->suivantNote;
                }
            }
            break;
        case 2:
            {
                char nomRecherche[50];
                getchar();
                printf("Veuillez entrer le nom de l\'etudiant a rechercher :");
                scanf("%[^\n]", nomRecherche);
                Etudiant* actuel = liste->tete;
                while (actuel != NULL) {
                    if (strcmp(actuel->nomEt, nomRecherche) == 0) {
                        if (!trouve) {
                            printf("\nEtudiants trouves avec le nom '%s' :\n", nomRecherche);
                        }
                        printf("ID : %d\n", actuel->idEt);
                        printf("Nom : %s\n", actuel->nomEt);
                        printf("Prenom : %s\n", actuel->prenomEt);
                        printf("Age : %d ans\n", actuel->ageEt);
                        Note* noteActuelle = actuel->notes;
                        while (noteActuelle != NULL) {
                            printf("Module : %s -> Note : %.2f\n", noteActuelle->NomMod, noteActuelle->NoteMod);
                            noteActuelle = noteActuelle->suivantNote;
                        }
                        trouve = 1;
                        printf("                                               ***\n");
                    }
                    actuel = actuel->suivantEt;
                }
            }
            break;
        case 3:
            {
                int ageRecherche;
                printf("Veuillez entrer l\'age de l\'etudiant a rechercher :");
                scanf("%d", &ageRecherche);
                Etudiant* actuel = liste->tete;
                while (actuel != NULL) {
                    if (actuel->ageEt == ageRecherche) {
                        if (!trouve) {
                            printf("\nEtudiants trouves avec l\'age '%d' :\n", ageRecherche);
                        }
                        printf("ID : %d\n", actuel->idEt);
                        printf("Nom : %s\n", actuel->nomEt);
                        printf("Prenom : %s\n", actuel->prenomEt);
                        printf("Age : %d ans\n", actuel->ageEt);
                        Note* noteActuelle = actuel->notes;
                        while (noteActuelle != NULL) {
                            printf("Module : %s -> Note : %.2f\n", noteActuelle->NomMod, noteActuelle->NoteMod);
                            noteActuelle = noteActuelle->suivantNote;
                        }
                        trouve = 1;
                        printf("                                              ***\n");
                    }
                    actuel = actuel->suivantEt;
                }
            }
            break;
        default:
            printf("Choix invalide !\n");
            return;
    }
    if (!trouve) {
        printf("Aucun etudiant trouve avec ce critere.\n");
    }
}
void calculerMoyenneEtSauvegarder(ListeEt* listeEtudiants, const char* nomFichier) {
    if (listeEtudiants == NULL || listeEtudiants->tete == NULL) {
        printf("La liste des etudiants est vide ou n\'existe pas.\n");
        return;
    }
    FILE* fichier = fopen(nomFichier, "w");
    if (fichier == NULL) {
        perror("Erreur d\'ouverture du fichier");
        return;
    }
    Etudiant* etudiant = listeEtudiants->tete;
    while (etudiant != NULL) {
        Note* noteActuelle = etudiant->notes;
        float sommeNotes = 0;
        int nombreNotes = 0;
        fprintf(fichier,"L\'identifiant : %d\nLe nom : %s\nLe prenom : %s\nL\'age : %d ans\n", etudiant->idEt, etudiant->nomEt, etudiant->prenomEt, etudiant->ageEt);
        while (noteActuelle != NULL) {
            fprintf(fichier, "Le nom de module : %s->%.2f\n", noteActuelle->NomMod, noteActuelle->NoteMod);
            sommeNotes += noteActuelle->NoteMod;
            nombreNotes++;
            noteActuelle = noteActuelle->suivantNote;
        }
        if (nombreNotes > 0) {
            etudiant->moyenneEt = sommeNotes / nombreNotes;
        } else {
            etudiant->moyenneEt = 0;
        }
        fprintf(fichier, "Moyenne : %.2f\n\n", etudiant->moyenneEt);
        fprintf(fichier,"------------------------------------------------------------------------------------------------------------------\n");
        etudiant = etudiant->suivantEt;
    }
    fclose(fichier);
}
void chargerEtudiantsAvecMoyennes(ListeEt* liste, const char* nomFichier) {
    if (liste == NULL) {
        printf("Erreur d\'allocation memoire\n");
        exit(EXIT_FAILURE);
    }
    FILE* fichier = fopen(nomFichier, "r");
    if (fichier == NULL) {
        printf("Erreur : Impossible d\'ouvrir le fichier %s en mode lecture.\n", nomFichier);
        return;
    }
    while (!feof(fichier)) {
        Etudiant* nouvelEtudiant = creerEtudiant();
        if (fscanf(fichier, "L\'identifiant : %d\nLe nom : %[^\n]\nLe prenom : %[^\n]\nL\'age : %d ans\n",
                   &nouvelEtudiant->idEt, nouvelEtudiant->nomEt, nouvelEtudiant->prenomEt, &nouvelEtudiant->ageEt) != 4) {
            free(nouvelEtudiant);
            break;
        }
        nouvelEtudiant->notes = NULL;
        Note* derniereNote = NULL;
        while (1) {
            char ligne[100];
            if (fgets(ligne, sizeof(ligne), fichier) == NULL) {
                break;
            }
            if (strcasecmp(ligne, "END\n") == 0) {
                break;
            }
            Note* nouvelleNote = (Note*)malloc(sizeof(Note));
            if (sscanf(ligne, "Le nom de module : %[^-]->%f\n", nouvelleNote->NomMod, &nouvelleNote->NoteMod)) {
                nouvelleNote->suivantNote = NULL;
                if (derniereNote == NULL) {
                    nouvelEtudiant->notes = nouvelleNote;
                    derniereNote = nouvelleNote;
                } else {
                    derniereNote->suivantNote = nouvelleNote;
                    derniereNote = nouvelleNote;
                }
            } else {
                free(nouvelleNote);
            }
        }
        fscanf(fichier, "La moyenne : %f\n", &nouvelEtudiant->moyenneEt);
        if (liste->tete == NULL) {
            liste->tete = nouvelEtudiant;
            liste->queue = nouvelEtudiant;
        } else {
            liste->queue->suivantEt = nouvelEtudiant;
            liste->queue = nouvelEtudiant;
        }
        liste->nombreEtudiants++;
    }
    fclose(fichier);
}
void genererRapport(ListeEt* liste) {
    if (liste == NULL || liste->tete == NULL) {
        printf("La liste est vide ou n\'existe pas.\n");
        return;
    }
    int idRecherche;
    printf("Veuillez entrer l\identifiant de l\'etudiant a generer le rapport :");
    while (scanf("%d", &idRecherche)!= 1) {
        printf("Erreur : veuillez entrer un identifiant valide (Entier). Essayez encore : ");
        while (getchar() != '\n');
    }
    Etudiant* etudiant = liste->tete;
    while (etudiant != NULL) {
        if (etudiant->idEt == idRecherche) {
            printf("Informations de l\'etudiant :\n");
            printf("Identifiant : %d\n", etudiant->idEt);
            printf("Nom : %s\n", etudiant->nomEt);
            printf("Prenom : %s\n", etudiant->prenomEt);
            printf("Age : %d ans\n", etudiant->ageEt);
            Note* note = etudiant->notes;
            if (note == NULL) {
                printf("Aucune note disponible pour cet etudiant.\n");
            } else {
                printf("Notes :\n");
                while (note != NULL) {
                    printf("Module : %s -> Note : %.2f\n", note->NomMod, note->NoteMod);
                    note = note->suivantNote;
                }
            }
            printf("Moyenne : %.2f\n", etudiant->moyenneEt);
            return;
        }
        etudiant = etudiant->suivantEt;
    }
    printf("Aucun etudiant trouve avec l'identifiant %d.\n", idRecherche);
}
void afficherResumePerformanceAcademique(ListeEt* liste) {
    if (liste == NULL || liste->tete == NULL) {
        printf("La liste des etudiants est vide ou n\'existe pas.\n");
        return;
    }
    /* Calcule moyenne generale et le nbr total des étudiants */
    Etudiant* etudiant = liste->tete;
    while (etudiant != NULL) {
        Note* noteActuelle = etudiant->notes;
        float sommeNotes = 0;
        int nombreNotes = 0;
        while (noteActuelle != NULL) {
            sommeNotes += noteActuelle->NoteMod;
            nombreNotes++;
            noteActuelle = noteActuelle->suivantNote;
        }
        if (nombreNotes > 0) {
            etudiant->moyenneEt = sommeNotes / nombreNotes;
        } else {
            etudiant->moyenneEt = 0;
        }
        etudiant = etudiant->suivantEt;
    }
    int nombreEtudiants = 0;
    float sommeMoyennes = 0;
    int repartition[5] = {0};/* Un tableau pour représenter le nbr des étudiants dans chaque étudiant */
    Etudiant* meilleurEtudiant = NULL;
    Etudiant* moinsBonEtudiant = NULL;
    float meilleurMoyenne =-FLT_MAX ;/* Une constante qui représente la valeur maximale qu'un nombre de type float peut prendre */
    float pireMoyenne = FLT_MAX ;
    Etudiant* actuel = liste->tete;
    /* Les répartitions des performances */
    while (actuel != NULL) {
        nombreEtudiants++;
        sommeMoyennes += actuel->moyenneEt;
        if (actuel->moyenneEt < 9) {
            repartition[0]++;
        } else if (actuel->moyenneEt < 12) {
            repartition[1]++;
        } else if (actuel->moyenneEt < 14) {
            repartition[2]++;
        } else if (actuel->moyenneEt < 16) {
            repartition[3]++;
        } else {
            repartition[4]++;
        }
        /* Trouver le meilleur et le moins bon étudiants */
        if (actuel->moyenneEt > meilleurMoyenne) {
            meilleurMoyenne = actuel->moyenneEt;
            meilleurEtudiant = actuel;
        }
        if (actuel->moyenneEt < pireMoyenne) {
            pireMoyenne = actuel->moyenneEt;
            moinsBonEtudiant = actuel;
        }
        actuel = actuel->suivantEt;
    }
    float moyenneGenerale = (nombreEtudiants > 0) ? (sommeMoyennes / nombreEtudiants) : 0;
    printf("\n********************************************  Resume de la performance academique  *************************************\n");
    printf("                                              Nombre total d\'etudiants : %d\n", nombreEtudiants);
    printf("                                              Moyenne generale de la classe : %.2f\n", moyenneGenerale);
    printf("\n                                              Repartition des performances :\n");
    printf("                                              [0-9[   : %d etudiants\n", repartition[0]);
    printf("                                              [9-12[  : %d etudiants\n", repartition[1]);
    printf("                                              [12-14[ : %d etudiants\n", repartition[2]);
    printf("                                              [14-16[ : %d etudiants\n", repartition[3]);
    printf("                                              [16-20] : %d etudiants\n", repartition[4]);
    if (meilleurEtudiant != NULL) {
        printf("\n                                              Meilleur etudiant :\n");
        printf("                                              ID : %d\n", meilleurEtudiant->idEt);
        printf("                                              Nom : %s\n", meilleurEtudiant->nomEt);
        printf("                                              Prenom : %s\n", meilleurEtudiant->prenomEt);
        printf("                                              Moyenne : %.2f\n", meilleurEtudiant->moyenneEt);
    }
    if (moinsBonEtudiant != NULL) {
        printf("\n                                              Moins bon etudiant :\n");
        printf("                                              ID : %d\n", moinsBonEtudiant->idEt);
        printf("                                              Nom : %s\n", moinsBonEtudiant->nomEt);
        printf("                                              Prenom : %s\n", moinsBonEtudiant->prenomEt);
        printf("                                              Moyenne : %.2f\n", moinsBonEtudiant->moyenneEt);
    }
}
void afficherMenue() {
    printf("\n---------------------------------------------------- MENU DES CHOIX ----------------------------------------------------\n");
printf("\n");
    printf("                                              1-Ajouter un etudiant\n");
    printf("                                              2-Modifier un etudiant\n");
    printf("                                              3-Supprimer un etudiant\n");
    printf("                                              4-Ajouter une note\n");
    printf("                                              5-Modifier une note\n");
    printf("                                              6-Supprimer une note\n");
    printf("                                              7-Afficher etudiant\n");
    printf("                                              8-Generer un rapport academique\n");
    printf("                                              9-Afficher un resume de la performance academique\n");
    printf("\n");
    printf("------------------------------------------------------------------------------------------------------------------------");
}
int main()
{
    Etudiant* Etcreer=creerEtudiant();
    ListeEt* liste=creerListeEtudiant();
    Etudiant etudiant;
    int choix;
    afficherMenue();
    do{
        printf("\n                                              Veuillez saisir votre choix :");
        scanf("%d",&choix);
        switch(choix){
            case 1:ajouterEtudiant(liste);
                   sauvegarderEtudiants(liste,"ListeEt.txt");
            break;
            case 2:chargerEtudiants(liste,"ListeEt.txt");
                   ModifierEtudiant(liste,"ListeEt.txt");
            break;
            case 3:chargerEtudiants(liste,"ListeEt.txt");
                   SupprimerEtudiant(liste,"ListeEt.txt");
            break;
            case 4:chargerEtudiants(liste,"ListeEt.txt");
                   AjouterNote(liste,"ListeEt.txt");
            break;
            case 5:chargerEtudiants(liste,"ListeEt.txt");
                   ModifierNote(liste,"ListeEt.txt");
            break;
            case 6:chargerEtudiants(liste,"ListeEt.txt");
                  SupprimerNote(liste,"ListeEt.txt");
            break;
            case 7:chargerEtudiants(liste,"ListeEt.txt");
                   afficherInformationsEtudiant(liste);
            break;
            case 8:chargerEtudiants(liste,"ListeEt.txt");
                   calculerMoyenneEtSauvegarder(liste,"Rapport.txt");
                   chargerEtudiantsAvecMoyennes(liste,"Rapport.txt");
                   genererRapport(liste);
            break;
            case 9:chargerEtudiants(liste,"ListeEt.txt");
                   afficherResumePerformanceAcademique(liste);
            break;
            default :printf("Votre choix n\'est pas valide\n");
        }
    }while(choix<1 || choix>9);
    return 0;
}