/*sur windows on utlise notepad nomfich au lieu de touch*/
/*Voici comment vous pouvez calculer le hachage SHA256 d'un fichier en utilisant PowerShell :
Get-FileHash -Algorithm SHA256 main.c | Out-File -FilePath file.tmp

*/
/*Sous Windows, la commande sha256sum n'est pas disponible par défaut. Cependant, vous pouvez utiliser certutil, un utilitaire intégré à Windows, pour calculer le hash SHA256 d'un fichier*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <unistd.h>
#include <windows.h>
/*Ici la fonction de hachage SHA256 est appliquée sur le contenu du fichier, puis le chemin où doit être
 stocké le fichier est obtenu en insérant un "/" entre le deuxième et le troisième caractères du hash. Faire
 dépendre le chemin du contenu permet notamment de sauvegarder toutes les différentes versions du fichier.
 En effet, modifier le contenu du fichier va modifier le chemin vers lequel le sauvegarder et ainsi créer diffé
rentes sauvegardes correspondant à différents états du fichier. Quand on réalise une telle sauvegarde, on dit
 communément qu’on ”enregistre un instantané” ou encore qu’on crée un ”enregistrement instantané”. L’ob
jectif de cette première partie du projet est d’écrire un programme permettant d’enregistrer un instantané,
 comme décrit dans l’exemple.*/



/* Fonctions de manipulation de chaînes de caractères en C :
   1. strcpy : Copie une chaîne de caractères dans une autre.
   2. strncpy : Copie au plus n caractères d'une chaîne dans une autre.
   3. strcat : Concatène deux chaînes de caractères.
   4. strncat : Concatène au plus n caractères d'une chaîne à une autre.
   5. strcmp : Compare deux chaînes de caractères.
   6. strncmp : Compare les n premiers caractères de deux chaînes de caractères.
   7. strlen : Calcule la longueur d'une chaîne de caractères.
   8. strchr : Recherche la première occurrence d'un caractère dans une chaîne.
   9. strstr : Recherche la première occurrence d'une sous-chaîne dans une chaîne.
   10. strtok : Divise une chaîne en tokens (morceaux) en utilisant un délimiteur.
   11. strdup : Alloue de la mémoire pour une copie d'une chaîne de caractères. */




/* Q-1.3
 Ecrivez une fonction int hashFile(char* source, char* dest) qui, étant donné le chemin de deux fichiers,
 calcule le hash du contenu du premier fichier et l’écrit dans le deuxième fichier. */
 int hashFile(char* source, char* dest) {
    char command[1024];
    snprintf(command, sizeof(command), "certutil -hashfile %s SHA256 > %s", source, dest);
    int result = system(command);
    return result;
}
/* Q-1.4
 En utilisant la commande sha256sum, un pipe, une redirection, et un fichier temporaire (qu’il faudra
 supprimé après usage), écrivez une fonction char* sha256file(char* file) qui renvoie une chaîne de caractères
 contenant le hash du fichier donné en paramètre*/
char* sha256file(char* file) {
    char tempPath[MAX_PATH];
    char tempFileName[MAX_PATH];

    // Get the temp path
    if (GetTempPath(MAX_PATH, tempPath) == 0) {
        printf("GetTempPath");
        return NULL;
    }

    // Create a temporary file
    if (GetTempFileName(tempPath, "hash", 0, tempFileName) == 0) {
        printf("GetTempFileName");
        return NULL;
    }

    // Form the command to get the hash
    char command[1024];
    snprintf(command, sizeof(command), "certutil -hashfile %s SHA256 > %s", file, tempFileName);

    int result = system(command);
    if (result != 0) {
        printf("system");
        DeleteFile(tempFileName);
        return NULL;
    }
    FILE* f = fopen(tempFileName, "r");
    if (f == NULL) {
        printf("fopen");
        DeleteFile(tempFileName);
        return NULL;
    }

    static char hash[65]; // static to ensure it is valid after function return
    char buffer[1024];

    if (fgets(buffer, sizeof(buffer), f) == NULL) {//- **`fgets`** : Lit une ligne de caractères d'un fichier.

        printf("fgets");
        fclose(f);
        DeleteFile(tempFileName);
        return NULL;
    }
    if (fgets(buffer, sizeof(buffer), f) == NULL) {
        printf("fgets");
        fclose(f);
        DeleteFile(tempFileName);
        return NULL;
    }
    if (sscanf(buffer, "%64s", hash) != 1) {
        printf("sscanf");
        fclose(f);
        DeleteFile(tempFileName);
        return NULL;
    }

    fclose(f);
    DeleteFile(tempFileName);

    return hash;
}
// Structure d'un nœud de la liste
typedef struct cell {
    char* data;          // Donnée stockée dans le nœud (chaîne de caractères)
    struct cell* next;   // Pointeur vers le nœud suivant dans la liste
} Cell;

