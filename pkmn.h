/*
    Evet asıl korktuğum yere geldik. Burası aslında en kolay kısım, dokümantasyonu okuyup sonra olanları yazacağız ama nedense patlarsak buradan patlarız gibi geliyor.
*/

#ifndef POKEMON_H
#define POKEMON_H

#define TYPE_COUNT 18
#define TEAM_SIZE 6
#define MOVE_SLOTS 4
#define BOARD_SIZE 10

/*
    Buradaki variable isimleri pdf dosyasından geliyor.
*/

typedef struct{
    char atkName[16];
    char defName[16];
    double multiplier;
} TypeEffect;

typedef struct
{
    char name[16];
    TypeEffect effects[TYPE_COUNT +1 ];
} Type;

typedef enum {
    Physical, Special
} Category;

typedef struct
{
    char name[40];
    Type type;
    Category category;
    double power;
    int range;
} Move;

typedef struct
{
    int x;
    int y;
} Position;

typedef struct
{
    char name[40];
    Type types[2];
    int maxHP;
    int currentHP;
    int attack;
    int defense;
    int spAtk;
    int spDef;
    int speed;
    Move moves[MOVE_SLOTS];
}Pokemon;

typedef struct
{
    char name[24];
    Pokemon Pokemons[TEAM_SIZE];
    int currentIndex;
    Position position;
}Player;

typedef struct
{
    int roundNumber;
    char summary[200];
}RoundLog;

int initialize(Type types[], Move **moves, int *moveCount, Pokemon **pokemons, int *pokemonCount, Player *first, Player *second);
int game(Player *first, Player *second);
int calculateDistance(Position a, Position b);
void printBoard(const Player *first, const Player *second);
void freeMemory(Move *moves, Pokemon *pokemons);

#endif

/*
    Artık burayı bitirdik daha fazla hata olması mantıksız olurdu o yüzden hataları düzelttik.
*/