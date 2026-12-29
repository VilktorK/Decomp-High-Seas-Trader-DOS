/* Part p60F90 of the area game: the ship pictures of the three ship slots, the animation player (PlayAnimation
 * and the frame stream under it), the palette steps of an animation and the two frame decoders. The original is
 * the code at 0x60F90 to 0x62381.
 */
#include <assert.h>
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "hst.h"
#include "disk.h"

/* FUNCTION: HST 0x00060F90 */
void ReloadShipPicture(int shipIndex)
{
    switch (shipIndex) {
    case 0:
        if (g_shipPicture0 != NULL) {
            free(g_shipPicture0);
            g_shipPicture0 = NULL;
        }
        break;
    case 1:
        if (g_shipPicture1 != NULL) {
            free(g_shipPicture1);
            g_shipPicture1 = NULL;
        }
        break;
    case 2:
        if (g_shipPicture2 != NULL) {
            free(g_shipPicture2);
            g_shipPicture2 = NULL;
        }
        break;
    }
    if (g_ships[shipIndex].ratingUnk < 1) {
        switch (shipIndex) {
        case 0:
            if (g_ships[shipIndex].shipType == 0)
                g_shipPicture0 = LoadPartialLbm("flute.lbm", 0x82, NULL);
            if (g_ships[shipIndex].shipType == 1)
                g_shipPicture0 = LoadPartialLbm("corvette.lbm", 0x82, NULL);
            if (g_ships[shipIndex].shipType == 2)
                g_shipPicture0 = LoadPartialLbm("merch.lbm", 0x82, NULL);
            if (g_ships[shipIndex].shipType == 3)
                g_shipPicture0 = LoadPartialLbm("frigate.lbm", 0x82, NULL);
            if (g_ships[shipIndex].shipType == 4)
                g_shipPicture0 = LoadPartialLbm("india.lbm", 0x82, NULL);
            if (g_ships[shipIndex].shipType == 5)
                g_shipPicture0 = LoadPartialLbm("fourth.lbm", 0x82, NULL);
            break;
        case 1:
            if (g_ships[shipIndex].shipType == 0)
                g_shipPicture1 = LoadPartialLbm("flute.lbm", 0x82, NULL);
            if (g_ships[shipIndex].shipType == 1)
                g_shipPicture1 = LoadPartialLbm("corvette.lbm", 0x82, NULL);
            if (g_ships[shipIndex].shipType == 2)
                g_shipPicture1 = LoadPartialLbm("merch.lbm", 0x82, NULL);
            if (g_ships[shipIndex].shipType == 3)
                g_shipPicture1 = LoadPartialLbm("frigate.lbm", 0x82, NULL);
            if (g_ships[shipIndex].shipType == 4)
                g_shipPicture1 = LoadPartialLbm("india.lbm", 0x82, NULL);
            if (g_ships[shipIndex].shipType == 5)
                g_shipPicture1 = LoadPartialLbm("fourth.lbm", 0x82, NULL);
            break;
        case 2:
            if (g_ships[shipIndex].shipType == 0)
                g_shipPicture2 = LoadPartialLbm("flute.lbm", 0x82, NULL);
            if (g_ships[shipIndex].shipType == 1)
                g_shipPicture2 = LoadPartialLbm("corvette.lbm", 0x82, NULL);
            if (g_ships[shipIndex].shipType == 2)
                g_shipPicture2 = LoadPartialLbm("merch.lbm", 0x82, NULL);
            if (g_ships[shipIndex].shipType == 3)
                g_shipPicture2 = LoadPartialLbm("frigate.lbm", 0x82, NULL);
            if (g_ships[shipIndex].shipType == 4)
                g_shipPicture2 = LoadPartialLbm("india.lbm", 0x82, NULL);
            if (g_ships[shipIndex].shipType == 5)
                g_shipPicture2 = LoadPartialLbm("fourth.lbm", 0x82, NULL);
            break;
        }
    } else {
        switch (shipIndex) {
        case 0:
            if (g_ships[shipIndex].shipType == 0)
                g_shipPicture0 = LoadPartialLbm("flute1.lbm", 0x82, NULL);
            if (g_ships[shipIndex].shipType == 1)
                g_shipPicture0 = LoadPartialLbm("corv1.lbm", 0x82, NULL);
            if (g_ships[shipIndex].shipType == 2)
                g_shipPicture0 = LoadPartialLbm("merch1.lbm", 0x82, NULL);
            if (g_ships[shipIndex].shipType == 3)
                g_shipPicture0 = LoadPartialLbm("frigate1.lbm", 0x82, NULL);
            if (g_ships[shipIndex].shipType == 4)
                g_shipPicture0 = LoadPartialLbm("india1.lbm", 0x82, NULL);
            if (g_ships[shipIndex].shipType == 5)
                g_shipPicture0 = LoadPartialLbm("4thfin.lbm", 0x82, NULL);
            break;
        case 1:
            if (g_ships[shipIndex].shipType == 0)
                g_shipPicture1 = LoadPartialLbm("flute1.lbm", 0x82, NULL);
            if (g_ships[shipIndex].shipType == 1)
                g_shipPicture1 = LoadPartialLbm("corv1.lbm", 0x82, NULL);
            if (g_ships[shipIndex].shipType == 2)
                g_shipPicture1 = LoadPartialLbm("merch1.lbm", 0x82, NULL);
            if (g_ships[shipIndex].shipType == 3)
                g_shipPicture1 = LoadPartialLbm("frigate1.lbm", 0x82, NULL);
            if (g_ships[shipIndex].shipType == 4)
                g_shipPicture1 = LoadPartialLbm("india1.lbm", 0x82, NULL);
            if (g_ships[shipIndex].shipType == 5)
                g_shipPicture1 = LoadPartialLbm("4thfin.lbm", 0x82, NULL);
            break;
        case 2:
            if (g_ships[shipIndex].shipType == 0)
                g_shipPicture2 = LoadPartialLbm("flute1.lbm", 0x82, NULL);
            if (g_ships[shipIndex].shipType == 1)
                g_shipPicture2 = LoadPartialLbm("corv1.lbm", 0x82, NULL);
            if (g_ships[shipIndex].shipType == 2)
                g_shipPicture2 = LoadPartialLbm("merch1.lbm", 0x82, NULL);
            if (g_ships[shipIndex].shipType == 3)
                g_shipPicture2 = LoadPartialLbm("frigate1.lbm", 0x82, NULL);
            if (g_ships[shipIndex].shipType == 4)
                g_shipPicture2 = LoadPartialLbm("india1.lbm", 0x82, NULL);
            if (g_ships[shipIndex].shipType == 5)
                g_shipPicture2 = LoadPartialLbm("4thfin.lbm", 0x82, NULL);
            break;
        }
    }
}