// Définition du type List comme un pointeur vers la structure Cellll
typedef Cell* List;

/*Q-2.1
 Ecrivez une fonction List* initList() qui initialise une liste vide. Veillez par la suite à ne plus initialiser
 de liste autrement que par cette fonction.*/
List* initList() {
    List* new = (List*)malloc(sizeof(List));
    *new = NULL;  // Initialisation de la liste à NULL
    return new;
}

/*Q-2.2
 Ecrivez une fonction Cell* buildCell(char* ch) permettant d’allouer et de retourner une cellule de la liste*/
 Cell* buildCell(char* ch) {
    Cell* new = (Cell*)malloc(sizeof(Cell));
    new->data = strdup(ch);    // Allouer de la mémoire pour la chaîne de caractères et copier la donnée
    new->next = NULL;
    return new;
}

/*Q-2.3
 Ecrivez une fonction void insertFirst(List *L, Cell* C) permettant d’ajouter un élément en tête d’une
 liste.*/
void insertFirst(List *L, Cell* C) {
    C->next = *L;
    *L = C;
}

// q2.3.0 : Fonction qui affiche le contenu de la liste
void printList(List L) {
    printf("Contenu de la liste :\n");
    Cell* c = L;
    while (c != NULL) {
        printf("%s\t", c->data);
        c = c->next;
    }
    printf("\n");
}

/* Q-2.4
 Ecrivez une fonction char* ctos(Cell* c) qui retourne la chaîne de caractères qu’elle représente, puis
 */
char* ctos(Cell* c) {
    if (c == NULL || c->data == NULL) {
        return ""; // Retourner une chaîne vide si la cellule ou sa donnée est nulle
    }
    return c->data;
}

/*utilisez cette fonction pour écrire la fonction char* ltos(List* L) qui transforme une liste en une chaîne de
 caractères avec le format suivant : chaîne1|chaîne2|chaîne3|...*/
char* ltos(List* L) {
    if (*L == NULL) {
        char* ch = malloc(1);
        *ch = '\0'; // Chaîne vide
        return ch;
    }

    int length = 0;
    Cell* c = *L;
    while (c != NULL) {
        length += strlen(ctos(c)) + 1; // +1 pour le séparateur '|'
        c = c->next;
    }

    char* result = malloc(length + 1); // +1 pour le caractère nul de fin de chaîne
    result[0] = '\0'; // Initialiser la chaîne résultante
    c = *L;
    while (c != NULL) {
        strcat(result, ctos(c)); // Concaténer les données de la cellule
        if (c->next != NULL) {
            strcat(result, "|");
        }
        c = c->next;
    }

    return result;
}

/* Q-2.5
 Ecrivez une fonction Cell* listGet(List* L, int i) qui renvoie le i’eme élément d’une liste.*/
Cell* listGet(List* L, int i) {
    if (*L == NULL || i < 0) {
        return NULL;
    }

    Cell* c = *L;
    int index = 0;

    while (c != NULL && index < i) {
        c = c->next;
        index++;
    }

    return c;
}

