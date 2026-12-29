/* Part p3EB51 of the area game (unit u10B8B): the new ship name prompt (AskNewShipName, 0x3EB51), the
 * tavern visit (RunTavernScreen, 0x3EBE6) and the meter sprite choice (PickMeterSprites, 0x3F6AD). The
 * original is the code at 0x3EB51 to 0x3F714.
 */
#include <conio.h>
#include <stdlib.h>

/* RunPassengerOffer gets the port in EDX (mov edx, esi at 0x3F257 and 0x3F2AA). Its callee (p3C518) reads only
 * EAX at entry, so the second argument is ignored there. */
#include "hst.h"

/* FUNCTION: HST 0x0003EB51 */
void AskNewShipName(void)
{
    HideMouseCursor();
    DrawPanel(0x38, 0, 0xd, 3, 1);
    DrawText("New ship name:", g_messageArea, g_drawSurface, 0x48, 0xa, 0, 0);
    ShowSurface(g_drawSurface);
    CopySurface(g_drawSurface, g_sceneImage);
    ReadTextInput(g_player.shipName, 0x44, 0x1e, 0xf, 0, 1);
    PlaySoundEffect(0x20);
    ShowMouseCursor();
}

/* FUNCTION: HST 0x0003EBE6 */
void RunTavernScreen(int portIndex, char personIndex)
{
    int frame;
    char sold;

    frame = 0;
    FadeOutPalette(0);
    g_personImage1Unk = AllocSurface();
    g_personImage2Unk = AllocSurface();
    g_personImage3Unk = AllocSurface();
    g_personImage4Unk = AllocSurface();
    LoadLbm("men1.lbm", g_personImage1Unk, 0);
    LoadLbm("men2.lbm", g_personImage2Unk, 0);
    LoadLbm("men3.lbm", g_personImage3Unk, 0);
    LoadLbm("men4.lbm", g_personImage4Unk, 0);
    LoadPaletteFile(g_palette, "tavern.pal");
    LoadLbm("tavern.lbm", g_sceneImage, 0);
    DrawTavernScene(personIndex);
    if (g_homeGoldTierUnk > -1)
        CopySurfaceRectTransparent(g_personImage4Unk, 0x62, 2, 100, 100, g_drawSurface, 0x7d, 0x4e);
    ShowSurface(g_drawSurface);
    PlayMusic("tavrn1.xmi");
    FadeInPalette(g_palette, 0);

    do {
        HW_PACE(2400, 1);
        frame++;
        if (frame == 20 + g_delayTable[DELAY_ANIM_CYCLE_EXTRA]) {
            frame ^= 20 + g_delayTable[DELAY_ANIM_CYCLE_EXTRA];
            if (g_animationsOn != 0) {
                CopySurface(g_sceneImage, g_drawSurface);
                DrawTavernScene(personIndex);
                if (g_homeGoldTierUnk > -1)
                    CopySurfaceRectTransparent(g_personImage4Unk, 0x62, 2, 100, 100, g_drawSurface, 0x7d, 0x4e);
            }
        }
        if (g_animationsOn == 0) {
            CopySurface(g_sceneImage, g_drawSurface);
            DrawTavernScene(personIndex);
            if (g_homeGoldTierUnk > -1)
                CopySurfaceRectTransparent(g_personImage4Unk, 0x62, 2, 100, 100, g_drawSurface, 0x7d, 0x4e);
        }
        DrawMouseCursor(g_drawSurface);
        UpdateSoundStream();
        if (kbhit())
            HandleKeyPress();
        g_mouseXInt = g_mouseX;
        g_mouseYInt = g_mouseY;
        if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
            g_buttonHeld = 0;

        if (g_mouseLeftHeld != 0 && g_buttonHeld == 0) {
            if (g_mouseXInt > 0x102 && g_mouseYInt > 0x56 && g_mouseXInt < 0x140 && g_mouseYInt < 0xa4
                && g_tavernOption2Unk != 0 && g_buttonHeld == 0) {
                g_buttonHeld = 1;
                RunCrewHireScreen(3);
                CopySurface(g_sceneImage, g_drawSurface);
                CloseAnimStream();
                LoadLbm("tavern.lbm", g_sceneImage, 0);
                DrawTavernScene(personIndex);
                if (g_homeGoldTierUnk > -1)
                    CopySurfaceRectTransparent(g_personImage4Unk, 0x62, 2, 100, 100, g_drawSurface, 0x7d, 0x4e);
                ShowSurface(g_drawSurface);
            } else if (g_mouseXInt > 0xe8 && g_mouseYInt > 0x50 && g_mouseXInt < 0xf6 && g_mouseYInt < 0x84
                && g_tavernOption1Unk != 0 && g_buttonHeld == 0) {
                g_buttonHeld = 1;
                RunCrewHireScreen(2);
                CopySurface(g_sceneImage, g_drawSurface);
                CloseAnimStream();
                LoadLbm("tavern.lbm", g_sceneImage, 0);
                DrawTavernScene(personIndex);
                if (g_homeGoldTierUnk > -1)
                    CopySurfaceRectTransparent(g_personImage4Unk, 0x62, 2, 100, 100, g_drawSurface, 0x7d, 0x4e);
                ShowSurface(g_drawSurface);
            } else if (g_mouseXInt > 0x7b && g_mouseYInt > 0x49 && g_mouseXInt < 0x9a && g_mouseYInt < 0x6e
                && g_tavernOption0Unk != 0 && g_buttonHeld == 0) {
                g_buttonHeld = 1;
                RunCrewHireScreen(1);
                CopySurface(g_sceneImage, g_drawSurface);
                CloseAnimStream();
                LoadLbm("tavern.lbm", g_sceneImage, 0);
                DrawTavernScene(personIndex);
                if (g_homeGoldTierUnk > -1)
                    CopySurfaceRectTransparent(g_personImage4Unk, 0x62, 2, 100, 100, g_drawSurface, 0x7d, 0x4e);
                ShowSurface(g_drawSurface);
            } else if (g_mouseXInt > 0x44 && g_mouseYInt > 0x48 && g_mouseXInt < 0x66 && g_mouseYInt < 0x69
                && g_buttonHeld == 0) {
                g_buttonHeld = 1;
                RunBartenderMenu(portIndex, personIndex);
            } else if (g_mouseXInt > 0x9f && g_mouseYInt > 0x5d && g_mouseXInt < 0xe6 && g_mouseYInt < 0xb4
                && personIndex > -1 && g_buttonHeld == 0) {
                g_buttonHeld = 1;
                sold = OfferArtFromPerson(portIndex, personIndex);
                if (sold)
                    personIndex = -1;
                CloseAnimStream();
                LoadLbm("tavern.lbm", g_sceneImage, 0);
                DrawTavernScene(personIndex);
                if (g_homeGoldTierUnk > -1)
                    CopySurfaceRectTransparent(g_personImage4Unk, 0x62, 2, 100, 100, g_drawSurface, 0x7d, 0x4e);
                ShowSurface(g_drawSurface);
            } else if (g_mouseXInt > 0x9f && g_mouseYInt > 0x5d && g_mouseXInt < 0xe6 && g_mouseYInt < 0xb4
                && g_homeGoldTierUnk > -1 && g_buttonHeld == 0) {
                g_buttonHeld = 1;
                sold = OfferEstate(portIndex, g_homeGoldTierUnk);
                if (sold)
                    g_homeGoldTierUnk = -1;
                CloseAnimStream();
                LoadLbm("tavern.lbm", g_sceneImage, 0);
                DrawTavernScene(personIndex);
                if (g_homeGoldTierUnk > -1)
                    CopySurfaceRectTransparent(g_personImage4Unk, 0x62, 2, 100, 100, g_drawSurface, 0x7d, 0x4e);
                ShowSurface(g_drawSurface);
                PlayMusic("tavrn1.xmi");
                FadeInPalette(g_palette, 0);
            } else if (g_mouseXInt > 0 && g_mouseYInt > 0x35 && g_mouseXInt < 0x33 && g_mouseYInt < 0xc5
                && g_passengerOffers[0].available != 0 && g_buttonHeld == 0) {
                g_buttonHeld = 1;
                RunPassengerOffer(0, portIndex);
                CopySurface(g_sceneImage, g_drawSurface);
                CloseAnimStream();
                LoadLbm("tavern.lbm", g_sceneImage, 0);
                DrawTavernScene(personIndex);
                if (g_homeGoldTierUnk > -1)
                    CopySurfaceRectTransparent(g_personImage4Unk, 0x62, 2, 100, 100, g_drawSurface, 0x7d, 0x4e);
                ShowSurface(g_drawSurface);
            } else if (g_mouseXInt > 0x9f && g_mouseYInt > 0x5d && g_mouseXInt < 0xe6 && g_mouseYInt < 0xb4
                && g_passengerOffers[1].available != 0 && g_buttonHeld == 0) {
                g_buttonHeld = 1;
                RunPassengerOffer(1, portIndex);
                CopySurface(g_sceneImage, g_drawSurface);
                CloseAnimStream();
                LoadLbm("tavern.lbm", g_sceneImage, 0);
                DrawTavernScene(personIndex);
                if (g_homeGoldTierUnk > -1)
                    CopySurfaceRectTransparent(g_personImage4Unk, 0x62, 2, 100, 100, g_drawSurface, 0x7d, 0x4e);
                ShowSurface(g_drawSurface);
            } else if (g_mouseXInt > 0xab && g_mouseYInt > 0x47 && g_mouseXInt < 0xb9 && g_mouseYInt < 0x75
                && g_buttonHeld == 0) {
                g_buttonHeld = 1;
                FadeOutPalette(0);
                CloseAnimStream();
                free(g_personImage1Unk);
                free(g_personImage2Unk);
                free(g_personImage3Unk);
                free(g_personImage4Unk);
                if (g_player.morale > 100)
                    g_player.morale = 100;
                if (g_player.morale < 0)
                    g_player.morale = 0;
                break;
            } else {
                g_buttonHeld = 1;
            }
        }

        /* The hover labels under the mouse. */
        if (g_mouseXInt > 0x7b && g_mouseYInt > 0x49 && g_mouseXInt < 0x9a && g_mouseYInt < 0x6e
            && g_tavernOption0Unk != 0) {
            DrawTileStripUnk(0x6e, 0, 7);
            DrawText("Approach sailor", g_messageArea, g_drawSurface, 0x78, 3, 0, 0);
        } else if (g_mouseXInt > 0xe8 && g_mouseYInt > 0x50 && g_mouseXInt < 0xf6 && g_mouseYInt < 0x84
            && g_tavernOption1Unk != 0) {
            DrawTileStripUnk(0x6e, 0, 8);
            DrawText("Approach soldier", g_messageArea, g_drawSurface, 0x78, 3, 0, 0);
        } else if (g_mouseXInt > 0x102 && g_mouseYInt > 0x56 && g_mouseXInt < 0x140 && g_mouseYInt < 0xa4
            && g_tavernOption2Unk != 0) {
            DrawTileStripUnk(0x6e, 0, 9);
            DrawText("Approach apprentice", g_messageArea, g_drawSurface, 0x78, 3, 0, 0);
        } else if (g_mouseXInt > 0x44 && g_mouseYInt > 0x48 && g_mouseXInt < 0x66 && g_mouseYInt < 0x69) {
            DrawTileStripUnk(0x64, 0, 9);
            DrawText("Approach bartender", g_messageArea, g_drawSurface, 0x6e, 3, 0, 0);
        } else if (g_mouseXInt > 0 && g_mouseYInt > 0x35 && g_mouseXInt < 0x33 && g_mouseYInt < 0xc5
            && g_visitClassUnk != 0) {
            DrawTileStripUnk(0x6e, 0, 9);
            DrawText("Approach passenger", g_messageArea, g_drawSurface, 0x78, 3, 0, 0);
        } else if (g_mouseXInt > 0x9f && g_mouseYInt > 0x5d && g_mouseXInt < 0xe6 && g_mouseYInt < 0xb4
            && personIndex > -1) {
            DrawTileStripUnk(0x6e, 0, 9);
            DrawText("Approach dealer", g_messageArea, g_drawSurface, 0x78, 3, 0, 0);
        } else if (g_mouseXInt > 0x9f && g_mouseYInt > 0x5d && g_mouseXInt < 0xe6 && g_mouseYInt < 0xb4
            && g_homeGoldTierUnk > -1) {
            DrawTileStripUnk(0x6e, 0, 9);
            DrawText("Buy Estate", g_messageArea, g_drawSurface, 0x78, 3, 0, 0);
        } else if (g_mouseXInt > 0x9f && g_mouseYInt > 0x5d && g_mouseXInt < 0xe6 && g_mouseYInt < 0xb4
            && g_visitClassUnk > 1) {
            DrawTileStripUnk(0x6e, 0, 9);
            DrawText("Approach passenger", g_messageArea, g_drawSurface, 0x78, 3, 0, 0);
        } else if (g_mouseXInt > 0xab && g_mouseYInt > 0x47 && g_mouseXInt < 0xb9 && g_mouseYInt < 0x75
            && g_buttonHeld == 0) {
            DrawTileStripUnk(0x82, 0, 6);
            DrawText("Leave Tavern", g_messageArea, g_drawSurface, 0x8c, 3, 0, 0);
        }
        ShowSurface(g_drawSurface);
    } while (1);

    LoadPortScene(portIndex);
    ShowSurface(g_drawSurface);
    LoadShipClassImageUnk();
    FadeInPalette(g_palette, 0);
}

/* FUNCTION: HST 0x0003F6AD */
Sprite *PickMeterSprites(int value, char large)
{
    Sprite *sprite;

    if (large != 0) {
        if (value < 41)
            sprite = g_meterSpritesUnk;
        else if (value < 71)
            sprite = g_damageSpritesUnk;
        else if (value < 100)
            sprite = g_meterSpritesLarge3Unk;
        else
            sprite = g_meterSpritesLarge4Unk;
    } else {
        if (value < 41)
            sprite = g_meterSpritesSmall1Unk;
        else if (value < 71)
            sprite = g_meterSpritesSmall2Unk;
        else if (value < 100)
            sprite = g_meterSpritesSmall3Unk;
        else
            sprite = g_meterSpritesSmall4Unk;
    }
    g_currentMeterSprite = sprite;
    return sprite;
}
