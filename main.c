#include <stdio.h>
#include <stdbool.h>
#include <time.h>
#include <unistd.h>
#include <stdlib.h>

int ai(int x, int y);
void statroll(int x, int y);
int mainpath(int HP, int ARMOR, int wins);
int barbarian1(int HP, int ARMOR, int wins);
int lion1(int HP, int ARMOR, int wins);
int giant1(int HP, int ARMOR, int wins);
int knight1(int HP, int ARMOR, int wins);

typedef enum{
    HP, ARMOR
}stats;
typedef struct{
    int enemyHp;
    int armorShield;
}extras;


int main(){
    srand(time(NULL));
    bool run = true;
    const int max = 20;
    const int min = 10;
    char choice;
    int wins = 0;


    do{
        stats HP = ai(min, max);
        stats ARMOR = ai(0, 2);
        printf("*** Welcome to the arena ***\n\n");
        sleep(3);
        printf("wins: %d\n", wins);

    
        printf("Here are your attacks: 1.sword slash- 3dmg(3 uses), 2.axe chop- 5dmg(2 uses), 3.hammer bash- 8dmg(1 use)\n");
        statroll(HP, ARMOR);
        wins = mainpath(HP, ARMOR, wins);
    }while(run);
}

//for utility
int ai(int x, int y){
    return (rand() % (y - x + 1)) + x;
}
void statroll(int x, int y){
    printf("Here are your stats:\n");
    printf("HP: %d\n", x);
    printf("ARMOR: %d\n\n", y);
}

//character path
int mainpath(int HP, int ARMOR, int wins){
    int choice;
    int encounter = ai(1, 100);
    switch(encounter){
        case 1 ... 30:
            printf("A Barbarian enters the arena...\n");
            sleep(3);
            return barbarian1(HP, ARMOR, wins);
            break;
        case 31 ... 60:
            printf("A great lion enters the arena...\n");
            sleep(3);
            return lion1(HP, ARMOR, wins);
            break;
        case 61 ... 85:
            printf("An armored knight enters the arena...\n");
            sleep(3);
            return knight1(HP, ARMOR, wins);
            break;
        case 86 ... 100:
            if(wins < 3){
                printf("at least three wins are needed for this battle\n");
                sleep(2);
            }
            else{
                printf("A towering giant comes crashing into the arena, after killing its handlers...\n");
                sleep(3);
                return giant1(HP, ARMOR, wins);
            }


    }
    return wins;
}

//enemies 
int barbarian1(int HP, int ARMOR, int wins){
    extras barbarian = {ai(10, 13)};
    int attackchoice; 
    int attacksleft[] = {3, 2, 1};
    char attacks[][100] = {"sword slash-3dmg", "axe chop-5dmg", "hammer bash-8dmg"};
    bool run = true;

    while(HP > 0){
        barbarian.armorShield = ai(1, 2);
        int barbarianattack = ai(2, 8);
        HP -= (barbarianattack - ARMOR);
        printf("Barbarian deals %d damage, %d damage negated from armor.\n", barbarianattack, ARMOR);
        printf("HP remaining: %d\n\n", HP);
        sleep(1);
        if(HP <= 0){
            printf("you lose\n");
            break;
        }
        printf("Your turn, here are your attacks left:\n");
        for(int i = 0; i < 3; i++){
            printf("%d. %s: %d attacks left\n", i+1, attacks[i], attacksleft[i]);
        }
        printf("\n");
        printf("enter number for your attack(4 to exit): ");
        scanf("%d", &attackchoice);
        switch(attackchoice){
            case 1: 
                if(attacksleft[0] == 0){
                    printf("none left\n");
                    continue;
                }
                else{
                    barbarian.enemyHp -= (3 - barbarian.armorShield);
                    attacksleft[0] -= 1;
                    printf("barbarian blocked %d damage from sword slash with his shield.\n", barbarian.armorShield);
                    printf("barbarian HP remaining: %d\n\n", barbarian.enemyHp);
                    sleep(2);
                }
                break;
            case 2:
                if(attacksleft[1] == 0){
                    printf("none left\n");
                    continue;
                }
                else{
                    barbarian.enemyHp -= (5 - barbarian.armorShield);
                    attacksleft[1] -= 1;
                    printf("barbarian blocked %d damage from axe chop with his shield.\n", barbarian.armorShield);
                    printf("barbarian HP remaining: %d\n\n", barbarian.enemyHp);
                    sleep(2);
                }
                break;
            case 3:
                if(attacksleft[2] == 0){
                    printf("none left\n");
                    continue;
                }
                else{
                    barbarian.enemyHp -= (8 - barbarian.armorShield);
                    attacksleft[2] -= 1;
                    printf("barbarian blocked %d damage from hammer bash with his shield.\n", barbarian.armorShield);
                    printf("barbarian HP remaining: %d\n\n", barbarian.enemyHp);
                    sleep(2);
                }
                break;
            case 4:
                printf("Exiting...\n");
                exit(EXIT_SUCCESS);
            default:
                printf("not an option\n");
        }
        if(barbarian.enemyHp <= 0){
            wins += 1;
            printf("*** YOU WIN ***\n");
            break;
        }
    }
    return wins;

}

