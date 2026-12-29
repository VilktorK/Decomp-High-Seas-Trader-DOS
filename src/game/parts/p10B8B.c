/* Part p10B8B of the area game: the sound streams, the music and digital sound drivers, the sound
 * effects, the tonnage figures of the tonnage screen, the year ledger, the estate prices and the
 * port goods. The original is the code at 0x10B8B to 0x11F18.
 */
#include <stdio.h>
#include <stdlib.h>

#include "hst.h"

#define VOC_DATA_OFFSET 0x2A       /* the sound data of a .voc file starts 42 bytes into the file */
#define RAW_SOUND_RATE 22050       /* playback rate of the raw stream and of logo822.voc */
#define RAW_OPEN_MODE 0x0200       /* O_BINARY of Watcom 9.5 (FCNTL.H) */
#define STREAM_BUFFER_SIZE 16000   /* bytes read into one stream buffer */

/* FUNCTION: HST 0x00010B8B */
void LoadSoundStreamBuffer(Sample *sample, char **buffers, int count, int fileHandle)
{
    int index;
    int bytes;

    index = AIL_sample_buffer_ready(sample);
    if (index != -1) {
        bytes = read(fileHandle, buffers[index], count);
        AIL_load_sample_buffer(sample, index, buffers[index], bytes);
    }
}

/* FUNCTION: HST 0x00010BDA */
int IsSoundStreamOpen(void)
{
    return g_streamOpen;
}

/* FUNCTION: HST 0x00010BED */
int UpdateSoundStream(void)
{
    if (g_streamOpen == 0)
        return 0;
    LoadSoundStreamBuffer(g_streamSample, g_streamBufferPtrs, STREAM_BUFFER_SIZE, g_streamFileHandle);
    if (AIL_sample_status(g_streamSample) != AIL_SAMPLE_PLAYING) {
        CloseSoundStream();
        return 0;
    }
    return 1;
}

/* FUNCTION: HST 0x00010C47 */
void CloseSoundStream(void)
{
    if (g_streamOpen != 0) {
        AIL_end_sample(g_streamSample);
        AIL_release_sample_handle(g_streamSample);
        close(g_streamFileHandle);
        g_streamOpen = 0;
        g_streamSample = 0;
    }
}

/* FUNCTION: HST 0x00010C99 */
int StartSoundStream(char *fileName)
{
    char path[128];

    if (g_streamOpen != 0)
        CloseSoundStream();
    if (g_soundSlotCount == 1) {
        if (AIL_sample_status(g_sampleSlots[0]) != AIL_SAMPLE_DONE)
            AIL_end_sample(g_sampleSlots[0]);
        if (AIL_sample_status(g_sampleSlots[4]) != AIL_SAMPLE_DONE)
            AIL_end_sample(g_sampleSlots[4]);
    }
    sprintf(path, "rawdigi\\%s", fileName);
    g_streamBufferPtrs[0] = g_streamBuffer0;
    g_streamBufferPtrs[1] = g_streamBuffer1;
    g_streamSample = AIL_allocate_sample_handle(g_digitalDriver);
    if (g_streamSample == 0)
        return g_streamOpen;
    AIL_init_sample(g_streamSample);
    AIL_set_sample_type(g_streamSample, 0, 0);
    AIL_set_sample_playback_rate(g_streamSample, RAW_SOUND_RATE);
    g_streamFileHandle = open(path, RAW_OPEN_MODE);
    if (g_streamFileHandle == -1) {
        AIL_release_sample_handle(g_streamSample);
        g_streamSample = 0;
        return g_streamOpen;
    }
    AIL_start_sample(g_streamSample);
    g_streamOpen = 1;
    return 1;
}

/* FUNCTION: HST 0x00010DE4 */
void InitMusicDriver(char *driverName)
{
    char path[128];

    sprintf(path, "drivers\\%s", driverName);
    AIL_set_GTL_filename_prefix("SAMPLE");
    g_musicDriver = AIL_install_MDI_driver_file(path, &g_soundIo);
    g_musicOn = 1;
}