/* Q-2.6
 Ecrivez une fonction Cell* searchList(List* L, char* str) qui recherche un élément dans une liste à partir
 de son contenu et renvoie une référence vers lui ou NULL s’il n’est pas dans la liste.*/
Cell* searchList(List* L, char* str) {
    if (*L == NULL) {
        return NULL;
    }

    Cell* c = *L;

    while (c != NULL) {
        if (strcmp(c->data, str) == 0) {
            return c;
        }
        c = c->next;
    }

    return NULL;
}

/* Q-2.7
 Ecrivez une fonction List* stol(char* s) qui permet de transformer une chaîne de caractères représentant
 une liste en une liste chaînée.*/
List* stol(char* s) {
    List* newList = initList();
    char* token = strtok(s, "|"); // Séparer la chaîne en tokens en utilisant le délimiteur '|'
    while (token != NULL) {
        Cell* newCell = buildCell(token);
        insertFirst(newList, newCell);
        token = strtok(NULL, "|");
    }
    return newList;
}

/* Q-2.8
 Ecrivez la fonction void ltof(List* L, char* path) permettant d’écrire une liste dans un fichier, */
void ltof(List* L, char* path) {
    FILE* f = fopen(path, "w");
    if (f == NULL) {
        printf("Erreur lors de l'ouverture du fichier");
        return;
    }
    
    Cell* c = *L;
    while (c != NULL) {
        fprintf(f, "%s\n", c->data); // Écrire chaque élément de la liste dans le fichier
        c = c->next;
    }
    fclose(f);
}

/*et la
 fonction List* ftol(char* path) permettant de lire une liste enregistrée dans un fichier*/
 List* ftol(char* path) {
    FILE* f = fopen(path, "r");
    if (f == NULL) {
        printf("Erreur lors de l'ouverture du fichier");
        return NULL;
    }
    
    List* newList = initList();
    char line[256];
    while (fgets(line, sizeof(line), f) != NULL) {//- **`fgets`** : Lit une ligne de caractères d'un fichier.

        int len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') {
            line[len - 1] = '\0';
        }
        Cell* newCell = buildCell(line);
        insertFirst(newList, newCell); 
    }
    fclose(f);
    return newList;
}

// Fonction pour libérer la mémoire allouée pour une cellule et son contenu
void freeCell(Cell* c) {
    if (c != NULL) {
        free(c->data);
        free(c);
    }
}

