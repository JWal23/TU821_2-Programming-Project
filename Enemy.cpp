#include <iostream>
#include <windows.h>

#include "Enemy.h"
#include "HealthBar.h"
#include "AtkBar.h"
#include "narrative.h"
#include "Player.h"

using namespace std;

int Enemy::turnBasedCombat(Inventory &inventory, Player &player)
{
    Narrative nar;
    AtkBar bar;
    // creating local ammo and damage.
    // creating starting ammo (stays constant once set at start of combat) to reload with later.
    int amo = 0;
    int strtAmo = 0;
    int dmg = 0;
    system("cls");

    nar.typingText("Entering Bossfight!\nKill ", 1);
    nar.typingText(getBaddyName(), 1);
    nar.typingText("!\n", 1);
    nar.typingText("They have ", 1);
    std::cout << getBaddyHp();
    nar.typingText(" hp.\n", 1);

    GunsNArmour *weapon = inventory.items[0];
    GunsNArmour *armour = inventory.items[1];
    if (armour == nullptr)
        player.setXtraHp(0);
    else
        player.setXtraHp(armour->getBonusHp());

    if (weapon == nullptr)
    {
        nar.typingText("\nYou need to select a weapon before fighting!\n", 1);
        return -1;
    }

    amo = weapon->getAmmo();
    strtAmo = amo;
    dmg = weapon->getDamage();

    // can add healthbar etc later, and also armour...
    // and consumable...
    while (baddyHp > 0)
    {
        nar.typingText(player.getUser(), 1);
        nar.typingText(" is on ", 1);
        cout << player.getHp();
        nar.typingText(" hp", 1);
        nar.cont_clr();
        nar.typingText("What would you like to do?\n1. Shoot \n2. Reload\n3. Dodge", 1);
        // Dodge will probably be changed to use consumable...
        char choice = _getch();
        switch (choice)
        {
        case ('1'):
            if (amo == 0)
            {
                system("cls");
                nar.typingText("You must reload before you can shoot!\nReloading for you and skipping turn.", 1);
                reload(&amo, strtAmo);
                //add an if for whether paul is dead or not...
                baddysGo(getDifficulty(), inventory, player, armour);
                choice = 2;
            }
            else
            {
                system("cls");
                nar.typingText("Shooting your ", 1);
                nar.typingText(weapon->getName(), 1);
                std::cout << "\n";
                if (eCtr == 0)
                {
                    nar.typingText("You must hit Enter or Space-Bar in the attack bracket 3 times to deal damage!\nGet ready!\n", 1);
                    eCtr++;
                }
                nar.cont_clr();
                std::cout << "3, ";
                Sleep(1000);
                std::cout << "2, ";
                Sleep(1000);
                std::cout << "1, ";
                Sleep(1000);
                std::cout << "Begin!";
                Sleep(1000);
                system("cls");

                if (bar.initAttkBar())
                {
                    amo--;
                    baddyHp = baddyHp - dmg;
                    if (baddyHp < 0)
                        baddyHp = 0;
                    nar.typingText("You dealt ", 1);
                    std::cout << dmg;
                    nar.typingText(" damage to ", 1);
                    nar.typingText(getBaddyName(), 1);
                    nar.typingText(", they are now on ", 1);
                    std::cout << baddyHp;
                    nar.typingText(" hp", 1);
                    nar.cont_clr();
                    baddysGo(getDifficulty(), inventory, player, armour);
                    // bad guys turn
                }
                else
                {
                    baddysGo(getDifficulty(), inventory, player, armour);
                    // bad guys turn
                }
            }
            break;
        case ('2'):
            if (amo == strtAmo)
            {
                nar.typingText("\nYour ammo is already full!\n", 1);
                std::cout << amo << "/" << strtAmo << " ammo" << "\n";
                nar.cont_clr();
                continue;
            }
            reload(&amo, strtAmo);
            baddysGo(getDifficulty(), inventory, player, armour);
            // bad guy go
            break;
        case ('3'):
            nar.typingText("\nYou dodge!\n", 1);
            // dodge or somehting;
            break;
        }
    }

    // give good loot option
    nar.typingText("\nCongrats you killed ", 5);
    std::cout << getBaddyName() << "!" << std::endl;
    return 0;
}