/* FUNCTION: HST 0x00010E3F */
void PlayMusic(char *fileName)
{
    char path[128];

    if (g_musicOff != 0 || g_musicOn == 0)
        return;
    sprintf(path, "midi\\%s", fileName);
    if (AIL_sequence_status(g_musicSequence) == AIL_SEQUENCE_PLAYING) {
        AIL_stop_sequence(g_musicSequence);
        AIL_release_sequence_handle(g_musicSequence);
        free(g_musicData);
    }
    g_musicData = MssLoadFile(path, 0);
    g_musicSequenceNum = 0;
    g_musicSequence = AIL_allocate_sequence_handle(g_musicDriver);
    AIL_init_sequence(g_musicSequence, g_musicData, g_musicSequenceNum);
    AIL_start_sequence(g_musicSequence);
}

/* FUNCTION: HST 0x00010F19 */
void LoadSoundSlot(char *fileName, int slot)
{
    g_soundSlotData[slot] = (char *)MssLoadFile(fileName, 0) + VOC_DATA_OFFSET;
    g_soundSlotSize[slot] = MssGetFileLength(fileName) - (VOC_DATA_OFFSET + 1);
}

/* FUNCTION: HST 0x00010F58 */
void LoadCurrentSound(char *fileName)
{
    g_currentSound = (char *)MssLoadFile(fileName, 0) + VOC_DATA_OFFSET;
    g_currentSoundSize = MssGetFileLength(fileName) - (VOC_DATA_OFFSET + 1);
}

/* FUNCTION: HST 0x00010F91 */
void InitDigitalDriver(char *driverName)
{
    char path[128];
    int slot;

    sprintf(path, "drivers\\%s", driverName);
    AIL_set_preference(1, 2);
    AIL_set_preference(8, 0);
    AIL_set_preference(7, 1);
    AIL_set_preference(0x11, 1);
    g_digitalDriver = AIL_install_DIG_driver_file(path, &g_soundIo);
    for (slot = 0; slot < 5; slot++) {
        g_sampleSlots[slot] = AIL_allocate_sample_handle(g_digitalDriver);
        if (g_sampleSlots[slot] == 0)
            break;
    }
    g_soundSlotCount = slot - 1;
    for (slot = 0; slot < 5; slot++)
        g_soundSlotData[slot] = 0;
    g_soundReady = 1;
}

/* FUNCTION: HST 0x0001104B */
void SetSoundSlotPan(int slot, int pan)
{
    AIL_set_sample_pan(g_sampleSlots[slot], pan);
}

/* FUNCTION: HST 0x0001106B */
void SetRandomSoundSlotVolume(int slot)
{
    AIL_set_sample_volume(g_sampleSlots[slot], RandomBelow(118) + 10);
}

/* FUNCTION: HST 0x0001109C */
void PlayCurrentSound(unsigned char soundType)
{
    if (g_digitalOff != 0 || g_soundReady == 0)
        return;
    if (AIL_sample_status(g_sampleSlots[4]) != AIL_SAMPLE_DONE)
        return;
    if (g_currentSound != 0)
        free(g_currentSound - VOC_DATA_OFFSET);
    g_currentSound = 0;
    if (g_soundSlotCount == 1)
        AIL_end_sample(g_sampleSlots[0]);
    switch (soundType) {
    case 0x10:
        LoadCurrentSound("wheel2.voc");
        break;
    case 0x14:
        LoadCurrentSound("logo822.voc");
        break;
    default:
        QuitToDos();
        break;
    }
    AIL_init_sample(g_sampleSlots[4]);
    if (soundType == 0x14)
        AIL_set_sample_playback_rate(g_sampleSlots[4], RAW_SOUND_RATE);
    AIL_set_sample_type(g_sampleSlots[4], 0, 0);
    AIL_set_sample_address(g_sampleSlots[4], g_currentSound, g_currentSoundSize);
    AIL_set_sample_volume(g_sampleSlots[4], 100);
    AIL_start_sample(g_sampleSlots[4]);
}