// Fonction pour libérer la mémoire allouée pour une liste et ses cellules
void freeList(List* L) {
    Cell* c = *L;
    while (c != NULL) {
        Cell* temp = c;
        c = c->next;
        freeCell(temp);
    }
    free(L);
}
/*fonctions de manipulation des fichiers en C
### Ouverture et fermeture de fichiers
- **`fopen`** : Ouvre un fichier et retourne un pointeur vers un objet de type `FILE`.
  ```c
  FILE *fopen(const char *filename, const char *mode);
  ```
- **`fclose`** : Ferme un fichier ouvert.
  ```c
  int fclose(FILE *stream);
  ```

### Lecture et écriture dans les fichiers
- **`fgets`** : Lit une ligne de caractères d'un fichier.
  ```c
  char *fgets(char *str, int n, FILE *stream);
  ```
- **`fputs`** : Écrit une chaîne de caractères dans un fichier.
  ```c
  int fputs(const char *str, FILE *stream);
  ```
- **`fgetc`** : Lit un caractère d'un fichier.
  ```c
  int fgetc(FILE *stream);
  ```
- **`fputc`** : Écrit un caractère dans un fichier.
  ```c
  int fputc(int char, FILE *stream);
  ```
- **`fread`** : Lit des données à partir d'un fichier dans un tableau.
  ```c
  size_t fread(void *ptr, size_t size, size_t count, FILE *stream);
  ```
- **`fwrite`** : Écrit des données d'un tableau dans un fichier.
  ```c
  size_t fwrite(const void *ptr, size_t size, size_t count, FILE *stream);
  ```

### Positionnement dans les fichiers
- **`fseek`** : Déplace le pointeur de fichier à une position spécifiée.
  ```c
  int fseek(FILE *stream, long int offset, int whence);
  ```
- **`ftell`** : Renvoie la position actuelle du pointeur de fichier.
  ```c
  long int ftell(FILE *stream);
  ```
- **`rewind`** : Replace le pointeur de fichier au début du fichier.
  ```c
  void rewind(FILE *stream);
  ```

### Manipulation d'erreurs
- **`feof`** : Vérifie si la fin de fichier a été atteinte.
  ```c
  int feof(FILE *stream);
  ```
- **`ferror`** : Vérifie si une erreur est survenue lors d'une opération de fichier.
  ```c
  int ferror(FILE *stream);
  ```
- **`clearerr`** : Réinitialise les indicateurs d'erreur et de fin de fichier.
  ```c
  void clearerr(FILE *stream);
  ```

### Fonctions de formatage pour lecture et écriture
- **`fprintf`** : Écrit des données formatées dans un fichier.
  ```c
  int fprintf(FILE *stream, const char *format, ...);
  ```
- **`fscanf`** : Lit des données formatées d'un fichier.
  ```c
  int fscanf(FILE *stream, const char *format, ...);
  ```

### Fonctions de gestion de fichiers
- **`remove`** : Supprime un fichier.
  ```c
  int remove(const char *filename);
  ```
- **`rename`** : Renomme un fichier.
  ```c
  int rename(const char *oldname, const char *newname);
  ```

### Exploration de répertoires
- **`opendir`** : Ouvre un répertoire.
  ```c
  DIR *opendir(const char *name);
  ```
- **`readdir`** : Lit une entrée dans un répertoire ouvert.
  ```c
  struct dirent *readdir(DIR *dirp);
  ```
- **`closedir`** : Ferme un répertoire.
  ```c
  int closedir(DIR *dirp);
  ```
*/
/*Q3.1
 Ecrivez une fonction List* listdir(char* root dir) qui prend en paramètre une adresse et renvoie une liste
 contenant les noms des fichiers et répertoires qui s’y trouvent.*/
List* listdir(char* root_dir) {
    DIR* dp = opendir(root_dir);
    List* fileList = initList();
    struct dirent* ep;
    while ((ep = readdir(dp)) != NULL) {
        Cell* newCell = buildCell(ep->d_name);
        insertFirst(fileList, newCell);
    }

    closedir(dp);
    return fileList;
    
}
/* Q-3.2
 Utilisez la question précédente pour écrire une fonction int file_exists(char *file) qui retourne 1 si le
 fichier existe dans le répertoire courant et 0 sinon.*/
 int file_exists(char* file) {
    List* files = listdir(".");
    Cell* c = *files;
    while (c != NULL) {
        if (strcmp(c->data, file) == 0) {
            freeList(files);
            return 1;
        }
        c = c->next;
    }

    freeList(files);
    return 0; }
