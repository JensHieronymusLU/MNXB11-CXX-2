/** Use this main to test exercises. See the example with 'as1.0' below.
 *  You can add all the exercise tests inside the same main.
 *  Don't forget to add includes properly.
 * */

#include "as1.hpp"
#include "as2.hpp"
#include <iostream>

using namespace homework;

int main(void)
{
    //-----------------------------------------------------------------------------
    std::cout << "-------------------------------------------------" << std::endl
              << std::endl;
    //-----------------------------------------------------------------------------
    int i = 1, j = 2, k = 3;

    int *a = &i;
    int *b = &j;
    int *c = &k;

    std::cout << "a = " << *a << ", b = " << *b << ", c = " << *c << std::endl;
    swap_ptr(&i, &j, &k);
    std::cout << "a = " << *a << ", b = " << *b << ", c = " << *c << std::endl
              << std::endl;
    //-----------------------------------------------------------------------------
    std::cout << "-------------------------------------------------" << std::endl
              << std::endl;
    //-----------------------------------------------------------------------------

    UniqueData data{i};
    std::cout << data.get() << " should be " << i << std::endl;
    data.set(j);
    std::cout << data.get() << " should be " << j << std::endl
              << std::endl;
    //-----------------------------------------------------------------------------
    std::cout << "-------------------------------------------------" << std::endl
              << std::endl;
    //-----------------------------------------------------------------------------
    // Testing Knight
    Knight knight{"Jimmy"};
    knight.setWeapon("warhammer");
    std::cout << "Following should be:" << std::endl
              << "Jimmy swings a warhammer" << std::endl;
    knight.attack();
    //-----------------------------------------------------------------------------
    std::cout << std::endl
              << "-------------------------------------------------" << std::endl
              << std::endl;
    //-----------------------------------------------------------------------------
    // Following is chatGPT code to test the Knight.clone() method.
    // Clone the knight
    std::unique_ptr<Entity> clone = knight.clone();

    std::cout << "Following should be:\n"
              << "Jimmy swings a warhammer\n";
    clone->attack();

    // Change the clone’s weapon
    auto *kclone = dynamic_cast<Knight *>(clone.get());
    if (kclone)
    {
        kclone->setWeapon("longsword");
    }

    std::cout << "Following should be:\n"
              << "Jimmy swings a warhammer\n";
    knight.attack();

    std::cout << "Following should be:\n"
              << "Jimmy swings a longsword\n";
    clone->attack();

    // Change the original’s weapon
    knight.setWeapon("mace");

    std::cout << "Following should be:\n"
              << "Jimmy swings a mace\n";
    knight.attack();

    std::cout << "Following should be:\n"
              << "Jimmy swings a longsword\n";
    clone->attack();
    //-----------------------------------------------------------------------------
    std::cout << std::endl
              << "-------------------------------------------------" << std::endl
              << std::endl;
    //-----------------------------------------------------------------------------
    // Testing Sorcerer
    Sorcerer sorc{"James"};
    sorc.setAbility("Ray of Frost");
    std::cout << "Following should be:" << std::endl
              << "James casts a Ray of Frost" << std::endl;
    sorc.attack();
    //-----------------------------------------------------------------------------
    std::cout << std::endl
              << "-------------------------------------------------" << std::endl
              << std::endl;
    //-----------------------------------------------------------------------------

    std::unique_ptr<Entity> clone2 = sorc.clone();

    std::cout << "Following should be:\n"
              << "James casts a Ray of Frost\n";
    clone2->attack();

    auto *kclone2 = dynamic_cast<Sorcerer *>(clone2.get());
    if (kclone2)
    {
        kclone2->setAbility("Acid Splash");
    }

    std::cout << "Following should be:\n"
              << "James casts a Ray of Frost\n";
    sorc.attack();

    std::cout << "Following should be:\n"
              << "James casts a Acid Splash\n";
    clone2->attack();

    sorc.setAbility("Telekinetic Projectile");

    std::cout << "Following should be:\n"
              << "James casts a Telekinetic Projectile\n";
    sorc.attack();

    std::cout << "Following should be:\n"
              << "James casts a Acid Splash\n";
    clone2->attack();
    //-----------------------------------------------------------------------------
    std::cout << std::endl
              << "-------------------------------------------------" << std::endl
              << std::endl;
    //-----------------------------------------------------------------------------
    sorc.setAbility("fireball");
    knight.setWeapon("longsword");
    Duel<Sorcerer, Knight> d{&sorc, &knight};
    auto t = d.fight();
    //-----------------------------------------------------------------------------
    std::cout << std::endl
              << "-------------------------------------------------" << std::endl
              << std::endl;
    return 0;
}
