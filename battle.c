#include <stdio.h>

/*
    Burada battle.c dosyası için gerekli olan struct ve enum tanımlamaları yapılmıştır.
    Biraz daha planlama yapacağım ilk kısımda şuan neyi nasıl kullanalım ona karar veriyorum.
*/

typedef enum{
    Attack = 1,
    Switch,
    Walk
} Action;
typedef struct{
    Action action;
    int selection;
    Position position; //position olarak ayrı bir struct ekle.
}Choice;

int CalculateDistance(Position a, Position b){
    return abs(a.x - b.x) + abs(a.y - b.y);
}

static const Pokemon *active(const Player *p){
    return &p->Pokemons[p->currentIndex - 1]; //Player isimli bir struct tanımla.
}

void printBoard(){
    const Player *players[] = {first, second};
    printf("  ");
    for (int i=0; i<BOARD_SIZE; ++i){
        printf("%d ", i);
    }
    putchar('\n');
    for(int i=0; i<BOARD_SIZE; ++i){
        printf("%d", i);
        for(int j=0; j<BOARD_SIZE; ++j){
            char c='.';
            for (int k=0; k<2; ++k){
                if(players[k]->position.x == j && players[k]->position.y == i){
                    c=('1' + k);
                }
                printf(" %c", c);
            }
            putchar('\n');
        }
        for(int i = 0; i<2; ++i){
            const Player *p = players[i];
            const Pokemon *pkmn = active(p);
            printf("%s: %s HP: %d/%d (%d, %d)\n", p->name, pkmn->name, pkmn->currentHP, pkmn->maxHP, pkmn->position.x, pkmn->position.y);
        }
        printf("Mesafe: %d\n", calculateDistance(first->position, second->position));
    }
}

static int readNumbers(const char *prompt, int count, int *a,int *b){
    char line[100], extra[100];
    for(;;) // Bunu yeni öğrendim while(1) ile aynı mesele ama yeni öğrendim diye bunu kullanacağım.
    {
        printf("%s", prompt);
        fflush(stdout);
        if(!fgets(line, sizeof(line), stdin)){
            return 0;
        }
        if(!strchr(line, '\n') && !feof(stdin)){ /*
            Kodun bu kısmını derste yazıyorum hoca da tam bu konuyu işliyor tesadüf diye buna derim.
            */
            int c;
            while((c = getchar()) != '\n' && c != EOF){}
        }
    }

}