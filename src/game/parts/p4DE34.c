/* Part p4DE34 of the area game: the release of the crew of one battery side (ReleaseBatteryCrewUnk). */
#include "hst.h"

/* FUNCTION: HST 0x0004DE34 */
int ReleaseBatteryCrewUnk(char shipIndex, int crew)
{
    char i;
    int product;

    if (g_batterySideUnk == 0) {
        for (i = 0; i < 4; i++) {
            if (g_ships[shipIndex].batteries[i].manned != 0) {
                g_ships[shipIndex].batteries[i].manned = 0;
                product = g_ships[shipIndex].batteries[i].gunCount
                    * g_cannonTypes[g_ships[shipIndex].batteries[i].cannonTypeUnk].classByte18Unk;
                crew += product;
                g_ships[shipIndex].gunCrewUnk -= product;
                break;
            }
        }
    } else {
        for (i = 4; i < 8; i++) {
            if (g_ships[shipIndex].batteries[i].manned != 0) {
                g_ships[shipIndex].batteries[i].manned = 0;
                product = g_ships[shipIndex].batteries[i].gunCount
                    * g_cannonTypes[g_ships[shipIndex].batteries[i].cannonTypeUnk].classByte18Unk;
                crew += product;
                g_ships[shipIndex].gunCrewUnk -= product;
                break;
            }
        }
    }
    g_batterySideUnk = 1 - g_batterySideUnk;
    return crew;
}