int lion1(int HP, int ARMOR, int wins){
    extras lion = {ai(5, 9), ai(0, 1)};
    int attackchoice; 
    int attacksleft[] = {3, 2, 1};
    char attacks[][100] = {"sword slash-3dmg", "axe chop-5dmg", "hammer bash-8dmg"};
    bool run = true;

    while(HP > 0){
        int lionattack = ai(4, 15);
        HP -= (lionattack - ARMOR);
        printf("lion deals %d damage, %d damage negated by armor.\n", lionattack, ARMOR);
        printf("HP remaining: %d\n\n", HP);
        sleep(1);
        if(HP <= 0){
            printf("you lose\n");
            break;
        }
        printf("Your turn, here are your attacks left:\n");
        for(int i = 0; i < 3; i++){
            printf("%d. %s: %d attacks left\n", i+1, attacks[i], attacksleft[i]);
        }
        printf("\n");
        printf("enter number for your attack(4 to exit): ");
        scanf("%d", &attackchoice);
        switch(attackchoice){
            case 1: 
                if(attacksleft[0] == 0){
                    printf("none left\n");
                    continue;
                }
                else{
                    lion.enemyHp -= (3 - lion.armorShield);
                    attacksleft[0] -= 1;
                    printf("lion negated %d damage from sword slash with his pelt.\n", lion.armorShield);
                    printf("lion HP remaining: %d\n\n", lion.enemyHp);
                    sleep(2);
                }
                break;
            case 2:
                if(attacksleft[1] == 0){
                    printf("none left\n");
                    continue;
                }
                else{
                    lion.enemyHp -= (5 - lion.armorShield);
                    attacksleft[1] -= 1;
                    printf("lion negated %d damage from axe chop with his pelt.\n", lion.armorShield);
                    printf("lion HP remaining: %d\n\n", lion.enemyHp);
                    sleep(2);
                }
                break;
            case 3:
                if(attacksleft[2] == 0){
                    printf("none left\n");
                    continue;
                }
                else{
                    lion.enemyHp -= (8 - lion.armorShield);
                    attacksleft[2] -= 1;
                    printf("lion negated %d damage from hammer bash with his pelt.\n", lion.armorShield);
                    printf("lion HP remaining: %d\n\n", lion.enemyHp);
                    sleep(2);
                }
                break;
            case 4:
                printf("Exiting...\n");
                exit(EXIT_SUCCESS);
            default:
                printf("not an option\n");
        }
        if(lion.enemyHp <= 0){
            wins += 1;
            printf("*** YOU WIN ***\n");
            break;
        }
    }
    return wins;
}

