#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <stdint.h>
#include "pkmn.h"

/*
    Burada battle.c dosyası için gerekli olan struct ve enum tanımlamaları yapılmıştır.
    Biraz daha planlama yapacağım ilk kısımda şuan neyi nasıl kullanalım ona karar veriyorum.
    Buradaki yorumlar tamamen benim şahsi yorumlarımdır. Eğer farklı bir yorumunuz varsa kendi reponuzu açıp oraya kendi fikirlerinizi yazabilirsiniz.
*/

typedef enum{
    Attack = 1,
    Switch,
    Walk
} Action;
typedef struct{
    Action action;
    int selection;
    Position target; //position olarak ayrı bir struct ekle.
}Choice;

int calculateDistance(Position a, Position b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

static const Pokemon *active(const Player *p){
    return &p->Pokemons[p->currentIndex - 1]; //Player isimli bir struct tanımla.
}

void printBoard(const Player *first, const Player *second){
    const Player *players[] = {first, second};
    printf("  ");
    for (int i=0; i<BOARD_SIZE; ++i){
        printf(" %d ", i);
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
                
            }
            printf(" %c", c);
            
        }
        putchar('\n');
        
    }
    for(int i = 0; i<2; ++i){
            const Player *p = players[i];
            const Pokemon *pkmn = active(p);
            printf("%s: %s HP: %d/%d (%d, %d)\n", p->name, pkmn->name, pkmn->currentHP, pkmn->maxHP, p->position.x, p->position.y);
        }
        printf("Mesafe: %d\n", calculateDistance(first->position, second->position));
}

static int readNumbers(const char *prompt, int count, int *a,int *b){
    char line[100], extra;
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
        }else{
            char x,y;
            if(count == 1 && sscanf(line, " %c %c", &x, &extra) == 1 && x >= '0' && x <= '9'){
                *a = x - '0';
                return 1;                   
            }
            char gap;
            if(count == 2 && sscanf(line, "%c%c %c %c", &x, &gap, &y, &extra) == 3 &&
                (gap == ' ' || gap == '\t') && x >= '0' && x <= '9' && y >= '0' && y <= '9'){
                *a = x - '0';
                *b = y - '0';
                return 1;
            }
        }
        puts("Hatalı giriş, tekrar deneyin.");
    }
}

/*
Bugün biraz daha battle kısmıyla alakalı kısımları yazacağım, tekrardan bu kısımları yazmak için biraz daha planlama yapmam lazım, çünkü bu kısımlar çok fazla değişken içeriyor ve çok fazla fonksiyon çağırıyor.
*/
 
static int menu(int max, int *val){
    do{
        if(!readNumbers("Seçiminizi yapın: ", 1, val, NULL)){
            return 0;
        }
        if(*val >= 1 && *val <= max){
            return 1;
        }
        printf("Lütfen 1-%d arasında bir sayı girin.\n", max);
    } while(1);
}

static int chooseDetails(const Player *p, const Player *p2, Choice *choice){
    printf("\n%s - %s\n", p->name, active(p)->name);
    if(choice->action == Attack){
        for(int i=0; i< MOVE_SLOTS;  ++i){
            const Move *m = &active(p) -> moves[i];
            printf("%d - %s (%s, guc %0.f, menzil %d)\n", i + 1, m->name, m->type.name, m->power, m->range);
        }
        return menu(MOVE_SLOTS, &choice->selection);
    }
    if(choice->action == Switch){
        for(int i=0; i<TEAM_SIZE; ++i){
            const Pokemon *pkmn = &p->Pokemons[i];
            if(pkmn->currentHP > 0){
                printf("%d - %s (%d/%d HP)%s\n", i + 1, pkmn->name, pkmn->currentHP, pkmn->maxHP, i + 1 == p->currentIndex ? " [aktif]" : "");
            }
        }
        do
        {
            if(!menu(TEAM_SIZE, &choice->selection)){
                return 0;
            }
            if(p->Pokemons[choice->selection -1].currentHP > 0){
                return 1;
            }
            puts("Seçtiğiniz pokemonun canı bitmiş, başka bir pokemon seçin.");
        } while (1);
    }
    do
    {
        if(!readNumbers("Hedef x y: ", 2, &choice->target.x, &choice->target.y)){
            return 0;
        }
        int length = calculateDistance(p->position, choice->target);
        if(length >= 1 && length <= 3 && calculateDistance(p2->position, choice->target) != 0){
            return 1;
        }
        puts("Hedef boş olmalı ve 1-3 adım mesafe içinde olmalı, tekrar deneyin.");
    } while (1);
    
}

static double effectiveness(const Type *attacking, const Type *defending){
    for(int i=0; i<=TYPE_COUNT; ++i){
        if(strcmp(attacking->effects[i].defName, defending->name) == 0){
            return attacking->effects[i].multiplier;
        }
        
    }
    return 1.0;
}

static void nextPokemon(Player *p){
    for(int offset=1; offset < TEAM_SIZE; ++offset){
        int i=(p->currentIndex + offset - 1) % TEAM_SIZE;
        if(p->Pokemons[i].currentHP > 0){
            p->currentIndex = i + 1;
            printf("%s, %s aktif pokemon olarak seçildi.\n", p->name, active(p)->name);
            return;
        }
    }
    p->currentIndex = 0;
}