/*Q-3.3
 Ecrivez une fonction void cp(char *to, char *from) qui copie le contenu d’un fichier vers un autre, en
 faisant une lecture ligne par ligne du fichier source. Indication : pensez à vérifier que le fichier source existe
 avant.*/
 void cp(char* to, char* from) {
    FILE* source = fopen(from, "r");
    if (source == NULL) {
        printf("Erreur lors de l'ouverture du fichier source");
        return;
    }

    FILE* dest = fopen(to, "w");
    if (dest == NULL) {
        printf("Erreur lors de l'ouverture du fichier de destination");
        fclose(source);
        return;
    }

    char line[256];
    while (fgets(line, sizeof(line), source) != NULL) {//- **`fgets`** : Lit une ligne de caractères d'un fichier.

        fputs(line, dest);
    }

    fclose(source);
    fclose(dest);}
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char* hashToPath(char* hash) {
    if (strlen(hash) < 3) {
        return NULL;
    }

    // Allocate memory for the path, including the '/' and null terminator
    char* path = (char*)malloc(strlen(hash) + 2); // +2 for '/' and null character
    if (path == NULL) {
        return NULL;
    }

    // Construct the path string with the '/' inserted
    snprintf(path, strlen(hash) + 2, "%c%c/%s", hash[0], hash[1], hash + 2);
    return path;
}
void blobFile(char* file) {
    if (!file_exists(file)) {
        printf("Le fichier %s n'existe pas.\n", file);
        return;
    }

    // Get the hash of the file
    char* hash = sha256file(file);
    if (hash == NULL) {
        printf("Erreur lors de la génération du hash pour le fichier %s\n", file);
        return;
    }

    // Generate the path from the hash
    char* path = hashToPath(hash);
    if (path == NULL) {
        printf("Erreur lors de la génération du chemin pour le hash %s\n", hash);
        return;
    }

    // Create the directory if necessary
    char dir[3]; // 2 characters + null terminator
    snprintf(dir, sizeof(dir), "%c%c", hash[0], hash[1]);
    char command[256];
    snprintf(command, sizeof(command), "mkdir -p %s", dir);
    system(command);

    // Copy the file to the new path
    char to[256];
    snprintf(to, sizeof(to), "%s/%s", dir, hash + 2);
    cp(to, file);

    free(path);
}
//pt2
typedef struct WorkFile{
    char* name;// nom du fichier ou du répertoire
    char* hash;//le hachage associé au fichier ou au répertoire initialiser a NULL
    int mode;//mode donne les autorisations associés au fichier (modification, lecture et exécution) et est initialisé à0
} WorkFile;
typedef struct {
    WorkFile* tab;//un tableau de type WorkFile qui contient les fichiers et répertoires.
    int size;// C'est la taille maximale du tableau.
    int n;// le nombre d'éléments actuellement présents dans le tableau.
} WorkTree;
//                       MANIPULATION DE WORKFILE
/*Q-4.1
Ecrivez unefonction WorkFile* createWorkFile(char* name) qui permet de créer un WorkFile et de l’ini-
tialiser*/
WorkFile* createWorkFile(char* name) {
    WorkFile* new = (WorkFile*)malloc(sizeof(WorkFile));
    new->name = strdup(name);//Alloue de la mémoire pour une copie d'une chaîne de caractères

    new->hash = NULL; 
    new->mode = 0; 
    return new;
}
//kima nasnaha nasnaa kifh nliberiha
void freeWorkFile(WorkFile* file) {
    if (file != NULL) {
        free(file->name);
        free(file->hash);
        free(file);
    }
}
/* Q-4.2
 Ecrivez une fonction char* wfts(WorkFile* wf) qui permet de convertir un WorkFile en chaîne de carac
tères contenant les différents champs séparés par des tabulations (’\t’).*/

char* wfts(WorkFile* wf) {
    if (wf == NULL) return NULL;
    
    int l = strlen(wf->name)+4 + strlen(wf->hash ? wf->hash : "")+4 +4*sizeof(int); 
    char* ch = (char*)malloc(l );
    
    snprintf(ch, l, "%s\t%s\t%d", wf->name, wf->hash ? wf->hash : "", wf->mode);
    return ch;
}
/*Q-4.3: WorkFile* stwf(char* ch): Cette fonction convertit une chaîne de caractères représentant 
un WorkFile en une structure WorkFile.*/
WorkFile* stwf(char* ch) {
    WorkFile* wf = createWorkFile(""); 
  

    char hashh[100]; 
    int mode = 0; 

    int vals = sscanf(ch, "%s\t%s\t%d", wf->name, hashh, &mode);//AKS SPRINTF

        if (vals < 3) {
        mode = 0;
    }//lmod deja nul dans la chaine

    wf->hash =strdup(hashh);
    wf->mode = mode;

    return wf;
}





