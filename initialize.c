#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <limits.h>
#include <stdint.h>
#include "pkmn.h"

/*
    Burada daha çok File dosyaları bulundurmayı düşünüyorum adı üstünde initialize
*/

static FILE *openData(const char *name){
    FILE *file = fopen(name ,"r");
    if (!file)
    {
        fprintf(stderr, "%s açılamadı. Oyunu veri dosyalarının klasöründe başlatın.\n", name);
    }
    return file;
}

static int initializeTypes(Type types[], Type *none){
    FILE *file = openData("types.txt");
    if (!file)
    {
        return 0;
    }
    for (int i = 0; i < TYPE_COUNT; ++i)
    {  
        Type *t = &types[i];
        if (fscanf(file, "%15s", t->name)!=1)
        {
            goto invalid; // Goto statment kısmını bugün sınava çalışırken eski slaytlarda gördüm bence işe yaramayan bir blok ama yinede kullanmaktan zarar gelmez
        }
        for (int j = 0; j < TYPE_COUNT; ++j)
        {
            TypeEffect *e = &t->effects[j];
            strcpy(e->atkName, t->name);
            if (fscanf(file, "%15s %lf", e->defName, &e->multiplier)!=2)
            {
                goto invalid;
            }
        }
        strcpy(t->effects[TYPE_COUNT].atkName, t->name);
        strcpy(t->effects[TYPE_COUNT].defName, "None");
        t->effects[TYPE_COUNT].multiplier=1;
    }
    strcpy(none->name, "None");
    for (int i = 0; i <= TYPE_COUNT; ++i)
    {
        strcpy(none->effects[i].atkName, "None");
        strcpy(none->effects[i].defName, i == TYPE_COUNT ? "None" : types[i].name);
        none->effects[i].multiplier=1;
    }
    fclose(file);
    return 1;
invalid:
    fprintf(stderr, "types.txt: geçersiz tur tablosu. \n");
    fclose(file);
    return 0;
}

static const Type *findType(const Type types[], const char *name){
    for (int i = 0; i < TYPE_COUNT; ++i)
    {
        if(strcmp(types[i].name, name) == 0){
            return &types[i];
        }
    }
    return NULL;
}

static int countLines(FILE *file){
    int c,last='\n';
    int count = 0;
    while ((c=fgetc(file))!=EOF)
    {
        last = c;
        if(c=='\n'){
            if(count == INT_MAX){
                return 0;
            }
            ++count;
        }
    }
    if(ferror(file) || count == INT_MAX){
        return 0;
    }
    rewind(file);
    return count + (last!='\n'); 
}

static void *allocateRows(int count, size_t size){
    void *rows = NULL;
    if(count > 0 && (size_t)count <= SIZE_MAX / size){
        rows = malloc((size_t)count * size);
    }
    if (!rows)
    {
        fprintf(stderr, "Veri dizisi için bellek ayrılamadı veya boş doysa\n");
    }
    return rows;
}

static int initializeMoves(const Type types[], Move **moves, int *count){ 
    /*
        Yalan yok burada 2D array düşünüp iki pointer koyunca şöyle bir koltuk altım kabarmadı değil.
    */
   FILE *file = openData("moves.txt");
   char line[256];
   char name[32];
   char category[16];
   char extra;
    if(!file){
        return 0;
    }
    *count = countLines(file);
    *moves = allocateRows(*count, sizeof(**moves));
    if (!*moves){
        fclose(file);
        return 0;
    }
    for (int i = 0; i < *count; ++i)
    {
        Move *m = &(*moves)[i];
        if(!fgets(line, sizeof(line),file) || sscanf(line, "%39s %15s %15s %lf %c", m->name, name, category, &m->power, &extra) != 4 ){
            goto invalid;
        }
        const Type *type = findType(types, name);
        if (!type || m->power < 0)
        {
            goto invalid;
        }
        m->type = *type;
        if(strcmp(category, "Physical")==0){
            m->category = Physical;
        }
        else if (strcmp(category, "Special")==0)
        {
            m->category = Special;
        }
        else{
            goto invalid;
        }
        m->range = m->category == Physical ? 2 : 4;
    }
    fclose(file);
    return 1;
invalid:
    fprintf(stderr, "moves.txt: Geçersiz hareket kaydı.\n");
    fclose(file);
    return 0;
}