/* FUNCTION: HST 0x00011257 */
void PlaySoundEffect(unsigned char soundId)
{
    int index;
    int slot;
    int roll;
    char anyDone;

    anyDone = 0;
    if (g_digitalOff != 0)
        return;
    if (g_soundReady == 0)
        return;
    for (index = 0; index < g_soundSlotCount; index++) {
        if (AIL_sample_status(g_sampleSlots[index]) == AIL_SAMPLE_DONE)
            anyDone = 1;
    }
    if (!anyDone)
        AIL_end_sample(g_sampleSlots[0]);
    if (g_soundSlotCount == 1) {
        if (IsSoundStreamOpen())
            CloseSoundStream();
        if (AIL_sample_status(g_sampleSlots[4]) != AIL_SAMPLE_DONE)
            AIL_end_sample(g_sampleSlots[4]);
    }
    for (index = 0; index < g_soundSlotCount; index++) {
        if (AIL_sample_status(g_sampleSlots[index]) == AIL_SAMPLE_DONE) {
            for (slot = 0; slot < g_soundSlotCount; slot++) {
                if (g_sampleSlots[index]->bufferAddress[0] == g_soundSlotData[slot]) {
                    free(g_soundSlotData[slot] - VOC_DATA_OFFSET);
                    g_soundSlotData[slot] = 0;
                }
            }
            break;
        }
    }
    if (index == g_soundSlotCount)
        return;
    for (slot = 0; slot < g_soundSlotCount; slot++) {
        if (g_soundSlotData[slot] == 0)
            break;
    }
    if (slot == g_soundSlotCount)
        return;
    switch (soundId) {
    case 0x00: LoadSoundSlot("smexplo.voc", slot); break;
    case 0x01: LoadSoundSlot("canfirmx.voc", slot); break;
    case 0x02: LoadSoundSlot("lrgexplo.voc", slot); break;
    case 0x03: LoadSoundSlot("brding6.voc", slot); break;
    case 0x04: LoadSoundSlot("cannon.voc", slot); break;
    case 0x05: LoadSoundSlot("crowdmx.voc", slot); break;
    case 0x06: LoadSoundSlot("fencing.voc", slot); break;
    case 0x07: LoadSoundSlot("fightmx.voc", slot); break;
    case 0x08: LoadSoundSlot("hgunmx.voc", slot); break;
    case 0x09: LoadSoundSlot("cansplmx.voc", slot); break;
    case 0x0A: LoadSoundSlot("sailup.voc", slot); break;
    case 0x0B: LoadSoundSlot("saild2.voc", slot); break;
    case 0x0C: LoadSoundSlot("creak1.voc", slot); break;
    case 0x0D: LoadSoundSlot("creak2.voc", slot); break;
    case 0x0E: LoadSoundSlot("creak3.voc", slot); break;
    case 0x0F: LoadSoundSlot("seagull3.voc", slot); break;
    case 0x10: LoadSoundSlot("wheel2.voc", 4); break;
    case 0x11: LoadSoundSlot("splash.voc", slot); break;
    case 0x12: LoadSoundSlot("tavcheer.voc", slot); break;
    case 0x13: LoadSoundSlot("hrtychr.voc", slot); break;
    case 0x14: LoadSoundSlot("intromx.voc", slot); break;
    case 0x15: LoadSoundSlot("pgturn.voc", slot); break;
    case 0x16: LoadSoundSlot("swrdmx.voc", slot); break;
    case 0x17: LoadSoundSlot("cannon2.voc", slot); break;
    case 0x18: LoadSoundSlot("constr2.voc", slot); break;
    case 0x19: LoadSoundSlot("crewang.voc", slot); break;
    case 0x1A: LoadSoundSlot("crewgrum.voc", slot); break;
    case 0x1B: LoadSoundSlot("fixsail.voc", slot); break;
    case 0x1C: LoadSoundSlot("can1.voc", slot); break;
    case 0x1D: LoadSoundSlot("can2.voc", slot); break;
    case 0x1E: LoadSoundSlot("can3.voc", slot); break;
    case 0x1F: LoadSoundSlot("loadgm11.voc", slot); break;
    case 0x20: LoadSoundSlot("savegm11.voc", slot); break;
    case 0x21: LoadSoundSlot("collisi2.voc", slot); break;
    case 0x22: LoadSoundSlot("lightn2.voc", slot); break;
    case 0x23: LoadSoundSlot("thund1.voc", slot); break;
    case 0x24: LoadSoundSlot("rolthund.voc", slot); break;
    case 0x25: LoadSoundSlot("gdp11.voc", slot); break;
    default:
        QuitToDos();
        break;
    }
    AIL_init_sample(g_sampleSlots[index]);
    AIL_set_sample_type(g_sampleSlots[index], 0, 0);
    AIL_set_sample_address(g_sampleSlots[index], g_soundSlotData[slot], g_soundSlotSize[slot]);
    switch (soundId) {
    case 1:
    case 28:
    case 29:
    case 30:
    case 36:
        SetSoundSlotPan(slot, g_fireSpriteUnk);
        g_fireSpriteUnk = 0x40;
        break;
    case 12:
    case 13:
    case 14:
    case 15:
        roll = RandomBelow(3);
        if (roll == 0)
            SetSoundSlotPan(slot, 0x40);
        if (roll == 1)
            SetSoundSlotPan(slot, 0x10);
        if (roll == 2)
            SetSoundSlotPan(slot, 0x70);
        break;
    default:
        break;
    }
    AIL_set_sample_volume(g_sampleSlots[index], 100);
    if (soundId == 15)
        SetRandomSoundSlotVolume(slot);
    AIL_start_sample(g_sampleSlots[index]);
}

