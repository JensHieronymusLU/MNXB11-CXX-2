/** Use this main to test exercises. See the example with 'as1.0' below.
 *  You can add all the exercise tests inside the same main.
 *  Don't forget to add includes properly.
 * */

#include "as1.hpp"
#include <iostream>

using namespace homework;

int main(void)
{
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

    return 0;
}