/*.......................MANIPULATION DE WORKTREE...................*/
/* Q-4.4
 Ecrivez une fonction WorkTree* initWorkTree() permettant dallouer un WorkTree de taille fixée (donnée
 par une constante du programme) et de l’initialiser.*/
 WorkTree* initWorkTree() {
    WorkTree* wt = (WorkTree*)malloc(sizeof(WorkTree));
    
    wt->size = 100; //
    wt->n = 0; 

    wt->tab = (WorkFile*)malloc(sizeof(WorkFile) * wt->size);
  
    return wt;
}
/*Q-4.5
 Ecrivez une fonction int inWorkTree(WorkTree* wt, char* name) qui vérifie la présence d’un fichier ou
 répertoire dans un WorkTree. Cette fonction doit retourner la position du fichier dans le tableau s’il est
 présent, et-1 sinon.*/
 int inWorkTree(WorkTree* wt, char* name) {
    if (wt == NULL || name == NULL) {
        return -1;
    }
    for (int i = 0; i < wt->n; i++) {
        if (!strcmp(wt->tab[i].name, name)) {
            return i;
        }
    }
    return -1;
}
/*Q-4.6
 Ecrivez une fonction int appendWorkTree(WorkTree* wt, char* name, char* hash, int mode) qui ajoute
 un fichier ou répertoire au WorkTree (s’il n’existe pas déjà).*/


int appendWorkTree(WorkTree* wt, char* name, char* hash, int mode) {
    if (wt == NULL || name == NULL) {
        return -1;
    }
    int position = inWorkTree(wt, name);
    if (position != -1) {
        return position;
    }
    if (wt->n >= wt->size) {
        return -1; 
    }
    wt->tab[wt->n].name = strdup(name);
    wt->tab[wt->n].hash = strdup(hash);
    wt->tab[wt->n].mode = mode;
    wt->n++;

    return wt->n - 1; }
/* Q-4.7
Ecrivez une fonction char* wtts(WorkTree* wt) qui convertit un WorkTree en une
chaîne de caractères composée des représentations des WorkFile séparées par un saut 
de ligne (caractère ’\n’)*/
char* wtts(WorkTree* wt) {
    if (wt == NULL || wt->n == 0) {
        return NULL; }

    int l = 0;
    for (int i = 0; i < wt->n; i++) {
        l += strlen(wfts(&wt->tab[i])) + 1; // +1 \n
    }

    char* ch = (char*)malloc(l + 1); // +1 "\0"
   
    int j = 0;
    for (int i = 0; i < wt->n; i++) {
        char* chf = wfts(&wt->tab[i]);
        if (chf != NULL) {
            strcpy(&ch[j], chf);
            j += strlen(chf);
            ch[j++] = '\n'; 
            free(chf); 
        }
    }

    ch[j] = '\0'; 
    return ch;
}
/*Q-4.8
 Ecrivez une fonction qui convertit une chaîne de caractères représentant un WorkTree en un WorkTree.
 */
WorkTree* stwt(char* str) {
    if (str == NULL) {
        return NULL;
    }

    WorkTree* wt = initWorkTree(); 
    char* p = strtok(str, "\n"); 
    while (p != NULL) {
        WorkFile* wf = stwf(p);
        if (wf != NULL) {
            appendWorkTree(wt, wf->name, wf->hash, wf->mode);
            freeWorkFile(wf); 
        }
        p = strtok(NULL, "\n"); //bech yaraf ink kamlt wytada 
    }
    return wt;
}

/*Q-4.9
 Ecrivez une fonction int wttf(WorkTree* wt, char* file) qui écrit dans le fichier file la chaîne de caractères
 représentant un WorkTree.
 */
int wttf(WorkTree* wt, char* file){
    if (wt == NULL || file == NULL) {
        return 0; 
    }

    char* wch = wtts(wt); // Obtenir la représentation en chaîne du WorkTree

    FILE* fp = fopen(file, "w");
    if (fp == NULL) {
        free(wch);
        return 0; // Échec lors de l'ouverture du fichier
    }
    fprintf(fp, "%s", wch);

    // Fermer le fichier et libérer la mémoire
    fclose(fp);
    free(wch);

    return 1; // Succès
}

