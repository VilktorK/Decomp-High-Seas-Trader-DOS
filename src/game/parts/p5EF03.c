/* Part p5EF03 of the area game: the crew and the ship's accounts at sea and in port. The mutiny and unpaid wage
 * screens, the payment of the crew, the monthly crew turn (food, water and rum, desertion, health and morale), the
 * mutiny roll, the tax collector and the monthly tax. The original is the code at 0x5EF03 to 0x600F0 (unit u5DB71).
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "hst.h"

/* FUNCTION: HST 0x0005EF03 */
void ShowMutiny(void)
{
    FadeOutPalette(0);
    LoadPaletteFile(g_palette, "plank.pal");
    LoadLbm("plank.lbm", g_drawSurface, NULL);
    ShowSurface(g_drawSurface);
    DrawText("Unable to bear the inhumane condition aboard", g_textFont, g_drawSurface, 12, 132, NULL, 0);
    DrawText("ship, your crew surrounds you. The mutineers", g_textFont, g_drawSurface, 12, 142, NULL, 0);
    DrawText("take over the ship!", g_textFont, g_drawSurface, 12, 152, NULL, 0);
    FadeInPalette(g_palette, 0);
    PlayDigiClip("pv25.raw", g_player.nation);
    WaitForCombatDoneButton(0x88, 0xac);
    CloseSoundStream();
}

/* FUNCTION: HST 0x0005EFE1 */
void WarnUnpaidWages(void)
{
    DrawPanel(0, 0, 20, 6, 1);
    DrawText("Nervously, you announce to your crew that you", g_messageArea, g_drawSurface, 10, 10, NULL, 0);
    DrawText("do not have enough gold to pay their wages", g_messageArea, g_drawSurface, 10, 20, NULL, 0);
    DrawText("for the past month.", g_messageArea, g_drawSurface, 10, 30, NULL, 0);
    DrawText("This does not bode well, and you should pay", g_messageArea, g_drawSurface, 10, 50, NULL, 0);
    DrawText("them back the next time you hit land.", g_messageArea, g_drawSurface, 10, 60, NULL, 0);
    PlayDigiClip("pv37.raw", g_player.nation);
    WaitForDoneButton(0x88, 0x46);
    CloseSoundStream();
}

/* FUNCTION: HST 0x0005F0CA */
void WarnUnchartedWaters(void)
{
    DrawPanel(0, 0, 20, 5, 1);
    DrawText("Captain, do you know where you're going?", g_messageArea, g_drawSurface, 10, 10, NULL, 0);
    DrawText("The crew thinks it unwise to traverse uncharted", g_messageArea, g_drawSurface, 10, 20, NULL, 0);
    DrawText("waters.", g_messageArea, g_drawSurface, 10, 30, NULL, 0);
    PlayDigiClip("pv49.raw", g_player.nation);
    WaitForDoneButton(0x88, 0x28);
    CloseSoundStream();
}

/* FUNCTION: HST 0x0005F16C */
void WarnShortCrewForSails(void)
{
    DrawPanel(0, 10, 20, 4, 1);
    DrawText("We don't have enough crew to raise full", g_messageArea, g_drawSurface, 10, 16, NULL, 0);
    DrawText("sails!", g_messageArea, g_drawSurface, 10, 26, NULL, 0);
    WaitForDoneButton(0x88, 0x1e);
}