/* FUNCTION: HST 0x000115F8 */
int CalcCannonTons(void)
{
    float tons;
    int i;

    tons = 0;
    for (i = 0; i < 8; i++)
        tons += g_playerBatteries[i].gunCount * g_cannonTypes[g_playerBatteries[i].cannonTypeUnk].classFactorUnk;
    return tons;
}

/* FUNCTION: HST 0x00011659 */
int CalcSupplyTons(void)
{
    HwFloat tons;

    tons = 0;
    tons += (float)g_player.planks / 10.0;
    HW_STORED(tons);
    tons += (float)g_player.sailcloth / 10.0;
    HW_STORED(tons);
    tons += (float)g_player.roundAmmo / 50.0;
    HW_STORED(tons);
    tons += (float)g_player.chainAmmo / 50.0;
    HW_STORED(tons);
    tons += (float)g_player.grapeAmmo / 50.0;
    HW_STORED(tons);
    tons += (float)g_player.meat / 500.0;
    HW_STORED(tons);
    tons += (float)g_player.fruitStock / 500.0;
    HW_STORED(tons);
    tons += (float)g_player.water / 500.0;
    HW_STORED(tons);
    tons += (float)g_player.rum / 500.0;
    HW_STORED(tons);
    tons += (float)g_player.smallArms / 10.0;
    return tons;
}

/* FUNCTION: HST 0x00011775 */
int CalcPassengerTons(void)
{
    float tons;
    int i;

    tons = 0;
    for (i = 0; i < g_player.passengerCount; i++)
        tons = g_passengers[i].refUnk + tons;
    if (g_player.passengerCount > 0)
        tons += 1.0;
    return tons;
}