/*Q-4.10
 Ecrivez une fonction WorkTree* ftwt(char* file) qui construit un WorkTree à partir d’un fichier qui
 contient sa représentation en chaîne de caractères.*/
WorkTree* ftwt(char* file) {
    if (file == NULL) {
        return NULL;
    }
    FILE* fp = fopen(file, "r");

    // Initialiser un nouveau WorkTree
    WorkTree* wt = initWorkTree(); 

    char buffer[1024]; // Tampon pour stocker chaque ligne lue

    // Lire le fichier ligne par ligne
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        // Convertir la ligne en WorkFile
        WorkFile* wf = stwf(buffer);
        if (wf != NULL) {
            appendWorkTree(wt, wf->name, wf->hash, wf->mode);
            freeWorkFile(wf); 
        }
    }

    fclose(fp);

    return wt; // Retourner le WorkTree construit
}
/*Ecrivez une fonction char* blobWorkTree(WorkTree* wt) qui crée un fichier temporaire représentant le
 WorkTree pour pouvoir ensuite créer l’enregistrement in*/
 char* blobWorkTree(WorkTree* wt) {
    // Créer une liste pour stocker les blobs
    List* blobList = initList();
    
    // Parcourir tous les fichiers dans l'arbre de travail
    for (int i = 0; i < wt->n; i++) {
        // Vérifier si le fichier existe
        if (file_exists(wt->tab[i].name)) {
            // Ajouter le chemin du fichier à la liste des blobs
            insertFirst(blobList, buildCell(wt->tab[i].name));
        }
    }
    
    // Convertir la liste des blobs en une chaîne de caractères
    char* blobString = ltos(blobList);
    
    // Libérer la mémoire utilisée par la liste des blobs
    free(blobList);
    
    // Retourner la chaîne de caractères représentant les blobs de l'arbre de travail
    return blobString;
}

/* Ons’intéresse maintenant à une fonction char* saveWorkTree(WorkTree* wt, char* path) qui, étant donné
 un WorkFile dont le chemin est donné en paramètre*/
 char* saveWorkTree(WorkTree* wt, char* path) {
    // Vérifier si l'arbre de travail est valide
    if (wt == NULL || path == NULL) {
        return NULL;
    }
    
    // Ouvrir le fichier pour écrire
    FILE* file = fopen(path, "w");
    if (file == NULL) {
        return NULL;
    }
    
    // Convertir l'arbre de travail en une chaîne de caractères
    char* wtString = wtts(wt);
    
    // Écrire l'arbre de travail dans le fichier
    fprintf(file, "%s", wtString);
    
    // Fermer le fichier
    fclose(file);
    
    // Libérer la mémoire utilisée par la chaîne de caractères représentant l'arbre de travail
    free(wtString);
    
    // Retourner le chemin du fichier sauvegardé
    return path;
}

/* Ecrivez la fonction void restoreWorkTree(WorkTree* wt, char* path).*/
void restoreWorkTree(WorkTree* wt, char* path) {
    // Validate the work tree and path
    if (wt == NULL || path == NULL) {
        return;
    }
    
    // Open the file for reading
    FILE* file = fopen(path, "r");
    if (file == NULL) {
        return;
    }
    
    // Read the content of the file into a string
    fseek(file, 0, SEEK_END);
    long length = ftell(file);
    fseek(file, 0, SEEK_SET);
    char* wtString = malloc(length + 1);
    if (wtString == NULL) {
        fclose(file);
        return;
    }
    fread(wtString, 1, length, file);
    wtString[length] = '\0';
    
    fclose(file);
    
    // Convert the string to a work tree
    WorkTree* restoredTree = stwt(wtString);
    if (restoredTree == NULL) {
        free(wtString);
        return;
    }
    
    // Copy the data from the restored work tree to the given work tree
    wt->size = restoredTree->size;
    wt->n = restoredTree->n;
    wt->tab = restoredTree->tab;
    
    free(wtString);
    // Free the temporary restored tree structure but not its data
    free(restoredTree);
}


