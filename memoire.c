#include "memoire.h"

static list *memoire_globale = NULL;
static chemin *origine = NULL;
int taille_liste = 0;

void modifier_list(void *pointeur, int type, int height, const char *name)
{
    list *a = malloc(sizeof(list));
    if (a == NULL)
    {
        fprintf(stderr, "Erreur d'allocation de memoire dans modifier_list : %s\n", strerror(errno));
        sortir(1);
    }
    a->suivant = memoire_globale;
    memoire_globale = a;
    a->pointeur = pointeur;
    a->type = type;
    if (name != NULL)
    {
        a->nom = malloc((strlen(name) + 1) * sizeof(char));
        if (a->nom == NULL)
        {
            fprintf(stderr, "Erreur d'allocation de memoire dans modifier_list : %s\n", strerror(errno));
            sortir(1);
        }
        strcpy(a->nom, name);
    }
    else
    {
        a->nom = NULL;
    }
    a->height = height;
}

void sortir(int a)
{
    if (memoire_globale == NULL)
    {
        exit(a);
    }
    list *temp;
    while (1)
    {
        temp = memoire_globale->suivant;
        free(memoire_globale->nom);
        if (memoire_globale->type == bmp_8)
        {
            bmp8_free_image(memoire_globale->pointeur);
        }
        else if (memoire_globale->type == bmp_24)
        {
            bmp24_free(memoire_globale->pointeur);
        }
        else if (memoire_globale->type == simple)
        {
            free(memoire_globale->pointeur);
        }
        free(memoire_globale);
        memoire_globale = temp;
        if (memoire_globale == NULL)
        {
            exit(a);
        }
    }
}

void actualiser(void *pointeur)
{
    if (memoire_globale == NULL)
    {
        return;
    }
    list *temp = memoire_globale;
    list *previous = NULL;
    while (temp->pointeur != pointeur)
    {
        if (temp->suivant == NULL)
        {
            return;
        }
        previous = temp;
        temp = temp->suivant;
    }
    free(temp->nom);
    if (temp->type == bmp_8)
    {
        bmp8_free_image(pointeur);
    }
    else if (temp->type == bmp_24)
    {
        bmp24_free(pointeur);
    }
    else if (temp->type == simple)
    {
        free(pointeur);
    }
    else if (temp->type == data_pixel)
    {
        bmp24_freeDataPixels(pointeur, temp->height);
    }
    else if (temp->type == data_YUV)
    {
        bmp24_freeDataPixels((pixel **)pointeur, temp->height);
    }
    else if (temp->type == chemin_p)
    {
        free_chemin(pointeur);
    }
    else
    {
        errno = EINVAL;
        fprintf(stderr, "Erreur : pas de type dans actualiser : %s\n", strerror(errno));
        sortir(1);
    }
    list *next = temp->suivant;
    if (previous != NULL)
    {
        previous->suivant = next;
    }
    else
    {
        memoire_globale = next;
    }
    free(temp);
    temp = NULL;
}

list *recherche(char *name)
{
    if (name == NULL)
    {
        errno = EINVAL;
        fprintf(stderr, "Erreur le pointeur est NULL dans recherche : %s\n", strerror(errno));
        sortir(1);
    }
    if (memoire_globale == NULL)
    {
        return NULL;
    }
    list *temp = memoire_globale;
    while (temp->nom == NULL || strcmp(temp->nom, name) != 0)
    {
        if (temp->suivant == NULL)
        {
            return NULL;
        }
        temp = temp->suivant;
    }
    return temp;
}

void modifier_chemin(void *pointeur, const char *nom)
{
    if (nom == NULL || pointeur == NULL)
    {
        errno = EINVAL;
        fprintf(stderr, "Erreur les arguments sont NULL dans modifier_chemin : %s\n", strerror(errno));
        sortir(1);
    }
    chemin *new = malloc(sizeof(chemin));
    if (new == NULL)
    {
        fprintf(stderr, "Erreur d'allocation de memoire dans modifier_chemin : %s\n", strerror(errno));
        sortir(1);
    }
    new->pointeur = pointeur;
    new->nom = malloc((strlen(nom) + 1) * sizeof(char));
    if (new->nom == NULL)
    {
        fprintf(stderr, "Erreur d'allocation de memoire dans modifier_chemin : %s\n", strerror(errno));
        sortir(1);
    }
    strcpy(new->nom, nom);
    modifier_list(new, chemin_p, 0, NULL);
    taille_liste++;
    new->position = taille_liste;
    chemin *temp = origine;
    chemin *previous = NULL;
    while (temp != NULL && temp->position <= new->position)
    {
        previous = temp;
        temp = temp->suivant;
    }
    new->suivant = temp;
    if (previous == NULL)
    {
        origine = new;
    }
    else{
        previous->suivant = new;
    }
}

int afficher_chemin(void)
{
    chemin *temp = origine;
    if (temp == NULL){
        fprintf(stdout, "Aucune image en memoire\n");
        return 0;
    }
    while (temp != NULL)
    {
        fprintf(stdout, "%d. %s\n", temp->position, temp->nom);
        Sleep(25);
        temp = temp->suivant;
    }
    return 1;
}

chemin *chercher(int position)
{
    chemin *temp = origine;
    while (temp != NULL)
    {
        if (temp->position == position)
        {
            return temp;
        }
        temp = temp->suivant;
    }
    return NULL;
}

void vider_buffer(void)
{
    int c;
    while (c != '\n' && c != EOF)
    {
        c = getchar();
    }
}

void free_chemin(chemin *nods)
{
    if (nods == NULL)
    {
        return;
    }
    if (nods->nom != NULL)
    {
        free(nods->nom);
        nods->nom = NULL;
    }
    free(nods);
    nods == NULL;
}