int giant1(int HP, int ARMOR, int wins){
    extras giant = {ai(17, 23), ai(1, 3)};
    int attackchoice; 
    int attacksleft[] = {4, 3, 2};
    char attacks[][100] = {"sword slash-3dmg", "axe chop-5dmg", "hammer bash-8dmg"};
    bool run = true;

    while(HP > 0){
        int giantattack = ai(3, 9);
        HP -= (giantattack - ARMOR);
        printf("Giant deals %d damage, %d damage negated by armor.\n", giantattack, ARMOR);
        printf("HP remaining: %d\n\n", HP);
        sleep(1);
        if(HP <= 0){
            printf("you lose\n");
            break;
        }
        printf("Your turn, here are your attacks left:\n");
        for(int i = 0; i < 3; i++){
            printf("%d. %s: %d attacks left(+ 1 each because of bossfight)\n", i+1, attacks[i], attacksleft[i]);
        }
        printf("\n");
        printf("enter number for your attack(4 to exit): ");
        scanf("%d", &attackchoice);
        switch(attackchoice){
            case 1: 
                if(attacksleft[0] == 0){
                    printf("none left\n");
                    continue;
                }
                else{
                    giant.enemyHp -= (3 - giant.armorShield);
                    attacksleft[0] -= 1;
                    printf("giant negated %d damage from sword slash with his armor.\n", giant.armorShield);
                    printf("giant HP remaining: %d\n\n", giant.enemyHp);
                    sleep(2);
                }
                break;
            case 2:
                if(attacksleft[1] == 0){
                    printf("none left\n");
                    continue;
                }
                else{
                    giant.enemyHp -= (5 - giant.armorShield);
                    attacksleft[1] -= 1;
                    printf("giant negated %d damage from axe chop with his armor.\n", giant.armorShield);
                    printf("giant HP remaining: %d\n\n", giant.enemyHp);
                    sleep(2);
                }
                break;
            case 3:
                if(attacksleft[2] == 0){
                    printf("none left\n");
                    continue;
                }
                else{
                    giant.enemyHp -= (8 - giant.armorShield);
                    attacksleft[2] -= 1;
                    printf("giant negated %d damage from hammer bash with his armor.\n", giant.armorShield);
                    printf("giant HP remaining: %d\n\n", giant.enemyHp);
                    sleep(2);
                }
                break;
            case 4:
                printf("Exiting...\n");
                exit(EXIT_SUCCESS);
            default:
                printf("not an option\n");
        }
        if(giant.enemyHp <= 0){
            wins += 1;
            printf("*** YOU WIN ***\n");
            break;
        }
    }
    return wins;
}


int knight1(int HP, int ARMOR, int wins){
    extras knight = {ai(18, 20)};
    int attackchoice; 
    int attacksleft[] = {3, 2, 2};
    char attacks[][100] = {"sword slash-3dmg", "axe chop-5dmg", "hammer bash-8dmg(plus 1 due to tough foe)"};
    bool run = true;

    while(HP > 0){
        knight.armorShield = ai(1, 3);
        int knightattack = ai(2, 3);
        HP -= (knightattack - ARMOR);
        printf("knight deals %d damage, %d damage negated by armor.\n", knightattack, ARMOR);
        printf("HP remaining: %d\n\n", HP);
        sleep(1);
        if(HP <= 0){
            printf("you lose\n");
            break;
        }
        printf("Your turn, here are your attacks left:\n");
        for(int i = 0; i < 3; i++){
            printf("%d. %s: %d attacks left\n", i+1, attacks[i], attacksleft[i]);
        }
        printf("\n");
        printf("enter number for your attack(4 to exit): ");
        scanf("%d", &attackchoice);
        switch(attackchoice){
            case 1: 
                if(attacksleft[0] == 0){
                    printf("none left\n");
                    continue;
                }
                else{
                    knight.enemyHp -= (3 - knight.armorShield);
                    attacksleft[0] -= 1;
                    printf("knight negated %d damage from sword slash with his armor.\n", knight.armorShield);
                    printf("knight HP remaining: %d\n\n", knight.enemyHp);
                    sleep(2);
                }
                break;
            case 2:
                if(attacksleft[1] == 0){
                    printf("none left\n");
                    continue;
                }
                else{
                    knight.enemyHp -= (5 - knight.armorShield);
                    attacksleft[1] -= 1;
                    printf("knight negated %d damage from axe chop with his armor.\n", knight.armorShield);
                    printf("knight HP remaining: %d\n\n", knight.enemyHp);
                    sleep(2);
                }
                break;
            case 3:
                if(attacksleft[2] == 0){
                    printf("none left\n");
                    continue;
                }
                else{
                    knight.enemyHp -= (8 - knight.armorShield);
                    attacksleft[2] -= 1;
                    printf("knight negated %d damage from hammer bash with his armor.\n", knight.armorShield);
                    printf("knight HP remaining: %d\n\n", knight.enemyHp);
                    sleep(2);
                }
                break;
            case 4:
                printf("Exiting...\n");
                exit(EXIT_SUCCESS);
            default:
                printf("not an option\n");
        }
        if(knight.enemyHp <= 0){
            wins += 1;
            printf("*** YOU WIN ***\n");
            break;
        }
    }
    return wins;
}