/*mainnnnnnnnnnnnnnnnnnnnnnnnnnn*/



int main() {
    //creation
    WorkTree* wt = initWorkTree();
    //ajout elements
    appendWorkTree(wt, "test1.txt", "hash1", 755);
    appendWorkTree(wt, "test2.txt", "hash2", 644);
    appendWorkTree(wt, "test3.txt", "hash3", 755);

    // Affichage 
    printf("WorkTree :\n");
    char* wtch = wtts(wt);
    printf("%s\n", wtch);
    free(wtch);

    // Sauvegarde 
    char* save = saveWorkTree(wt, "makefile");
    if (save != NULL) {
        printf("WorkTree dans le fichier : %s\n", save);
    } else {
        printf("erreur sauvgarde\n");
    }

    //recuperation
    WorkTree* recup = ftwt("makefile.txt");
    if (recup != NULL) {
        printf("recuperee avec succes :\n");
        char* recupch = wtts(recup);
        printf("%s\n", recupch);
        free(recupch);
    } else {
        printf("erreur recuperation.\n");
    }

    List* L = initList();

    char* data = "ghofrane triki et trabelsi mariem";
    Cell* cell = buildCell(data);
    Cell* cell1 = buildCell("GI3");
    Cell* cell2 = buildCell("PROJET c");
    Cell* cell3 = buildCell("etablissement:IIT");
    Cell* cell4 = buildCell("prof:Mr.Mohammed Koubaa");


    insertFirst(L, cell3);
    insertFirst(L, cell4);

    insertFirst(L, cell1);
    insertFirst(L, cell2);
    insertFirst(L, cell);

    printList(*L);
    char* CH = ltos(L);
    printf("liste en chaine : %s\n", CH);
    Cell* element = listGet(L, 2);
    if (element != NULL) {
        printf("element 2 : %s\n", element->data);
    } else {
        printf(" element 2 introuvable.\n");
    }

    char* s = "GI3";
    Cell* o = searchList(L, s);
    if (o != NULL) {
        printf("'%s' dans la liste.\n", s);
    } else {
        printf("'%s' n'est pas dans la liste.\n", s);
    }

    // chaine en une liste chaînée
    List* listaa = stol(CH);

    // Afficher 
    printf("Liste : ");
    printList(*listaa);

    // ecrire liste dans un fichier et la lire 
    ltof(L, "test2.txt");

    List* filetoliste = ftol("test2.txt");

    // Afficher la liste lue à partir du fichier
    printf("Liste lue à partir du fichier :\n");
    printList(*filetoliste);
    free(CH);
    freeList(L);
    freeList(listaa);
    freeList(filetoliste);
    char root_dir[] = "..";//dossier parent comme en lpi
    List* files = listdir(root_dir);
    if (files != NULL) {
        printList(*files);
        freeList(files);
    } else {
        printf("Erreur lors de l'ouverture du répertoire\n");
    }
    char filename[] = "test1.txt";
    if (file_exists(filename)) {
        printf("Le fichier %s existe.\n", filename);
    } else {
        printf("Le fichier %s n'existe pas.\n", filename);
    }
    char from[] = "test1.txt";
    char to[] = "desttest1.txt";

    cp(to, from);

    printf("Contenu copié de %s à %s.\n", from, to);
    char hash[] = "abcdef1234567890";
    char* path = hashToPath(hash);
    if (path != NULL) {
        printf("Chemin pour le hash %s : %s\n", hash, path);
        free(path);
    } else {
        printf("Erreur lors de la génération du chemin pour le hash %s\n", hash);
    }
    blobFile(filename);
    printf("Instantané du fichier %s enregistré.\n", filename);
    
    return 0;}