/* FUNCTION: HST 0x000117CD */
int CalcCargoTons(void)
{
    float tons;

    tons = g_player.cargo[0];
    tons = g_player.cargo[1] + tons;
    tons = g_player.cargo[2] + tons;
    tons = g_player.cargo[3] + tons;
    tons = g_player.cargo[4] + tons;
    tons = g_player.cargo[5] + tons;
    tons = g_player.cargo[6] + tons;
    tons = g_player.cargo[7] + tons;
    tons = g_player.cargo[8] + tons;
    tons = g_player.cargo[9] + tons;
    tons = g_player.cargo[10] + tons;
    tons = g_player.cargo[11] + tons;
    tons = g_player.cargo[12] + tons;
    tons = g_player.cargo[13] + tons;
    tons = g_player.cargo[14] + tons;
    return tons;
}

/* FUNCTION: HST 0x000118B7 */
int CalcTotalTons(void)
{
    float cannonTons;
    float supplyTons;
    float passengerTons;
    float cargoTons;

    cannonTons = CalcCannonTons();
    supplyTons = CalcSupplyTons();
    passengerTons = CalcPassengerTons();
    cargoTons = CalcCargoTons();
    return cannonTons + supplyTons + passengerTons + cargoTons;
}

/* FUNCTION: HST 0x00011927 */
void RollYearLedger(void)
{
    g_ledgers[1].expense0Unk = g_ledgers[0].expense0Unk;
    g_ledgers[1].expense1Unk = g_ledgers[0].expense1Unk;
    g_ledgers[1].expense2Unk = g_ledgers[0].expense2Unk;
    g_ledgers[1].expense3Unk = g_ledgers[0].expense3Unk;
    g_ledgers[1].expense4Unk = g_ledgers[0].expense4Unk;
    g_ledgers[1].expense5Unk = g_ledgers[0].expense5Unk;
    g_ledgers[1].expense6Unk = g_ledgers[0].expense6Unk;
    g_ledgers[1].expense7Unk = g_ledgers[0].expense7Unk;
    g_ledgers[1].expense8Unk = g_ledgers[0].expense8Unk;
    g_ledgers[1].income9Unk = g_ledgers[0].income9Unk;
    g_ledgers[1].income10Unk = g_ledgers[0].income10Unk;
    g_ledgers[1].income11Unk = g_ledgers[0].income11Unk;
    g_ledgers[1].income12Unk = g_ledgers[0].income12Unk;
    g_ledgers[1].passengerIncomeUnk = g_ledgers[0].passengerIncomeUnk;
    g_ledgers[1].openingGold = g_ledgers[0].openingGold;
    g_ledgers[0].expense0Unk = 0;
    g_ledgers[0].expense1Unk = 0;
    g_ledgers[0].expense2Unk = 0;
    g_ledgers[0].expense3Unk = 0;
    g_ledgers[0].expense4Unk = 0;
    g_ledgers[0].expense5Unk = 0;
    g_ledgers[0].expense6Unk = 0;
    g_ledgers[0].expense7Unk = 0;
    g_ledgers[0].expense8Unk = 0;
    g_ledgers[0].income9Unk = 0;
    g_ledgers[0].income10Unk = 0;
    g_ledgers[0].income11Unk = 0;
    g_ledgers[0].income12Unk = 0;
    g_ledgers[0].passengerIncomeUnk = 0;
    g_ledgers[0].openingGold = g_player.gold;
}

/* FUNCTION: HST 0x00011A2A */
void RaiseEstatePricesUnk(void)
{
    int roll;
    HwFloat factor;

    roll = RandomBelow(7);
    factor = roll * 0.01;
    g_estatePriceUnk0 = (1.0 + factor) * g_estatePriceUnk0;
    roll = RandomBelow(7);
    factor = roll * 0.01;
    g_estatePriceUnk1 = (1.0 + factor) * g_estatePriceUnk1;
    roll = RandomBelow(7);
    factor = roll * 0.01;
    g_estatePriceUnk2 = (1.0 + factor) * g_estatePriceUnk2;
}

/* FUNCTION: HST 0x00011AD1 */
/* Each good of each port: a random factor from 0.90 to 1.10 scales its base stock, and the price goes back to
 * its base. The fifteen goods are written out one after another, as the original is. */
