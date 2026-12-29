#pragma pack(1)
typedef struct {
    int best[15];
    int bestExtra[15];
    char gap[180];
    int current[15];
    int currentExtra[15];
    char rest[99];
} Ship;

/* GLOBAL: HST 0x000B0871 */
extern Ship g_ships[62];

/* GLOBAL: HST 0x00032624 */
int RandomBelow(unsigned int limit);

#define WEAR(n) \
    g_ships[i].current[n] = g_ships[i].best[n] * factor; \
    g_ships[i].currentExtra[n] = g_ships[i].bestExtra[n];

#define ROLL(n) \
    roll = RandomBelow(21) + 90; factor = roll * 0.01; \
    WEAR(n)

/* FUNCTION: HST 0x00011AD1 */
void RollShips(void)
{
    int i;
    float factor;
    int roll;

    for (i = 0; i < 62; i++) {
        ROLL(0) ROLL(1) ROLL(2) ROLL(3) ROLL(4) ROLL(5) ROLL(6) ROLL(7)
        ROLL(8) ROLL(9) ROLL(10) ROLL(11) ROLL(12) ROLL(13) ROLL(14)
    }
}
