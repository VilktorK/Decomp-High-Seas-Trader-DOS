#include <conio.h>
#include "disk.h"
#include "hw.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hst.h"

/* FUNCTION: HST 0x000636B6 */
char AskOverwriteSave(void)
{
    DrawPanel(0x50, 0x3c, 10, 5, 2);
    DrawText("Overwrite?", g_textFont, g_drawSurface, 0x80, 0x3e, NULL, 0);
    DrawSmallPanel(0x7f, 0x51, 8, 2, 1);
    DrawTextInColor(0x20, "SAME NAME", g_smallFont, g_drawSurface, 0x85, 0x57, NULL, 0);
    DrawSmallPanel(0x7f, 0x61, 8, 2, 1);
    DrawTextInColor(0x20, "CHANGE NAME", g_smallFont, g_drawSurface, 0x85, 0x67, NULL, 0);
    DrawSmallPanel(0x7f, 0x71, 8, 2, 1);
    DrawTextInColor(0x20, "CANCEL", g_smallFont, g_drawSurface, 0x85, 0x77, NULL, 0);
    ShowSurface(g_drawSurface);
    do {
        do {
            HW_IDLE();
            if (g_mouseLeftHeld == 0 && g_buttonHeld != 0) {
                g_buttonHeld = 0;
            }
            DrawMouseCursor(g_drawSurface);
            UpdateSoundStream();
            if (kbhit()) {
                HandleKeyPress();
            }
            g_mouseXInt = g_mouseX;
            g_mouseYInt = g_mouseY;
        } while (g_mouseLeftHeld == 0 || g_buttonHeld != 0);
        g_buttonHeld = 1;
        if (g_mouseXInt > 0x7f && g_mouseYInt > 0x51 && g_mouseXInt < 0xbf && g_mouseYInt < 0x60) {
            DrawSmallPanel(0x7f, 0x51, 8, 2, 2);
            DrawTextInColor(0x20, "SAME NAME", g_smallFont, g_drawSurface, 0x85, 0x57, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            return 1;
        }
        if (g_mouseXInt > 0x7f && g_mouseYInt > 0x61 && g_mouseXInt < 0xbf && g_mouseYInt < 0x71) {
            DrawSmallPanel(0x7f, 0x61, 8, 2, 2);
            DrawTextInColor(0x20, "CHANGE NAME", g_smallFont, g_drawSurface, 0x85, 0x67, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            return 2;
        }
    } while (!(g_mouseXInt > 0x7f && g_mouseYInt > 0x71 && g_mouseXInt < 0xbf && g_mouseYInt < 0x81));
    DrawSmallPanel(0x7f, 0x71, 8, 2, 2);
    DrawTextInColor(0x20, "CANCEL", g_smallFont, g_drawSurface, 0x85, 0x77, NULL, 0);
    ShowSurface(g_drawSurface);
    delay(50);
    return 0;
}

/* FUNCTION: HST 0x000639C9 */
void RunSaveScreen(void)
{
    int speed;
    char slotNames[384];
    char nameBuf[32];
    char fileName[16];
    char slotUsed[12];
    char done;
    char slot;
    char selected;
    char choice;

    selected = -1;
    done = 0;
    for (slot = 0; slot < 12; slot++) {
        sprintf(fileName, "game%d.sav", slot);
        g_saveFile = fopen(fileName, "rb");
        if (g_saveFile != NULL) {
            DISK_READ8(slotNames + slot * 32, 32, 1, g_saveFile);
            slotUsed[slot] = 1;
            fclose(g_saveFile);
        } else {
            slotUsed[slot] = 0;
        }
    }
    LoadLbm("wbook.lbm", g_sceneImage, NULL);
    DrawSaveSlots(selected, slotUsed, slotNames);
    for (;;) {
        do {
            HW_IDLE();
            DrawMouseCursor(g_drawSurface);
            UpdateSoundStream();
            if (kbhit())
                HandleKeyPress();
            g_mouseXInt = g_mouseX;
            g_mouseYInt = g_mouseY;
            if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
                g_buttonHeld = 0;
        } while (g_mouseLeftHeld == 0 || g_buttonHeld != 0);
        g_buttonHeld = 1;
        if (g_mouseXInt > 0x76 && g_mouseYInt > 0xb4 && g_mouseXInt < 0xd6 && g_mouseYInt < 0xc4) {
            DrawSmallPanel(0x76, 0xb4, 0xc, 2, 2);
            DrawTextInColor(0x20, "CANCEL", g_smallFont, g_drawSurface, 0x9b, 0xba, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSaveSlots(selected, slotUsed, slotNames);
            LoadLbm("cabin.lbm", g_drawSurface, NULL);
            CopySurface(g_drawSurface, g_sceneImage);
            DrawGameOptions();
            if (g_windOptionUnk != 0)
                DrawSmallPanel(0x17, 0x42, 2, 2, 2);
            break;
        }
        if (g_mouseXInt <= 0x26 || g_mouseYInt <= 0x1c || g_mouseXInt >= 0x11a || g_mouseYInt >= 0xac)
            continue;
        selected = (g_mouseYInt - 0x1c) / 12;
        DrawSaveSlots(selected, slotUsed, slotNames);
        if (slotUsed[selected] == 1) {
            choice = AskOverwriteSave();
            if (choice == 0) {
                LoadLbm("wbook.lbm", g_sceneImage, NULL);
                DrawSaveSlots(selected, slotUsed, slotNames);
            } else {
                if (choice == 1) {
                    sprintf(fileName, "game%d.sav", selected);
                    g_saveFile = fopen(fileName, "rb");
                    if (g_saveFile != NULL)
                        DISK_READ8(nameBuf, 32, 1, g_saveFile);
                    fclose(g_saveFile);
                    CopySurface(g_drawSurface, g_sceneImage);
                    SaveGame(nameBuf, selected);
                    PlaySoundEffect(0x20);
                } else {
                    HideMouseCursor();
                    memset(slotNames + selected * 32, 0, 32);
                    slotUsed[selected] = 0;
                    LoadLbm("wbook.lbm", g_sceneImage, NULL);
                    DrawSaveSlots(selected, slotUsed, slotNames);
                    memset(nameBuf, 0, 32);
                    ReadTextInput(nameBuf, 0x28, selected * 12 + 0x1e, 0x1e, 1, 0);
                    ShowMouseCursor();
                    CopySurface(g_drawSurface, g_sceneImage);
                    SaveGame(nameBuf, selected);
                    PlaySoundEffect(0x20);
                }
                done = 1;
            }
            DrawSaveSlots(selected, slotUsed, slotNames);
        } else {
            HideMouseCursor();
            memset(slotNames + selected * 32, 0, 32);
            slotUsed[selected] = 0;
            LoadLbm("wbook.lbm", g_sceneImage, NULL);
            DrawSaveSlots(selected, slotUsed, slotNames);
            memset(nameBuf, 0, 32);
            ReadTextInput(nameBuf, 0x28, selected * 12 + 0x1e, 0x1e, 1, 0);
            ShowMouseCursor();
            CopySurface(g_drawSurface, g_sceneImage);
            SaveGame(nameBuf, selected);
            PlaySoundEffect(0x20);
            strcpy(slotNames + selected * 32, nameBuf);
            done = 1;
        }
        if (done == 0)
            continue;
        LoadLbm("cabin.lbm", g_drawSurface, NULL);
        CopySurface(g_drawSurface, g_sceneImage);
        DrawGameOptions();
        break;
    }
    speed = g_scrollSpeed;
    itoa(100 - speed * 10, nameBuf, 10);
    strcat(nameBuf, " %");
    DrawText(nameBuf, g_textFont, g_drawSurface, 0x4e, 0x6c, NULL, 0);
    ShowSurface(g_drawSurface);
}

/* FUNCTION: HST 0x00063F62 */
char RunLoadScreen(void)
{
    char slotNames[384];
    char fileName[16];
    char slotUsed[12];
    char selected;
    char slot;
    char loaded;

    selected = 0;
    g_cabinActiveUnk = 0;
    for (slot = 0; slot < 12; slot++) {
        sprintf(fileName, "game%d.sav", slot);
        g_saveFile = fopen(fileName, "rb");
        if (g_saveFile != NULL) {
            DISK_READ8(slotNames + slot * 32, 32, 1, g_saveFile);
            slotUsed[slot] = 1;
            fclose(g_saveFile);
        } else {
            slotUsed[slot] = 0;
        }
    }
    LoadLbm("wbook.lbm", g_sceneImage, NULL);
    LoadPaletteFile(g_palette, "purpal.pal");
    SetVgaPalette(g_palette);
    DrawLoadSlots(selected, slotUsed, slotNames);
    for (;;) {
        HW_IDLE();
        if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
            g_buttonHeld = 0;
        DrawMouseCursor(g_drawSurface);
        UpdateSoundStream();
        if (kbhit())
            HandleKeyPress();
        g_mouseXInt = g_mouseX;
        g_mouseYInt = g_mouseY;
        if (g_mouseLeftHeld != 0 && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            if (g_mouseXInt > 0xa6 && g_mouseYInt > 0xb8 && g_mouseXInt < 0xd6 && g_mouseYInt < 0xc8) {
                DrawSmallPanel(0xa6, 0xb4, 6, 2, 2);
                DrawTextInColor(0x20, "CANCEL", g_smallFont, g_drawSurface, 0xac, 0xba, NULL, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                DrawLoadSlots(selected, slotUsed, slotNames);
                LoadLbm("cabin.lbm", g_sceneImage, NULL);
                LoadPaletteFile(g_palette, "cabin.pal");
                CopySurface(g_sceneImage, g_drawSurface);
                loaded = 0;
                break;
            }
            if (g_mouseXInt > 0x76 && g_mouseYInt > 0xb8 && g_mouseXInt < 0xa6 && g_mouseYInt < 0xc8 &&
                slotUsed[selected] == 1) {
                DrawSmallPanel(0x76, 0xb4, 6, 2, 2);
                DrawTextInColor(0x20, "LOAD", g_smallFont, g_drawSurface, 0xac, 0xba, NULL, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                DrawLoadSlots(selected, slotUsed, slotNames);
                CopySurface(g_drawSurface, g_sceneImage);
                LoadGame(selected);
                PlaySoundEffect(0x1f);
                LoadLbm("cabin.lbm", g_sceneImage, NULL);
                LoadPaletteFile(g_palette, "cabin.pal");
                CopySurface(g_sceneImage, g_drawSurface);
                loaded = 1;
                g_cabinActiveUnk = 1;
                break;
            }
            if (g_mouseXInt > 0x26 && g_mouseYInt > 0x1c && g_mouseXInt < 0x11a && g_mouseYInt < 0xac &&
                slotUsed[(g_mouseYInt - 0x1c) / 12] == 1) {
                selected = (g_mouseYInt - 0x1c) / 12;
                DrawLoadSlots(selected, slotUsed, slotNames);
            }
        }
    }
    return loaded;
}

/* FUNCTION: HST 0x00064320 */
void SingularizeWord(char *word, int count)
{
    if (count <= 1) {
        word[strlen(word) - 1] = 0;
    }
}

/* FUNCTION: HST 0x0006433E */
void DrawTelescopeBackdropUnk(void)
{
    CopySurface(g_telescopeImage, g_drawSurface);
    DrawPanel(0, 0, 20, 4, 1);
}