/* FUNCTION: HST 0x0005F1E6 */
void PayCrewWages(void)
{
    int wages;

    /* UpdateCrewTurn, which runs next, reads a stack slot that it never set (0x5F3C6). It holds what the events of the turn
     * left there (RollEventSlot and the functions behind it), unless one of the messages below comes: WarnUnpaidWages saves
     * ECX there, which is 12, the divisor below, or the 0 of the morale. The message of the paid wages leaves a pointer,
     * which is far more than any crew. */
    wages = (g_player.sailorCount * g_player.sailorWageRate) / 12;
    wages = wages + (g_player.soldierCount * g_player.soldierWageRate) / 12;
    wages = wages + (g_player.apprenticeCount * g_player.apprenticeWageRate) / 12;
    wages = wages + g_player.helmsmanWage / 12;
    g_ledgers[0].expense5Unk += wages;
    g_player.gold -= wages;
    if (g_player.gold < 0) {
        HW_LEAVE(g_leftCrewTotal, g_inVoyageLeg != 0 ? g_leftCrewTotal : g_player.morale < 5 ? 0 : 12);
        g_player.morale -= 5;
        if (g_player.morale < 0)
            g_player.morale = 0;
        g_player.wagesOwed = labs(g_player.gold);
        g_ledgers[0].expense5Unk -= g_player.wagesOwed;
        g_player.gold = 0;
        if (g_inVoyageLeg == 0) {
            WarnUnpaidWages();
        } else {
            g_voyageEvent = 0x69;
            g_voyageStop = 1;
        }
    }
    if (g_player.wagesOwed > 0 && g_player.wagesOwed <= g_player.gold) {
        if (g_inVoyageLeg == 0) {
            DrawPanel(0, 0, 20, 3, 1);
            DrawText("Now that you can afford them, you pay the", g_messageArea, g_drawSurface, 10, 10, NULL, 0);
            DrawText("wages you owe your crew.", g_messageArea, g_drawSurface, 10, 20, NULL, 0);
            WaitForDoneButton(200, 20);
            HW_LEAVE(g_leftCrewTotal, 0x411F42);
        }
        g_ledgers[0].expense5Unk += g_player.wagesOwed;
        g_player.gold -= g_player.wagesOwed;
        g_player.wagesOwed = 0;
        g_player.morale += 3;
        if (g_player.morale > 100)
            g_player.morale = 100;
    }
}

