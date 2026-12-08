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

    nar.typingText("Entering the fight!\nDefeat ", 1);
    nar.typingText(getBaddyName(), 1);
    nar.typingText("!\nThey have ", 1);
    std::cout << getBaddyHp();
    nar.typingText(" HP.\n", 1);

    GunsNArmour *weapon = inventory.getEquippedItem(0);
    GunsNArmour *armour = inventory.getEquippedItem(1);
    if (armour == nullptr)
        player.setXtraHp(0);
    else
        player.setXtraHp(armour->getBonusHp());

    if (weapon == nullptr)
    {
        nar.typingText("You need to equip a weapon before fighting.\n", 1);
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
        nar.typingText(" is at ", 1);
        cout << player.getHp();
        nar.typingText(" HP", 1);
        if (player.getXtraHp() > 0)
        {
            nar.typingText(" and ", 1);
            cout << player.getXtraHp();
            nar.typingText(" armour HP", 1);
        }

        nar.typingText(". Ammo: ", 1);
        cout << amo;
        nar.typingText(".\n", 1);
        nar.cont_clr();
        nar.typingText("Choose an action:\n1. Shoot\n2. Reload\n3. Dodge\n", 1);
        // Dodge will probably be changed to use consumable...
        char choice = _getch();
        switch (choice)
        {
        case ('1'):
            if (amo == 0)
            {
                system("cls");
                nar.typingText("You must reload before you can shoot.\nReloading and skipping your turn.", 1);
                reload(&amo, strtAmo);
                // add an if for whether paul is dead or not...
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
                    nar.typingText("Press Enter or Space three times when the cursor is in an attack zone to deal damage.\nGet ready!\n", 1);
                    eCtr++;
                }
                nar.cont_clr();
                // std::cout << "3, ";
                // Sleep(1000);
                // std::cout << "2, ";
                // Sleep(1000);
                // std::cout << "1, ";
                // Sleep(1000);
                // std::cout << "Begin!";
                // Sleep(1000);
                // system("cls");
                //encountered error with countown, if a key was input too early, it would
                //still register an input.
                
                amo--;
                if (bar.initAttkBar())
                {
                    baddyHp = baddyHp - dmg;
                    if (baddyHp < 0)
                        baddyHp = 0;
                    nar.typingText("You dealt ", 1);
                    std::cout << dmg;
                    nar.typingText(" damage to ", 1);
                    nar.typingText(getBaddyName(), 1);
                    nar.typingText(". They are now at ", 1);
                    std::cout << baddyHp;
                    nar.typingText(" HP.", 1);
                    nar.cont_clr();
                    if (getBaddyHp() > 0)
                    {
                        baddysGo(getDifficulty(), inventory, player, armour);
                        // bad guys turn
                    }
                    else
                        break;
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
                nar.typingText("Your ammo is already full.\n", 1);
                std::cout << amo << "/" << strtAmo << " ammo\n";
                nar.cont_clr();
                continue;
            }
            reload(&amo, strtAmo);
            baddysGo(getDifficulty(), inventory, player, armour);
            // bad guy go
            break;
        case ('3'):
            nar.typingText("You dodge!\n", 1);
            // dodge or somehting;
            break;
        }
    }

    // give good loot option
    player.setHp(5);
    nar.typingText("Congratulations, you defeated ", 5);
    std::cout << getBaddyName() << "!" << std::endl;
    return 0;
}

void Enemy::baddysGo(int dif, Inventory &inventory, Player &player, GunsNArmour *armour)
{
    Narrative nar;
    int damageToDeal;
    // int damageDoer = (rand() % 5) + 1; //old idea, didnt work correct
    if (dif == 1)
        damageToDeal = (rand() % (dif * 2)); // will scale with difficulty (minimum 0 max 2 damage)
    else
        damageToDeal = rand() % (dif + 1) + 1; // will scale with difficulty (minimum 1 max 6 damage)

    nar.typingText(getBaddyName(), 1);
    nar.typingText("'s turn!\n", 1);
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
                inventory.setEquippedItem(1, nullptr);
                inventory.changeACtr(-1);
            }
            damageToDeal -= absorbedDmg;
            nar.typingText("You absorbed ", 1);
            cout << absorbedDmg;
            nar.typingText(" damage thanks to your ", 1);
            nar.typingText(armour->getName(), 1);
            cout << endl;
        }
        //   this is for regular hp...
        if (player.getXtraHp() <= 0 && damageToDeal > 0)
        {
            player.setHp(player.getHp() - damageToDeal);
        }
    }
    if (player.getHp() < 0)
        player.setHp(0);
    if (damageToDeal > 0)
    {
        nar.typingText(player.getUser(), 1);
        nar.typingText(" took ", 1);
        cout << damageToDeal;
        nar.typingText(" HP damage from ", 1);
        nar.typingText(getBaddyName(), 1);
        cout << endl;
    }
    else
    {
        nar.typingText("Luckily, you took no HP damage.",1);
        nar.typingText("\nYet.", 100);
    }
    if (player.getHp() == 0)
    {
        nar.typingText("You died. :(", 20);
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
    *ammos = maxAmmos;
    nar.typingText("Reloaded to full capacity.\n", 1);
    std::cout << *ammos << "/" << maxAmmos << " ammo\n";
    nar.cont_clr();
}