void ResetPortGoods(void)
{
    int port;
    float factor;
    int roll;

    for (port = 0; port < 62; port++) {
        roll = RandomBelow(21) + 90;
        factor = roll * 0.01;
        g_ports[port].goodStock[0] = g_ports[port].goodStockBase[0] * factor;
        g_ports[port].goodPrice[0] = g_ports[port].goodPriceBase[0];
        roll = RandomBelow(21) + 90;
        factor = roll * 0.01;
        g_ports[port].goodStock[1] = g_ports[port].goodStockBase[1] * factor;
        g_ports[port].goodPrice[1] = g_ports[port].goodPriceBase[1];
        roll = RandomBelow(21) + 90;
        factor = roll * 0.01;
        g_ports[port].goodStock[2] = g_ports[port].goodStockBase[2] * factor;
        g_ports[port].goodPrice[2] = g_ports[port].goodPriceBase[2];
        roll = RandomBelow(21) + 90;
        factor = roll * 0.01;
        g_ports[port].goodStock[3] = g_ports[port].goodStockBase[3] * factor;
        g_ports[port].goodPrice[3] = g_ports[port].goodPriceBase[3];
        roll = RandomBelow(21) + 90;
        factor = roll * 0.01;
        g_ports[port].goodStock[4] = g_ports[port].goodStockBase[4] * factor;
        g_ports[port].goodPrice[4] = g_ports[port].goodPriceBase[4];
        roll = RandomBelow(21) + 90;
        factor = roll * 0.01;
        g_ports[port].goodStock[5] = g_ports[port].goodStockBase[5] * factor;
        g_ports[port].goodPrice[5] = g_ports[port].goodPriceBase[5];
        roll = RandomBelow(21) + 90;
        factor = roll * 0.01;
        g_ports[port].goodStock[6] = g_ports[port].goodStockBase[6] * factor;
        g_ports[port].goodPrice[6] = g_ports[port].goodPriceBase[6];
        roll = RandomBelow(21) + 90;
        factor = roll * 0.01;
        g_ports[port].goodStock[7] = g_ports[port].goodStockBase[7] * factor;
        g_ports[port].goodPrice[7] = g_ports[port].goodPriceBase[7];
        roll = RandomBelow(21) + 90;
        factor = roll * 0.01;
        g_ports[port].goodStock[8] = g_ports[port].goodStockBase[8] * factor;
        g_ports[port].goodPrice[8] = g_ports[port].goodPriceBase[8];
        roll = RandomBelow(21) + 90;
        factor = roll * 0.01;
        g_ports[port].goodStock[9] = g_ports[port].goodStockBase[9] * factor;
        g_ports[port].goodPrice[9] = g_ports[port].goodPriceBase[9];
        roll = RandomBelow(21) + 90;
        factor = roll * 0.01;
        g_ports[port].goodStock[10] = g_ports[port].goodStockBase[10] * factor;
        g_ports[port].goodPrice[10] = g_ports[port].goodPriceBase[10];
        roll = RandomBelow(21) + 90;
        factor = roll * 0.01;
        g_ports[port].goodStock[11] = g_ports[port].goodStockBase[11] * factor;
        g_ports[port].goodPrice[11] = g_ports[port].goodPriceBase[11];
        roll = RandomBelow(21) + 90;
        factor = roll * 0.01;
        g_ports[port].goodStock[12] = g_ports[port].goodStockBase[12] * factor;
        g_ports[port].goodPrice[12] = g_ports[port].goodPriceBase[12];
        roll = RandomBelow(21) + 90;
        factor = roll * 0.01;
        g_ports[port].goodStock[13] = g_ports[port].goodStockBase[13] * factor;
        g_ports[port].goodPrice[13] = g_ports[port].goodPriceBase[13];
        roll = RandomBelow(21) + 90;
        factor = roll * 0.01;
        g_ports[port].goodStock[14] = g_ports[port].goodStockBase[14] * factor;
        g_ports[port].goodPrice[14] = g_ports[port].goodPriceBase[14];
    }
}
