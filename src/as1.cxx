#include "as1.hpp"

namespace homework
{

    void swap_ptr(int *a, int *b, int *c)
    {
        int temp{*a};
        *a = *b;
        *b = *c;
        *c = temp;
        return;
    }

}; // namespace homework