/* FUNCTION: HST 0x0005F389 */
void UpdateCrewTurn(void)
{
    int i;
    int count;
    int total;
    float factor;

    /* total is not set before the first block: the original reads what an earlier call left on the stack. */
    HW_LEFT(total, g_leftCrewTotal);
    if (g_player.waterRation == 0) {
        factor = (RandomBelow(6) + 10) * 0.01;
        count = total * factor;
        i = 0;
        while (i < count) {
            switch (RandomBelow(3)) {
            case 0:
                if (g_player.sailorCount > 0) {
                    g_player.sailorCount--;
                    i++;
                }
                break;
            case 1:
                if (g_player.soldierCount > 0) {
                    g_player.soldierCount--;
                    i++;
                }
                break;
            case 2:
                if (g_player.apprenticeCount > 0) {
                    g_player.apprenticeCount--;
                    i++;
                }
                break;
            }
            if (g_player.sailorCount + g_player.soldierCount + g_player.apprenticeCount < 1)
                break;
        }
    }
    total = g_player.apprenticeCount + (g_player.sailorCount + g_player.soldierCount);
    if (g_player.meatRation == 0) {
        factor = (RandomBelow(6) + 5) * 0.01;
        count = total * factor;
        i = 0;
        while (i < count) {
            switch (RandomBelow(3)) {
            case 0:
                if (g_player.sailorCount > 0) {
                    g_player.sailorCount--;
                    i++;
                }
                break;
            case 1:
                if (g_player.soldierCount > 0) {
                    g_player.soldierCount--;
                    i++;
                }
                break;
            case 2:
                if (g_player.apprenticeCount > 0) {
                    g_player.apprenticeCount--;
                    i++;
                }
                break;
            }
            if (g_player.sailorCount + g_player.soldierCount + g_player.apprenticeCount < 1)
                break;
        }
    }
    total = g_player.apprenticeCount + (g_player.sailorCount + g_player.soldierCount);
    if (g_player.fruitRation == 0) {
        factor = (RandomBelow(6) + 10) * 0.01;
        count = total * factor;
        i = 0;
        while (i < count) {
            switch (RandomBelow(3)) {
            case 0:
                if (g_player.sailorCount > 0) {
                    g_player.sailorCount--;
                    i++;
                }
                break;
            case 1:
                if (g_player.soldierCount > 0) {
                    g_player.soldierCount--;
                    i++;
                }
                break;
            case 2:
                if (g_player.apprenticeCount > 0) {
                    g_player.apprenticeCount--;
                    i++;
                }
                break;
            }
            if (g_player.sailorCount + g_player.soldierCount + g_player.apprenticeCount < 1)
                break;
        }
    }
    total = g_player.apprenticeCount + (g_player.sailorCount + g_player.soldierCount);
    if (g_player.crewHealth < 43) {
        if (g_player.crewHealth < 11)
            factor = (RandomBelow(11) + 15) * 0.01;
        else if (g_player.crewHealth < 27)
            factor = (RandomBelow(11) + 5) * 0.01;
        else
            factor = (RandomBelow(5) + 1) * 0.01;
        count = total * factor;
        i = 0;
        while (i < count) {
            switch (RandomBelow(3)) {
            case 0:
                if (g_player.sailorCount > 0) {
                    g_player.sailorCount--;
                    i++;
                }
                break;
            case 1:
                if (g_player.soldierCount > 0) {
                    g_player.soldierCount--;
                    i++;
                }
                break;
            case 2:
                if (g_player.apprenticeCount > 0) {
                    g_player.apprenticeCount--;
                    i++;
                }
                break;
            }
            if (g_player.sailorCount + g_player.soldierCount + g_player.apprenticeCount < 1)
                break;
        }
    }
    g_player.fruitStock -= g_player.fruitStock * (float)0.2;
    if (g_player.fruitStock < 0)
        g_player.fruitStock = 0;
    total = g_player.apprenticeCount + (g_player.sailorCount + g_player.soldierCount);
    HW_LEAVE(g_leftDateText, total);  /* 0x5F732: DrawSeaDate's monthText is this slot in UpdateTurn */
    if (ClampRationLevels()) {
        if (g_inVoyageLeg == 0) {
            ShowCurrentRationsMessage();
        } else {
            g_voyageEvent = 0x64;
            g_voyageStop = 1;
        }
    }
    factor = total * g_player.waterRation;
    g_player.water -= (int)ceil(factor * 0.5);
    factor = total * g_player.meatRation;
    g_player.meat -= (int)ceil(factor * 0.5);
    factor = total * g_player.fruitRation;
    g_player.fruitStock -= (int)ceil(factor * 0.5);
    factor = total * g_player.rumRation;
    factor = ceil(factor * 0.5);
    g_player.rum -= (int)factor;
    g_player.cargoLoad = CalcTotalTons();
    if (g_player.cargoLoad < 0.0)
        g_player.cargoLoad = 0;
    if (g_player.waterRation == 0)
        g_player.morale -= 15;
    if (g_player.waterRation == 1)
        g_player.morale -= 5;
    if (g_player.meatRation == 0)
        g_player.morale -= 10;
    if (g_player.meatRation == 1)
        g_player.morale -= 5;
    if (g_player.meatRation == 3)
        g_player.morale += 2;
    if (g_player.fruitRation == 0)
        g_player.morale -= 5;
    if (g_player.fruitRation == 1)
        g_player.morale -= 3;
    if (g_player.fruitRation == 3)
        g_player.morale++;
    if (g_player.rumRation == 0)
        g_player.morale -= 2;
    if (g_player.rumRation == 1)
        g_player.morale += 2;
    if (g_player.rumRation == 2)
        g_player.morale += 5;
    if (g_player.rumRation == 3)
        g_player.morale += 10;
    if (g_player.waterRation == 0)
        g_player.crewHealth -= 15;
    if (g_player.waterRation == 1)
        g_player.crewHealth--;
    if (g_player.waterRation == 2)
        g_player.crewHealth++;
    if (g_player.waterRation == 3)
        g_player.crewHealth += 5;
    if (g_player.meatRation == 0)
        g_player.crewHealth -= 10;
    if (g_player.meatRation == 1)
        g_player.crewHealth -= 2;
    if (g_player.meatRation == 2)
        g_player.crewHealth += 3;
    if (g_player.meatRation == 3)
        g_player.crewHealth += 5;
    if (g_player.fruitRation == 0)
        g_player.crewHealth -= 15;
    if (g_player.fruitRation == 1)
        g_player.crewHealth -= 3;
    if (g_player.fruitRation == 2)
        g_player.crewHealth += 5;
    if (g_player.fruitRation == 3)
        g_player.crewHealth += 8;
    if (g_player.rumRation == 3)
        g_player.crewHealth -= 5;
    if (g_player.crewHealth < 0)
        g_player.crewHealth = 0;
    if (g_player.morale < 0)
        g_player.morale = 0;
    if (g_player.crewHealth > 100)
        g_player.crewHealth = 100;
    if (g_player.morale > 100)
        g_player.morale = 100;
    if (g_player.morale > 10 && g_player.morale < 27) {
        if (g_inVoyageLeg == 0) {
            ShowCrewComplaintMessage();
        } else {
            g_voyageEvent = 0x65;
            g_voyageStop = 1;
        }
    }
    if (g_player.morale < 0)
        g_player.morale = 0;
    if (g_player.crewHealth < 0)
        g_player.crewHealth = 0;
    if (ClampRationLevels()) {
        if (g_inVoyageLeg == 0) {
            ShowNextRationsMessage();
        } else {
            g_voyageEvent = 0x66;
            g_voyageStop = 1;
        }
    }
}