static int applyDamage(const Player *attacker, Player *defender, int selection, char *event, size_t eventSize){
    const Pokemon *a = active(attacker);
    Pokemon *d = &defender->Pokemons[defender->currentIndex - 1];
    const Move *m = &a->moves[selection - 1];
    int distance = calculateDistance(attacker->position, defender->position);
    if(distance > m->range){
        snprintf(event, eventSize, "%s, %s menzil dışında (%d adım).", a->name, m->name, distance);
        return 0;
    }
    double offense = m->category == Physical ? a->attack : a->spAtk;
    double defense = m->category == Physical ? d->defense : d->spDef;
    double stab = strcmp(m->type.name, a->types[0].name) == 0 || strcmp(m->type.name, a->types[1].name) == 0 ? 1.5 : 1.0;
    double damage = m->power * offense / defense *effectiveness(&m->type, &d->types[0]) *effectiveness(&m->type, &d->types[1]) * stab;
    int lost = damage >= d->currentHP ? d->currentHP : (int)damage;
    d->currentHP -= lost;
    snprintf(event, 96, "%.30s: %.30s (%d HP)%s", a->name, m->name, lost, d->currentHP == 0 ? ", rakip bayildi" : "");
    if(d->currentHP > 0){
        return 0;
    }
    printf("%s, %s bayildi.\n", defender->name, d->name);
    nextPokemon(defender);
    return 1;
}

/*
Bugün battle kısmını bitirmeyi planlıyorum, çünkü artık battle kısmı için gerekli olan fonksiyonları yazdım ve artık battle kısmını bitirebilirim. Sadece aklımdaki round kısmı ve game kısmı kaldı,
ki bunları da pokemon red and blue oyununda olduğu gibi yapacağım. Yani round kısmında oyuncuların seçimlerini alacağım ve sonra sırayla uygulayacağım. Game kısmında ise round kısmını çağıracağım ve oyunu bitireceğim.
round() fonksiyonu ile karışmasın diye round() fonksiyonunu battleRound() olarak değiştireceğim.
*/

static int battleRound(Player *players[2], int number, RoundLog *log){
    Choice choices[2]={0};
    char events[2][100] = {{0}};
    int fainted[2] = {0, 0};
    printf("\nRound %d\n", number);
    printBoard(players[0], players[1]);
    for(int i=0; i<2; ++i){
        int action;
        printf("%s: 1- Saldırı 2- Pokemon değiştir 3- Yürü\n", players[i]->name);
        if(!menu(3, &action)){
            return 0;
        }
        choices[i].action = (Action)action;
    }
    for(int i=0; i<2; ++i){
        if(!chooseDetails(players[i], players[1-i], &choices[i])){
            return 0;
        }
    }
    for(int i=0; i<2; ++i){
        if(choices[i].action == Switch){
            players[i]->currentIndex = choices[i].selection;
            snprintf(events[i], sizeof(events[i]), "%s, %s aktif pokemon olarak seçildi.", players[i]->name, active(players[i])->name);
        }
    }

    int faster = active(players[1])->speed > active(players[0])->speed ? 1 : 0;
    int order[] = {faster, 1 - faster};
    for (int i = 0; i<2; ++i){
        int o = order[i];
        if(choices[o].action != Walk){continue;}
        Position target = choices[o].target;
        if(calculateDistance(target, players[1-o]->position) ==0){
            snprintf(events[o], sizeof(events[o]), "%s: hedef doldu, yürüme iptal edildi.", players[o]->name); 
        }
        else{
            players[o]->position=target;
            snprintf(events[o], sizeof(events[o]), "%s: %s (%d,%d) konumuna yürüyor.", players[o]->name, active(players[o])->name, target.x, target.y   );
        }
    }
    for(int i=0; i<2; ++i){
        int k = order[i];
        if(choices[k].action != Attack){
            continue;    
        }
        if(fainted[k]){
            snprintf(events[k], sizeof(events[k]), "%s: %s bayılma nedeniyle saldırmıyor.", players[k]->name, active(players[k])->name);
        }
        else{
            fainted[1-k] = applyDamage(players[k], players[1-k], choices[k].selection, events[k], sizeof(events[k]));
        }    
    }
    log->roundNumber = number;
    snprintf(log->summary, sizeof(log->summary), "%s\n%s", events[0], events[1]);
    puts(log->summary);
    return 1;
}

int game(Player *first, Player *second){
    Player *players[2] = {first, second};
    RoundLog *history = NULL;
    int rounds = 0, ok = 1;
    while(first -> currentIndex && second->currentIndex){
       RoundLog *grown = NULL;
       if(rounds < INT_MAX && (size_t)rounds + 1 <= SIZE_MAX / sizeof(*history)){
            grown = realloc(history, ((size_t)rounds + 1) * sizeof(*history));
       }
       if(!grown){
            fprintf(stderr, "Hata: hafıza yetersiz.\n");
            ok = 0;
            break;
       }
       history = grown;
        if(!battleRound(players, rounds + 1, &history[rounds])){
            puts("Giriş sona erdi, maç tamamlanmadı.");
            break;
        }
        rounds++;
    }
    if(!first->currentIndex || !second->currentIndex){
        printf("%s kazandı!\n", first->currentIndex ? first->name : second->name);
    }
    puts("Tur geçmişi: ");
    for (int i = 0; i < rounds; i++)
    {
        printf("%d. %s\n", history[i].roundNumber, history[i].summary);
    }
    free(history);
    return ok;
}
    /*
    Bence bu kadar kod bu battle kısmı için yeterli ama uygun görürsem daha fazla fonksiyon eklerim buraya
    */



