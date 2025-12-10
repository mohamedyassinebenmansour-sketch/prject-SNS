/*projet c :mohamed yassine ben mansour/anas saidi/ jasser abdelmoumen*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>



typedef struct Message {
    char texte[256];
    time_t timestamp;
    int id_auteur;
    struct Message *suivant;
} Message;

typedef struct PileMessages {
    Message *sommet;
    int nb_messages;
} PileMessages;


typedef struct NoeudListe {
    int id_utilisateur;
    struct NoeudListe *suivant;
} NoeudListe;

typedef struct Liste {
    NoeudListe *tete;
    int taille;
} Liste;


typedef struct Utilisateur {
    int id;
    char nom[50];
    struct Liste *amis;
    struct Liste *abonnements;
    struct PileMessages *messages;
    struct Utilisateur *gauche;
    struct Utilisateur *droite;
} Utilisateur;


Liste* creer_liste();
void ajouter_liste(Liste *liste, int id);
int est_ami(Liste *amis, int id);
void liberer_liste(Liste *liste);


PileMessages* creer_pile();
void publier_message(PileMessages *pile, int id_auteur, char texte[]);
void afficher_messages(PileMessages *pile, char *nom);
void afficher_timeline(Utilisateur *utilisateur, Utilisateur *racine_abr);
void liberer_pile(PileMessages *pile);


Utilisateur* creer_utilisateur(int id, char nom[]);
Utilisateur* inserer_abr(Utilisateur *racine, Utilisateur *nouveau);
Utilisateur* rechercher_utilisateur(Utilisateur *racine, int id);
void liberer_abr(Utilisateur *racine);


void sauvegarder_utilisateurs(Utilisateur *racine, const char *nom_fichier);
void sauvegarder_relations(Utilisateur *racine, const char *nom_fichier);
Utilisateur* charger_utilisateurs(const char *nom_fichier);
void charger_relations(Utilisateur *racine, const char *nom_fichier);
void afficher_statistiques(Utilisateur *racine);


void afficher_menu();
void ajouter_utilisateur(Utilisateur **racine);
void ajouter_relation(Utilisateur *racine);
void publier_message_utilisateur(Utilisateur *racine);
void afficher_timeline_utilisateur(Utilisateur *racine);
void afficher_tous_utilisateurs(Utilisateur *racine);
void recommander_amis(Utilisateur *racine);
void menu_principal(Utilisateur **racine);


Liste* creer_liste() {
    Liste *liste = malloc(sizeof(Liste));
    liste->tete = NULL;
    liste->taille = 0;
    return liste;
}

void ajouter_liste(Liste *liste, int id) {
    NoeudListe *nouveau = malloc(sizeof(NoeudListe));
    nouveau->id_utilisateur = id;
    nouveau->suivant = liste->tete;
    liste->tete = nouveau;
    liste->taille++;
}

int est_ami(Liste *amis, int id) {
    NoeudListe *courant = amis->tete;
    while (courant) {
        if (courant->id_utilisateur == id) return 1;
        courant = courant->suivant;
    }
    return 0;
}

void liberer_liste(Liste *liste) {
    NoeudListe *courant = liste->tete;
    while (courant) {
        NoeudListe *tmp = courant;
        courant = courant->suivant;
        free(tmp);
    }
    free(liste);
}


PileMessages* creer_pile() {
    PileMessages *pile = malloc(sizeof(PileMessages));
    pile->sommet = NULL;
    pile->nb_messages = 0;
    return pile;
}

void publier_message(PileMessages *pile, int id_auteur, char texte[]) {
    Message *nouveau = malloc(sizeof(Message));
    strcpy(nouveau->texte, texte);
    nouveau->timestamp = time(NULL);
    nouveau->id_auteur = id_auteur;
    nouveau->suivant = pile->sommet;
    pile->sommet = nouveau;
    pile->nb_messages++;
}

void afficher_messages(PileMessages *pile, char *nom) {
    Message *courant = pile->sommet;
    int count = 0;
    while (courant && count < 7) {
        char time_str[20];
        strftime(time_str, sizeof(time_str), "%H:%M", localtime(&courant->timestamp));
        printf("[%s à %s] %s\n", nom, time_str, courant->texte);
        courant = courant->suivant;
        count++;
    }
}

void afficher_timeline(Utilisateur *utilisateur, Utilisateur *racine_abr) {
    printf("\n=== TIMELINE de %s ===\n", utilisateur->nom);
    printf("--- Messages des amis ---\n");

    NoeudListe *courant = utilisateur->amis->tete;
    while (courant) {
        Utilisateur *ami = rechercher_utilisateur(racine_abr, courant->id_utilisateur);
        if (ami && ami->messages->sommet) {
            afficher_messages(ami->messages, ami->nom);
        }
        courant = courant->suivant;
    }

    printf("--- Messages des abonnements ---\n");
    courant = utilisateur->abonnements->tete;
    while (courant) {
        Utilisateur *abonne = rechercher_utilisateur(racine_abr, courant->id_utilisateur);
        if (abonne && abonne->messages->sommet) {
            afficher_messages(abonne->messages, abonne->nom);
        }
        courant = courant->suivant;
    }
}

void liberer_pile(PileMessages *pile) {
    Message *courant = pile->sommet;
    while (courant) {
        Message *tmp = courant;
        courant = courant->suivant;
        free(tmp);
    }
    free(pile);
}

Utilisateur* creer_utilisateur(int id, char nom[]) {
    Utilisateur *nouveau = malloc(sizeof(Utilisateur));
    nouveau->id = id;
    strcpy(nouveau->nom, nom);
    nouveau->amis = creer_liste();
    nouveau->abonnements = creer_liste();
    nouveau->messages = creer_pile();
    nouveau->gauche = NULL;
    nouveau->droite = NULL;
    return nouveau;
}

Utilisateur* inserer_abr(Utilisateur *racine, Utilisateur *nouveau) {
    if (racine == NULL) return nouveau;
    if (nouveau->id < racine->id)
        racine->gauche = inserer_abr(racine->gauche, nouveau);
    else if (nouveau->id > racine->id)
        racine->droite = inserer_abr(racine->droite, nouveau);
    return racine;
}

Utilisateur* rechercher_utilisateur(Utilisateur *racine, int id) {
    if (racine == NULL || racine->id == id) return racine;
    if (id < racine->id)
        return rechercher_utilisateur(racine->gauche, id);
    else
        return rechercher_utilisateur(racine->droite, id);
}

void liberer_abr(Utilisateur *racine) {
    if (!racine) return;
    liberer_liste(racine->amis);
    liberer_liste(racine->abonnements);
    liberer_pile(racine->messages);
    liberer_abr(racine->gauche);
    liberer_abr(racine->droite);
    free(racine);
}


void sauvegarder_utilisateurs(Utilisateur *racine, const char *nom_fichier) {
    if (!racine) return;

    FILE *fichier = fopen(nom_fichier, "wb");
    if (!fichier) {
        printf("Erreur lors de l'ouverture du fichier %s\n", nom_fichier);
        return;
    }

    typedef struct {
        int id;
        char nom[50];
    } UtilisateurData;

    void sauvegarder_recursif(Utilisateur *u) {
        if (!u) return;

        UtilisateurData data;
        data.id = u->id;
        strcpy(data.nom, u->nom);

        fwrite(&data, sizeof(UtilisateurData), 1, fichier);
        sauvegarder_recursif(u->gauche);
        sauvegarder_recursif(u->droite);
    }

    sauvegarder_recursif(racine);
    fclose(fichier);
}

void sauvegarder_relations(Utilisateur *racine, const char *nom_fichier) {
    FILE *fichier = fopen(nom_fichier, "w");
    if (!fichier) {
        printf("Erreur lors de l'ouverture du fichier %s\n", nom_fichier);
        return;
    }

    void sauvegarder_relations_utilisateur(Utilisateur *u) {
        if (!u) return;

        NoeudListe *courant = u->amis->tete;
        while (courant) {
            fprintf(fichier, "AMI %d %d\n", u->id, courant->id_utilisateur);
            courant = courant->suivant;
        }

        courant = u->abonnements->tete;
        while (courant) {
            fprintf(fichier, "ABO %d %d\n", u->id, courant->id_utilisateur);
            courant = courant->suivant;
        }

        sauvegarder_relations_utilisateur(u->gauche);
        sauvegarder_relations_utilisateur(u->droite);
    }

    sauvegarder_relations_utilisateur(racine);
    fclose(fichier);
}

Utilisateur* charger_utilisateurs(const char *nom_fichier) {
    FILE *fichier = fopen(nom_fichier, "rb");
    if (!fichier) {
        return NULL;
    }

    Utilisateur *racine = NULL;

    typedef struct {
        int id;
        char nom[50];
    } UtilisateurData;

    UtilisateurData data;

    while (fread(&data, sizeof(UtilisateurData), 1, fichier) == 1) {
        Utilisateur *nouveau = creer_utilisateur(data.id, data.nom);
        racine = inserer_abr(racine, nouveau);
    }

    fclose(fichier);
    return racine;
}

void charger_relations(Utilisateur *racine, const char *nom_fichier) {
    FILE *fichier = fopen(nom_fichier, "r");
    if (!fichier) {
        return;
    }

    char type[10];
    int id1, id2;

    while (fscanf(fichier, "%s %d %d", type, &id1, &id2) == 3) {
        Utilisateur *u1 = rechercher_utilisateur(racine, id1);
        Utilisateur *u2 = rechercher_utilisateur(racine, id2);

        if (!u1 || !u2) continue;

        if (strcmp(type, "AMI") == 0) {
            ajouter_liste(u1->amis, id2);
        } else if (strcmp(type, "ABO") == 0) {
            ajouter_liste(u1->abonnements, id2);
        }
    }

    fclose(fichier);
}

void afficher_statistiques(Utilisateur *racine) {
    if (!racine) {
        printf("Aucun utilisateur dans le systeme.\n");
        return;
    }

    int total_utilisateurs = 0;
    int total_amities = 0;
    int total_abonnements = 0;
    int total_messages = 0;
    Utilisateur *plus_actif = NULL;
    int max_messages = 0;

    void calculer_statistiques(Utilisateur *u) {
        if (!u) return;

        total_utilisateurs++;
        total_amities += u->amis->taille;
        total_abonnements += u->abonnements->taille;
        total_messages += u->messages->nb_messages;

        if (u->messages->nb_messages > max_messages) {
            max_messages = u->messages->nb_messages;
            plus_actif = u;
        }

        calculer_statistiques(u->gauche);
        calculer_statistiques(u->droite);
    }

    calculer_statistiques(racine);

    printf("\n=== STATISTIQUES DU RESEAU ===\n");
    printf("Nombre total d'utilisateurs : %d\n", total_utilisateurs);
    printf("Nombre total d'amities : %d\n", total_amities);
    printf("Nombre total d'abonnements : %d\n", total_abonnements);
    printf("Nombre total de messages : %d\n", total_messages);
    printf("Utilisateur le plus actif : ");
    if (plus_actif) {
        printf("%s (%d messages)\n", plus_actif->nom, plus_actif->messages->nb_messages);
    } else {
        printf("Aucun\n");
    }
}


void afficher_menu() {
    printf("\n=== RESEAU SOCIAL SIMPLIFIE ===\n");
    printf("1. Ajouter un utilisateur\n");
    printf("2. Ajouter une relation (ami/abonnement)\n");
    printf("3. Publier un message\n");
    printf("4. Afficher timeline\n");
    printf("5. Afficher tous les utilisateurs\n");
    printf("6. Recommander des amis\n");
    printf("7. Afficher les statistiques\n");
    printf("8. Sauvegarder les donnees\n");
    printf("0. Quitter\n");
    printf("Choix: ");
}

void ajouter_utilisateur(Utilisateur **racine) {
    int id;
    char nom[50];

    printf("\n--- Ajout d'un nouvel utilisateur ---\n");
    printf("ID: ");
    scanf("%d", &id);
    getchar();

    if (rechercher_utilisateur(*racine, id) != NULL) {
        printf("Erreur : Un utilisateur avec l'ID %d existe deja.\n", id);
        return;
    }

    printf("Nom: ");
    fgets(nom, sizeof(nom), stdin);
    nom[strcspn(nom, "\n")] = '\0';

    Utilisateur *nouveau = creer_utilisateur(id, nom);
    *racine = inserer_abr(*racine, nouveau);

    printf("Utilisateur %s ajoute avec succes.\n", nom);
}

void ajouter_relation(Utilisateur *racine) {
    int id1, id2;
    int type;

    printf("\n--- Ajout d'une relation ---\n");
    printf("Type de relation :\n");
    printf("1. Amitie (bidirectionnelle)\n");
    printf("2. Abonnement (unidirectionnel)\n");
    printf("Choix: ");
    scanf("%d", &type);

    printf("ID utilisateur 1: ");
    scanf("%d", &id1);
    printf("ID utilisateur 2: ");
    scanf("%d", &id2);

    Utilisateur *u1 = rechercher_utilisateur(racine, id1);
    Utilisateur *u2 = rechercher_utilisateur(racine, id2);

    if (!u1 || !u2) {
        printf("Erreur : Un ou plusieurs utilisateurs introuvables.\n");
        return;
    }

    if (u1 == u2) {
        printf("Erreur : Un utilisateur ne peut pas etre en relation avec lui-meme.\n");
        return;
    }

    if (type == 1) {
        if (est_ami(u1->amis, id2)) {
            printf("Ces utilisateurs sont deja amis.\n");
            return;
        }
        ajouter_liste(u1->amis, id2);
        ajouter_liste(u2->amis, id1);
        printf("Amitie etablie entre %s et %s.\n", u1->nom, u2->nom);
    } else if (type == 2) {
        NoeudListe *courant = u1->abonnements->tete;
        while (courant) {
            if (courant->id_utilisateur == id2) {
                printf("%s est deja abonne a %s.\n", u1->nom, u2->nom);
                return;
            }
            courant = courant->suivant;
        }
        ajouter_liste(u1->abonnements, id2);
        printf("%s est maintenant abonne a %s.\n", u1->nom, u2->nom);
    } else {
        printf("Type de relation invalide.\n");
    }
}

void publier_message_utilisateur(Utilisateur *racine) {
    int id;
    char texte[256];

    printf("\n--- Publication d'un message ---\n");
    printf("ID de l'utilisateur: ");
    scanf("%d", &id);
    getchar();

    Utilisateur *u = rechercher_utilisateur(racine, id);
    if (!u) {
        printf("Erreur : Utilisateur introuvable.\n");
        return;
    }

    printf("Message (max 255 caracteres): ");
    fgets(texte, sizeof(texte), stdin);
    texte[strcspn(texte, "\n")] = '\0';

    publier_message(u->messages, id, texte);
    printf("Message publie avec succes par %s.\n", u->nom);
}

void afficher_timeline_utilisateur(Utilisateur *racine) {
    int id;

    printf("\n--- Timeline d'un utilisateur ---\n");
    printf("ID de l'utilisateur: ");
    scanf("%d", &id);

    Utilisateur *u = rechercher_utilisateur(racine, id);
    if (!u) {
        printf("Erreur : Utilisateur introuvable.\n");
        return;
    }

    afficher_timeline(u, racine);
}

void afficher_tous_utilisateurs(Utilisateur *racine) {
    if (racine == NULL) {
        printf("Aucun utilisateur dans le systeme.\n");
        return;
    }

    printf("\n=== LISTE DES UTILISATEURS ===\n");
    void afficher_recursif(Utilisateur *u) {
        if (u == NULL) return;
        afficher_recursif(u->gauche);
        printf("ID: %d, Nom: %s, Amis: %d, Abonnements: %d, Messages: %d\n",
               u->id, u->nom, u->amis->taille, u->abonnements->taille, u->messages->nb_messages);
        afficher_recursif(u->droite);
    }
    afficher_recursif(racine);
}

void recommander_amis(Utilisateur *racine) {
    int id;

    printf("\n--- Recommandations d'amis ---\n");
    printf("ID de l'utilisateur: ");
    scanf("%d", &id);

    Utilisateur *u = rechercher_utilisateur(racine, id);
    if (!u) {
        printf("Erreur : Utilisateur introuvable.\n");
        return;
    }

    printf("Recommandations pour %s :\n", u->nom);

    NoeudListe *courant_ami = u->amis->tete;
    int recommandes[100] = {0};
    int nb_recommandes = 0;

    while (courant_ami) {
        Utilisateur *ami = rechercher_utilisateur(racine, courant_ami->id_utilisateur);

        NoeudListe *courant_ami_de_ami = ami->amis->tete;
        while (courant_ami_de_ami) {
            int id_candidat = courant_ami_de_ami->id_utilisateur;

            if (id_candidat != u->id && !est_ami(u->amis, id_candidat)) {
                int deja_recommande = 0;
                for (int i = 0; i < nb_recommandes; i++) {
                    if (recommandes[i] == id_candidat) {
                        deja_recommande = 1;
                        break;
                    }
                }

                if (!deja_recommande) {
                    Utilisateur *candidat = rechercher_utilisateur(racine, id_candidat);
                    if (candidat) {
                        printf("- %s (ami de %s)\n", candidat->nom, ami->nom);
                        recommandes[nb_recommandes++] = id_candidat;
                    }
                }
            }
            courant_ami_de_ami = courant_ami_de_ami->suivant;
        }
        courant_ami = courant_ami->suivant;
    }

    if (nb_recommandes == 0) {
        printf("Aucune recommandation disponible pour le moment.\n");
    }
}

/*  FONCTION PRINCIPALE */
int main() {
    Utilisateur *racine = NULL;
    int choix;

    printf("=== RESEAU SOCIAL SIMPLIFIE ===\n");
    printf("Chargement des donnees...\n");

    // Charger les données existantes
    racine = charger_utilisateurs("utilisateurs.bin");
    if (racine) {
        charger_relations(racine, "relations.txt");
        printf("Donnees chargees avec succes.\n");
    } else {
        printf("Aucune donnee existante. Nouvelle base creee.\n");
    }

    do {
        afficher_menu();
        scanf("%d", &choix);
        getchar();

        switch (choix) {
            case 1:
                ajouter_utilisateur(&racine);
                break;
            case 2:
                ajouter_relation(racine);
                break;
            case 3:
                publier_message_utilisateur(racine);
                break;
            case 4:
                afficher_timeline_utilisateur(racine);
                break;
            case 5:
                afficher_tous_utilisateurs(racine);
                break;
            case 6:
                recommander_amis(racine);
                break;
            case 7:
                afficher_statistiques(racine);
                break;
            case 8:
                sauvegarder_utilisateurs(racine, "utilisateurs.bin");
                sauvegarder_relations(racine, "relations.txt");
                printf("Donnees sauvegardees avec succes.\n");
                break;
            case 0:
                printf("Sauvegarde et fermeture...\n");
                sauvegarder_utilisateurs(racine, "utilisateurs.bin");
                sauvegarder_relations(racine, "relations.txt");
                break;
            default:
                printf("Choix invalide. Reessayez.\n");
        }
    } while (choix != 0);

    liberer_abr(racine);
    printf("Au revoir !\n");

    return 0;
}
