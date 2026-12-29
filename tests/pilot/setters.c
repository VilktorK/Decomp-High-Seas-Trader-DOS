typedef struct {
    int active;
    char rest[32];
} Slot;

/* GLOBAL: HST 0x000976EC */
extern int g_mouseReady;
/* GLOBAL: HST 0x000976C0 */
extern short g_mouseDirty;
/* GLOBAL: HST 0x00097A10 */
extern int g_flag97A10;
/* GLOBAL: HST 0x000BA00C */
extern Slot g_slots[10];

/* FUNCTION: HST 0x0006B9E0 */
void EnableMouse(void)
{
    g_mouseReady = 1;
    g_mouseDirty = 1;
}

/* FUNCTION: HST 0x0006BDED */
void SetFlag(void)
{
    g_flag97A10 = 1;
}

/* FUNCTION: HST 0x0006BE02 */
void ClearFlag(void)
{
    g_flag97A10 = 0;
}

/* FUNCTION: HST 0x0006BE17 */
int ClearSlot(int index)
{
    if (index > 9)
        return 1;
    g_slots[index].active = 0;
    return 0;
}