/* FUNCTION: HST 0x0005FAC8 */
void RollMutiny(void)
{
    int chance;
    int roll;

    if (g_player.morale > 10)
        return;
    chance = (11 - g_player.morale) * 10;
    roll = RandomBelow(100) + 1;
    if (roll >= chance) {
        if (g_inVoyageLeg == 0) {
            ShowMutinyMessage();
            return;
        }
        g_voyageEvent = 0x67;
        g_voyageStop = 1;
        return;
    }
    if (g_inVoyageLeg != 0) {
        g_voyageEvent = 0x68;
        g_voyageStop = 1;
        return;
    }
    ShowMutiny();
    QuitToDos();
}

/* FUNCTION: HST 0x0005FB43 */
void RollCrewDesertion(void)
{
    char deserted;
    int count;
    int total;
    float factor;
    int i;

    deserted = 0;
    total = g_player.apprenticeCount + (g_player.sailorCount + g_player.soldierCount);
    if (g_player.morale < 11) {
        factor = (RandomBelow(21) + 20) * 0.01;
        count = total * factor;
        i = 0;
        deserted = 1;
        while (i < count) {
            switch (RandomBelow(3)) {
            case 0:
                if (g_player.sailorCount > 0) {
                    g_player.sailorCount--;
                    i++;
                }
                break;
            case 1:
                if (g_player.soldierCount > 0) {
                    g_player.soldierCount--;
                    i++;
                }
                break;
            case 2:
                if (g_player.apprenticeCount > 0) {
                    g_player.apprenticeCount--;
                    i++;
                }
                break;
            }
            if (g_player.sailorCount + g_player.soldierCount + g_player.apprenticeCount < 1)
                break;
        }
    } else if (g_player.morale < 21) {
        deserted = 1;
        factor = (RandomBelow(11) + 10) * 0.01;
        count = total * factor;
        i = 0;
        while (i < count) {
            switch (RandomBelow(3)) {
            case 0:
                if (g_player.sailorCount > 0) {
                    g_player.sailorCount--;
                    i++;
                }
                break;
            case 1:
                if (g_player.soldierCount > 0) {
                    g_player.soldierCount--;
                    i++;
                }
                break;
            case 2:
                if (g_player.apprenticeCount > 0) {
                    g_player.apprenticeCount--;
                    i++;
                }
                break;
            }
            if (g_player.sailorCount + g_player.soldierCount + g_player.apprenticeCount < 1)
                break;
        }
    } else if (g_player.morale < 31) {
        deserted = 1;
        factor = (RandomBelow(6) + 5) * 0.01;
        count = total * factor;
        i = 0;
        while (i < count) {
            switch (RandomBelow(3)) {
            case 0:
                if (g_player.sailorCount > 0) {
                    g_player.sailorCount--;
                    i++;
                }
                break;
            case 1:
                if (g_player.soldierCount > 0) {
                    g_player.soldierCount--;
                    i++;
                }
                break;
            case 2:
                if (g_player.apprenticeCount > 0) {
                    g_player.apprenticeCount--;
                    i++;
                }
                break;
            }
            if (g_player.sailorCount + g_player.soldierCount + g_player.apprenticeCount < 1)
                break;
        }
    }
    if (deserted) {
        DrawPanel(0, 0, 20, 4, 1);
        DrawText("A roll-call reveals that some of the crew", g_messageArea, g_drawSurface, 10, 10, NULL, 0);
        DrawText("has deserted. Morale is low.", g_messageArea, g_drawSurface, 10, 20, NULL, 0);
        PlayDigiClip("pv26.raw", g_player.nation);
        WaitForDoneButton(200, 30);
        CloseSoundStream();
        if (g_inVoyageLeg != 0)
            g_voyageStop = 1;
    }
}