void Enemy::baddysGo(int dif, Inventory &inventory, Player &player, GunsNArmour *armour)
{
    Narrative nar;
    int damageToDeal;
    // int damageDoer = (rand() % 5) + 1; //old idea, didnt work correct
    if (dif == 1)
        damageToDeal = (rand() % (dif * 2)); // will scale with difficulty (minimum 1 max 10 damage)

    else
        damageToDeal = (rand() % (dif * 2)) + 1; // will scale with difficulty (minimum 1 max 10 damage)

    nar.typingText(getBaddyName(), 1);
    nar.typingText("'s go!\n", 1);
    // make animation of some kind
    if (damageToDeal != 0)
    {
        // this for extra health
        if (player.getXtraHp() > 0)
        {
            int absorbedDmg;
            if (damageToDeal <= player.getXtraHp())
                absorbedDmg = damageToDeal;
            else
                absorbedDmg = player.getXtraHp();

            player.setXtraHp(player.getXtraHp() - absorbedDmg); // 2-3
            if (player.getXtraHp() <= 0)
            {
                player.setXtraHp(0);
                nar.typingText("Your ", 1);
                nar.typingText(armour->getName(), 1);
                nar.typingText(" broke!\n", 1);
                inventory.items[1] = nullptr;
            }
            damageToDeal -= absorbedDmg;
            nar.typingText("You absorbed ", 1);
            cout << absorbedDmg;
            nar.typingText(" damage, thanks to your ", 1);
            nar.typingText(armour->getName(), 1);
            cout << endl;
        }
        //   this is for regular hp...
        if (player.getXtraHp() <= 0 && damageToDeal > 0)
        {
            // switch (damageDoer)
            // {
            // case (1):
            player.setHp(player.getHp() - damageToDeal);
            //     break;

            // case (2):
            //     player.setHp(player.getHp() - damageToDeal);
            //     break;

            // case (3):
            //     player.setHp(player.getHp() - damageToDeal);
            //     break;

            // case (4):
            //     player.setHp(player.getHp() - damageToDeal);
            //     break;

            // case (5):
            //     player.setHp(player.getHp() - damageToDeal);
            //     break;
            // }
        }
    }
    if (player.getHp() < 0)
        player.setHp(0);
    if (damageToDeal > 0)
    {
        cout << "\n";
        nar.typingText(player.getUser(), 1);
        nar.typingText(" took ", 1);
        cout << damageToDeal;
        nar.typingText(" hp damage from ", 1);
        nar.typingText(getBaddyName(), 1);
        cout << endl;
    }
    else
    {
        nar.typingText("Luckily you took no hp damage!", 1);
        // Sleep(100);
        nar.typingText("\nYet.", 100);
    }
    if (player.getHp() == 0)
    {
        nar.typingText("You died :(", 20);
        abort();
    }

    nar.cont_clr();
}

Enemy::Enemy(int eHp, std::string name, int difficulty, Inventory &inventory, Player &player)
{
    setBaddyHp(eHp);
    setBaddyName(name);
    setDifficulty(difficulty);
    turnBasedCombat(inventory, player);
}

void Enemy::reload(int *ammos, int maxAmmos)
{
    Narrative nar;
    std::cout << std::endl;
    std::cout << *ammos << "/" << maxAmmos << " ammo" << "\n";
    *ammos = maxAmmos;
    nar.typingText("Has been reloaded to full \n", 1);
    std::cout << *ammos << "/" << maxAmmos << " ammo" << "\n";
    nar.cont_clr();
}