static int assignMoves(Pokemon *p, const Move moves[], int count){
    for (int i = 0; i < MOVE_SLOTS; ++i)
    {
        int index = rand() % count;
        int tried;
        for (tried= 0; tried < count; ++tried)
        {
            int j = 0;
            while(j < i && strcmp(moves[index].name, p->moves[j].name)!= 0){
                ++j;
            }
            if (j == i)
            {
                break;
            }
            index=(index + 1) % count;
        }
        if (tried == count)
        {
            return 0;
        }
        p->moves[i] = moves[index];
    }
    return 1;
}

/*
Bu kısım beni biraz zorladı bende biraz yardım aldım ileri zamanlarda dönüp bazı kısımlarını kendim yazacağım
*/
static int initializePokemons(const Type types[], const Type *none, const Move moves[], int moveCount, Pokemon **pokemons, int *count){
    FILE *file = openData("pokemon.txt");
    char line[256];
    char first[16];
    char second[16];
    char extra;

    if(!file){
        return 0;
    }
    *count = countLines(file);
    *pokemons = allocateRows(*count, sizeof(**pokemons));
    if (!*pokemons)
    {
        fclose(file);
        return 0;
    }
    for (int i = 0; i < *count; ++i)
    {
        Pokemon *p = &(*pokemons)[i];
        if (!fgets(line, sizeof line, file) ||
            sscanf(line, "%39s %15s %15s %d %d %d %d %d %d %c", p->name, first, second,
                   &p->maxHP, &p->attack, &p->defense, &p->spAtk, &p->spDef,
                   &p->speed, &extra) != 9){
                        goto invalid; 
                   }
        const Type *a = findType(types, first);
        const Type *b = strcmp(second, "-") == 0 ? none : findType(types, second);
        if (!a || !b || p->maxHP <= 0 || p->defense <= 0 || p->spDef <= 0)
        {
            goto invalid;
        }
        p->types[0] = *a;
        p->types[1] = *b;
        p->currentHP = p->maxHP;
        if (!assignMoves(p, moves, moveCount))
        {
            goto invalid;   
        }
    }
    fclose(file);
    return 1;
invalid:
    fprintf(stderr, "Pokemon kaydı geçersiz veya dört farklı hareket bulunamadı");    
    fclose(file);
    return 0;
}

int initialize(Type types[], Move **moves, int *moveCount, Pokemon **pokemons, int *pokemonCount, Player *first, Player *second){
    Type none;
    Player *players[] = {first, second};
    int chosen[2 * TEAM_SIZE];
    srand((unsigned)time(NULL));
    if (!initializeTypes(types, &none) || !initializeMoves(types, moves, moveCount) || !initializePokemons(types, &none, *moves, *moveCount, pokemons, pokemonCount)){
        return 0;
    }
    for (int i = 0; i < 2 * TEAM_SIZE ; ++i)
    {
        int index = rand() % *pokemonCount;
        int tried;
        for (tried = 0; tried < *pokemonCount; ++tried)
        {
            int j = 0;
            while(j < i && strcmp((*pokemons)[index].name, (*pokemons)[chosen[j]].name) != 0){
                ++j;
            }
            if (j == i)
            {
                break;
            }
            index = (index + 1) % *pokemonCount;
        }
        if (tried == *pokemonCount)
        {
            fprintf(stderr, "İki takım için 12 farklı Pokemon gerekiyor.\n");
            return 0;
        }
        chosen[i] = index;
        players[i/TEAM_SIZE]->Pokemons[i%TEAM_SIZE] = (*pokemons)[index];
    }
    for (int i = 0; i < 2; i++)
    {
        strcpy(players[i]->name, i==0 ? "Oyuncu 1" : "Oyuncu 2");
        players[i]->currentIndex = 1;
        players[i]->position.x = i == 0 ? 0 : BOARD_SIZE -1;
        players[i]->position.y = 4;
    }
    return 1;
}

/*
Initialize kısmı bence bu kadar yeterli, buraya geri dönmem lazım ama ternary operatörleri doğru çalışıyor mu kontrol etmek için.
*/