/* FUNCTION: HST 0x0005FE44 */
char RunTaxCollector(void)
{
    char paid;
    char text[80];

    if (g_player.taxOwed < 1)
        return 1;
    DrawPanel(0, 0, 20, 6, 1);
    DrawText("The tax-collector jumps aboard your ship.", g_messageArea, g_drawSurface, 10, 10, NULL, 0);
    sprintf(text, "'%s %s %d %s'", g_player.captainName, ", you owe", g_player.taxOwed, "in taxes to your country.");
    DrawText(text, g_messageArea, g_drawSurface, 10, 20, NULL, 0);
    if (g_player.gold >= g_player.taxOwed) {
        sprintf(text, "'%s %d %s", "He withdraws", g_player.taxOwed, "gold from your coffers");
        DrawText(text, g_messageArea, g_drawSurface, 10, 30, NULL, 0);
        DrawText("and leaves whistling.", g_messageArea, g_drawSurface, 10, 40, NULL, 0);
        g_player.gold -= g_player.taxOwed;
        g_player.taxOwed = 0;
        paid = 1;
    } else {
        DrawText("You cannot leave port until you have raised", g_messageArea, g_drawSurface, 10, 30, NULL, 0);
        DrawText("sufficient funds to pay him.", g_messageArea, g_drawSurface, 10, 40, NULL, 0);
        paid = 0;
    }
    WaitForDoneButton(0x88, 0x32);
    return paid;
}

/* FUNCTION: HST 0x0005FFC4 */
void AssessMonthlyTax(void)
{
    int net;
    int delta;
    float tax;
    char kind;
    int income;
    int expense;

    expense = g_ledgers[0].expense0Unk;
    expense += g_ledgers[0].expense1Unk;
    expense += g_ledgers[0].expense2Unk;
    expense += g_ledgers[0].expense3Unk;
    expense += g_ledgers[0].expense4Unk;
    expense += g_ledgers[0].expense5Unk;
    expense += g_ledgers[0].expense6Unk;
    expense += g_ledgers[0].expense7Unk;
    expense += g_ledgers[0].expense8Unk;
    income = g_ledgers[0].income9Unk + g_ledgers[0].income10Unk + g_ledgers[0].income11Unk +
        g_ledgers[0].income12Unk + g_ledgers[0].passengerIncomeUnk;
    net = income - expense;
    if (net > 0) {
        tax = HW_EXACT(net) * g_player.taxRate;
        HW_ADD_EXACT(g_player.taxOwed, tax);
    }
    kind = RandomBelow(3);
    if (kind == 0) {
        delta = RandomBelow(3) + 1;
        g_player.taxRate += delta * 0.01;
    } else if (kind == 1) {
        delta = RandomBelow(3) + 1;
        g_player.taxRate -= delta * 0.01;
    }
    if (g_player.taxRate < 0.04)
        g_player.taxRate = 0.04;
    if (g_player.taxRate > 0.35)
        g_player.taxRate = 0.35;
}
