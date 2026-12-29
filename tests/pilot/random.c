#include <stdlib.h>

/* FUNCTION: HST 0x00032624 */
int RandomBelow(unsigned int limit)
{
    if (limit != 0)
        return rand() % limit;
    return 0;
}
