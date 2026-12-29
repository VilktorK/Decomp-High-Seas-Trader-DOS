/* GLOBAL: HST 0x000976EC */
extern int g_mouseReady;
/* GLOBAL: HST 0x000976C0 */
extern short g_mouseDirty;
/* GLOBAL: HST 0x00097700 */
extern int g_mouseBusy;

/* GLOBAL: HST 0x0006BB6D */
void CopyScreenWithMouse(void);
/* GLOBAL: HST 0x00068F2C */
void CopyScreen(void);

/* FUNCTION: HST 0x00068EEF */
void ShowScreen(void)
{
    if (g_mouseReady != 0) {
        g_mouseDirty = 1;
        g_mouseBusy = 1;
        CopyScreenWithMouse();
        g_mouseBusy = 0;
        return;
    }
    CopyScreen();
}
