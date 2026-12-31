typedef signed char s8;
#include <genesis.h>

#define MAX_WEAPONS 4
#define MAX_SUMMONS 3
#define MAX_ENEMIES 4
#define GRAVITY     FIX16(0.36)
#define JUMP_SPEED  FIX16(-7.0)
#define MOVE_SPEED  FIX16(2.2)
#define GROUND_Y    FIX16(176)
#define STAGE_GOAL  36000UL

#define T_EMPTY     1
#define T_GROUND_T  2
#define T_GROUND_B  3
#define T_FOG       4
#define T_GRAVE_T   5
#define T_GRAVE_B   6
#define T_TREE_T    7
#define T_TREE_M    8
#define T_TREE_B    9
#define T_MOUNT     10
#define T_CLOUD     11
#define T_MOON      12

#define T_ALIK_TL   13
#define T_ALIK_TR   14
#define T_ALIK_ML   15
#define T_ALIK_MR   16
#define T_ALIK_BL1  17
#define T_ALIK_BR1  18
#define T_ALIK_BL2  19
#define T_ALIK_BR2  20

#define T_ZMB_TL    21
#define T_ZMB_TR    22
#define T_ZMB_ML    23
#define T_ZMB_MR    24
#define T_ZMB_BL1   25
#define T_ZMB_BR1   26
#define T_ZMB_BL2   27
#define T_ZMB_BR2   28

#define T_SKL_TL    29
#define T_SKL_TR    30
#define T_SKL_M     31
#define T_SKL_B     32

#define T_BOSS_CRN  33
#define T_BOSS_FACE 34
#define T_BOSS_ARM  35
#define T_BOSS_CORE 36
#define T_BOSS_LEG  37
#define T_SHOT      38

typedef struct {
    bool active;
    fix16 x;
    u16 timer;
} SkeletonSummon;

typedef struct {
    bool active;
    fix16 x;
    s16 hp;
} Enemy;

typedef struct {
    bool active;
    fix16 x;
    s16 hp;
    s16 maxHp;
    s16 dir;
} Boss;

typedef struct {
    bool active;
    fix16 x;
    s16 dir;
} Projectile;

static const u32 tEmpty[8] = {
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000
};

static const u32 tGroundT[8] = {
    0x33333333, 0x22333223, 0x23332233, 0x11111111,
    0x22233222, 0x22233222, 0x22222222, 0x11111111
};

static const u32 tGroundB[8] = {
    0x12222122, 0x12222122, 0x11111111, 0x22122221,
    0x22122221, 0x11111111, 0x11121111, 0x11111111
};

static const u32 tFog[8] = {
    0x00000000, 0x00000000, 0x03300033, 0x33330333,
    0x03333330, 0x33333333, 0x33323332, 0x22222222
};

static const u32 tGraveT[8] = {
    0x00022000, 0x00233200, 0x02343320, 0x02343320,
    0x23444332, 0x02343320, 0x02343320, 0x02333320
};

static const u32 tGraveB[8] = {
    0x02333320, 0x02311320, 0x02333320, 0x02313320,
    0x02333320, 0x22333322, 0x22222222, 0x11111111
};

static const u32 tTreeT[8] = {
    0x10000001, 0x01001010, 0x00101100, 0x00011000,
    0x01011010, 0x00111100, 0x00011000, 0x00011000
};

static const u32 tTreeM[8] = {
    0x00011000, 0x00011010, 0x00011100, 0x00011000,
    0x00011000, 0x00111000, 0x00111000, 0x00111000
};

static const u32 tTreeB[8] = {
    0x00111000, 0x00111000, 0x00111100, 0x01111100,
    0x01111110, 0x11111110, 0x11111111, 0x11111111
};

static const u32 tMount[8] = {
    0x00000000, 0x00011000, 0x00122100, 0x01222210,
    0x12222221, 0x22222222, 0x22211222, 0x11111111
};

static const u32 tCloud[8] = {
    0x00000000, 0x00222000, 0x02232200, 0x22333220,
    0x22222222, 0x02222220, 0x00000000, 0x00000000
};

static const u32 tMoon[8] = {
    0x44444444, 0x44434444, 0x44444444, 0x44444344,
    0x44344444, 0x44444444, 0x44443444, 0x44444444
};

static const u32 tAlikTL[8] = {
    0x00011111, 0x00155566, 0x01111111, 0x00044444,
    0x00444444, 0x00441144, 0x00441144, 0x00044411
};

static const u32 tAlikTR[8] = {
    0x11110000, 0x55511000, 0x11111100, 0x44430000,
    0x44443000, 0x41143000, 0x41143000, 0x14430000
};

static const u32 tAlikML[8] = {
    0x00041414, 0x00004444, 0x05555664, 0x55555664,
    0x55455666, 0x55055566, 0x00055555, 0x00055665
};

static const u32 tAlikMR[8] = {
    0x41400000, 0x44000000, 0x46655500, 0x46655550,
    0x66655450, 0x66555050, 0x55555000, 0x56655000
};

static const u32 tAlikBL1[8] = {
    0x00055500, 0x00055000, 0x00555000, 0x00111000,
    0x00111000, 0x01111000, 0x01111100, 0x11111100
};

static const u32 tAlikBR1[8] = {
    0x00555000, 0x00055000, 0x00055500, 0x00011100,
    0x00011100, 0x00011110, 0x00011110, 0x00011111
};

static const u32 tAlikBL2[8] = {
    0x00005550, 0x00005500, 0x00055500, 0x00011100,
    0x00011100, 0x00111100, 0x00111100, 0x00111110
};

static const u32 tAlikBR2[8] = {
    0x05550000, 0x00550000, 0x00550000, 0x00111000,
    0x00111000, 0x00111100, 0x00111100, 0x00111100
};

static const u32 tZmbTL[8] = {
    0x00018888, 0x00188888, 0x00077777, 0x00777777,
    0x00771177, 0x00771177, 0x00777711, 0x00077777
};

static const u32 tZmbTR[8] = {
    0x88810000, 0x88881000, 0x77720000, 0x77772000,
    0x71172000, 0x71172000, 0x17720000, 0x77720000
};

static const u32 tZmbML[8] = {
    0x00071717, 0x08888888, 0x88788811, 0x88788888,
    0x00088188, 0x00088888, 0x00088818, 0x00088888
};

static const u32 tZmbMR[8] = {
    0x71700000, 0x88888000, 0x11888700, 0x88888700,
    0x88188000, 0x88888000, 0x81888000, 0x88888000
};

static const u32 tZmbBL1[8] = {
    0x00088800, 0x00888000, 0x00880000, 0x00111000,
    0x00111000, 0x01111000, 0x11111000, 0x11111000
};

static const u32 tZmbBR1[8] = {
    0x00888000, 0x00088800, 0x00008800, 0x00011100,
    0x00011100, 0x00011110, 0x00011111, 0x00011111
};

static const u32 tZmbBL2[8] = {
    0x00008880, 0x00008800, 0x00088000, 0x00011100,
    0x00011100, 0x00111100, 0x00111100, 0x00111100
};

static const u32 tZmbBR2[8] = {
    0x08880000, 0x00880000, 0x00880000, 0x00111000,
    0x00111000, 0x00111100, 0x00111100, 0x00111100
};

static const u32 tSklTL[8] = {
    0x00099999, 0x00999999, 0x00991199, 0x00991199,
    0x00999911, 0x00099999, 0x00091919, 0x00009999
};

static const u32 tSklTR[8] = {
    0x99940000, 0x99994000, 0x91194000, 0x91194000,
    0x19940000, 0x99940000, 0x91900000, 0x99000000
};

static const u32 tSklM[8] = {
    0x09999990, 0x90911909, 0x90999909, 0x00911900,
    0x00999900, 0x00099000, 0x00999900, 0x00900900
};

static const u32 tSklB[8] = {
    0x00900900, 0x00900900, 0x00900900, 0x00900900,
    0x00900900, 0x09900990, 0x09900990, 0x00000000
};

static const u32 tBossCrn[8] = {
    0x06006006, 0x06666666, 0x66466466, 0x66666666,
    0x11111111, 0x16666661, 0x11111111, 0x44444444
};

static const u32 tBossFace[8] = {
    0x44444444, 0x41144114, 0x41644614, 0x41144114,
    0x44411444, 0x44411444, 0x41414144, 0x04444440
};

static const u32 tBossArm[8] = {
    0x66666666, 0x61111116, 0x61333316, 0x61333316,
    0x11111111, 0x12222221, 0x12266221, 0x11111111
};

static const u32 tBossCore[8] = {
    0x11111111, 0x16666661, 0x16444461, 0x16466461,
    0x16444461, 0x16666661, 0x11111111, 0x22266222
};

static const u32 tBossLeg[8] = {
    0x12211221, 0x12211221, 0x11111111, 0x13311331,
    0x13311331, 0x16611661, 0x11111111, 0x11100111
};

static const u32 tShot[8] = {
    0x00000000, 0x00044000, 0x00499400, 0x49999994,
    0x49999994, 0x00499400, 0x00044000, 0x00000000
};

static const u16 stageLead[16] = {
    294, 0, 349, 330, 294, 0, 277, 294,
    440, 0, 466, 440, 349, 330, 277, 0
};

static const u16 stageBass[16] = {
    147, 147, 147, 147, 117, 117, 110, 110,
    147, 147, 156, 156, 110, 110, 139, 110
};

static const u16 bossLead[16] = {
    294, 311, 294, 277, 294, 440, 466, 440,
    349, 330, 311, 294, 277, 294, 330, 277
};

static const u16 bossBass[16] = {
    147, 220, 147, 220, 156, 233, 156, 233,
    110, 165, 110, 165, 139, 208, 110, 139
};

static const char *weaponNames[MAX_WEAPONS] = {
    "SABRE 1810",
    "MOSQUETE  ",
    "CORRENTE  ",
    "BAIONETA  "
};

static const char *diffNames[3] = {
    "FACIL  ",
    "NORMAL ",
    "DIFICIL"
};

static const char *stageNames[10] = {
    "1. CEMITERIO VALA ",
    "2. TRINCHEIRA 1810",
    "3. CAPELA QUEIMADA",
    "4. ARTILHARIA     ",
    "5. CATACUMBA      ",
    "6. PONTE RIO NEGRO",
    "7. HOSPITAL CAMPO ",
    "8. MURALHA FORTE  ",
    "9. MAUSOLEU IMPER.",
    "10. OSSARIO FINAL "
};

static const char *bossNames[10] = {
    "COVEIRO DE FERRO  ",
    "SARGENTO SEM ROSTO",
    "FREI DO SINO      ",
    "ARTILHEIRO BRONZE ",
    "CORONEL EMPAREDADO",
    "BARQUEIRO POLVORA ",
    "CIRURGIAO DA SERRA",
    "SENTINELA DA TORRE",
    "DUQUE DE MARMORE  ",
    "MARECHAL DOS OSSOS"
};

static const u32 stageSkyColors[10] = {
    0x0C0818, 0x180E0A, 0x1C0608, 0x161108, 0x080F14,
    0x06131C, 0x0A150C, 0x110E1A, 0x160A18, 0x1E0408
};

static fix16 playerX;
static fix16 playerY;
static fix16 playerVy;
static s16 facing;
static bool moving;

static u8 stage;
static u8 lives;
static u8 armor;
static u8 continues;
static u8 weapon;
static u8 soul;
static u8 difficulty;
static u8 soundOn;
static u8 volume;
static bool inMenu;
static bool gameOver;
static bool victory;

static u16 attackTimer;
static u32 stageFrames;
static u32 distancePx;
static u16 spawnTimer;
static u16 shakeTimer;
static u16 sfxTimer;
static u16 musicTick;
static u8 musicStep;
static u16 startAnimTimer;

static SkeletonSummon summons[MAX_SUMMONS];
static Enemy enemies[MAX_ENEMIES];
static Boss boss;
static Projectile shot;

static void playBeep(u16 freq) {
    if (!soundOn || volume == 0) return;
    sfxTimer = 6;
    PSG_setEnvelope(0, volume);
    PSG_setFrequency(0, freq);
}

static void setupPaletteForStage(void) {
    PAL_setColor(0, RGB24_TO_VDPCOLOR(stageSkyColors[stage]));
    PAL_setColor(1, RGB24_TO_VDPCOLOR(0x14111B));
    PAL_setColor(2, RGB24_TO_VDPCOLOR(0x3B3748));
    PAL_setColor(3, RGB24_TO_VDPCOLOR(0x6D687E));
    PAL_setColor(4, RGB24_TO_VDPCOLOR(0xF0EBD6));
    PAL_setColor(5, RGB24_TO_VDPCOLOR(0x244B84));
    PAL_setColor(6, RGB24_TO_VDPCOLOR(0xC22E24));
    PAL_setColor(7, RGB24_TO_VDPCOLOR(0x639A5B));
    PAL_setColor(8, RGB24_TO_VDPCOLOR(0x4E3A26));
    PAL_setColor(9, RGB24_TO_VDPCOLOR(0x78E4FF));
    PAL_setColor(15, RGB24_TO_VDPCOLOR(0xF7F4EA));
}

static void triggerStartAnim(void) {
    startAnimTimer = 42;
    shakeTimer = 14;
    playBeep(294);
}

static void updateStartAnim(void) {
    if (startAnimTimer == 0) return;
    startAnimTimer--;

    if (soundOn && volume > 0) {
        if (startAnimTimer == 30) {
            PSG_setEnvelope(0, volume);
            PSG_setFrequency(0, 349);
        } else if (startAnimTimer == 18) {
            PSG_setEnvelope(0, volume);
            PSG_setFrequency(0, 440);
        } else if (startAnimTimer == 6) {
            PSG_setEnvelope(0, 0);
        }
    }

    if (startAnimTimer > 32) {
        PAL_setColor(0, RGB24_TO_VDPCOLOR(0x521218));
        PAL_setColor(4, RGB24_TO_VDPCOLOR(0xFFFFFF));
    } else if (startAnimTimer > 20) {
        PAL_setColor(0, RGB24_TO_VDPCOLOR(0x2A0A12));
        PAL_setColor(4, RGB24_TO_VDPCOLOR(0xF5D9A8));
    } else if (startAnimTimer == 0) {
        setupPaletteForStage();
    }

    u16 step = (42 - startAnimTimer) / 3;
    VDP_clearTextLine(8);
    VDP_clearTextLine(14);
    if (startAnimTimer > 4) {
        s16 leftCol  = (s16)(18 - step);
        s16 rightCol = (s16)(21 + step);
        if (leftCol >= 1)   VDP_drawText("<<*", leftCol, 8);
        if (rightCol <= 36) VDP_drawText("*>>", rightCol, 8);
        if (leftCol >= 1)   VDP_drawText("<<*", leftCol, 14);
        if (rightCol <= 36) VDP_drawText("*>>", rightCol, 14);
    }
}

static void updateDarkMusic(void) {
    if (sfxTimer > 0) {
        sfxTimer--;
        if (sfxTimer == 0 && startAnimTimer == 0) PSG_setEnvelope(0, 0);
    }

    if (!soundOn || volume == 0 || inMenu) {
        PSG_setEnvelope(1, 0);
        PSG_setEnvelope(2, 0);
        return;
    }

    u16 stepFrames = boss.active ? 9 : 15;
    musicTick++;
    if (musicTick < stepFrames) return;
    musicTick = 0;

    u16 lead = boss.active ? bossLead[musicStep] : stageLead[musicStep];
    u16 bass = boss.active ? bossBass[musicStep] : stageBass[musicStep];
    u8 musicVol = (volume > 2) ? (volume - 2) : 1;

    if (lead > 0) {
        PSG_setEnvelope(1, musicVol);
        PSG_setFrequency(1, lead);
    } else {
        PSG_setEnvelope(1, 0);
    }

    if (bass > 0) {
        PSG_setEnvelope(2, (musicVol > 1) ? (musicVol - 1) : 1);
        PSG_setFrequency(2, bass);
    } else {
        PSG_setEnvelope(2, 0);
    }

    musicStep = (musicStep + 1) & 15;
}

static void loadCustomTiles(void) {
    VDP_loadTileData(tEmpty,    T_EMPTY,     1, CPU);
    VDP_loadTileData(tGroundT,  T_GROUND_T,  1, CPU);
    VDP_loadTileData(tGroundB,  T_GROUND_B,  1, CPU);
    VDP_loadTileData(tFog,      T_FOG,       1, CPU);
    VDP_loadTileData(tGraveT,   T_GRAVE_T,   1, CPU);
    VDP_loadTileData(tGraveB,   T_GRAVE_B,   1, CPU);
    VDP_loadTileData(tTreeT,    T_TREE_T,    1, CPU);
    VDP_loadTileData(tTreeM,    T_TREE_M,    1, CPU);
    VDP_loadTileData(tTreeB,    T_TREE_B,    1, CPU);
    VDP_loadTileData(tMount,    T_MOUNT,     1, CPU);
    VDP_loadTileData(tCloud,    T_CLOUD,     1, CPU);
    VDP_loadTileData(tMoon,     T_MOON,      1, CPU);

    VDP_loadTileData(tAlikTL,   T_ALIK_TL,   1, CPU);
    VDP_loadTileData(tAlikTR,   T_ALIK_TR,   1, CPU);
    VDP_loadTileData(tAlikML,   T_ALIK_ML,   1, CPU);
    VDP_loadTileData(tAlikMR,   T_ALIK_MR,   1, CPU);
    VDP_loadTileData(tAlikBL1,  T_ALIK_BL1,  1, CPU);
    VDP_loadTileData(tAlikBR1,  T_ALIK_BR1,  1, CPU);
    VDP_loadTileData(tAlikBL2,  T_ALIK_BL2,  1, CPU);
    VDP_loadTileData(tAlikBR2,  T_ALIK_BR2,  1, CPU);

    VDP_loadTileData(tZmbTL,    T_ZMB_TL,    1, CPU);
    VDP_loadTileData(tZmbTR,    T_ZMB_TR,    1, CPU);
    VDP_loadTileData(tZmbML,    T_ZMB_ML,    1, CPU);
    VDP_loadTileData(tZmbMR,    T_ZMB_MR,    1, CPU);
    VDP_loadTileData(tZmbBL1,   T_ZMB_BL1,   1, CPU);
    VDP_loadTileData(tZmbBR1,   T_ZMB_BR1,   1, CPU);
    VDP_loadTileData(tZmbBL2,   T_ZMB_BL2,   1, CPU);
    VDP_loadTileData(tZmbBR2,   T_ZMB_BR2,   1, CPU);

    VDP_loadTileData(tSklTL,    T_SKL_TL,    1, CPU);
    VDP_loadTileData(tSklTR,    T_SKL_TR,    1, CPU);
    VDP_loadTileData(tSklM,     T_SKL_M,     1, CPU);
    VDP_loadTileData(tSklB,     T_SKL_B,     1, CPU);

    VDP_loadTileData(tBossCrn,  T_BOSS_CRN,  1, CPU);
    VDP_loadTileData(tBossFace, T_BOSS_FACE, 1, CPU);
    VDP_loadTileData(tBossArm,  T_BOSS_ARM,  1, CPU);
    VDP_loadTileData(tBossCore, T_BOSS_CORE, 1, CPU);
    VDP_loadTileData(tBossLeg,  T_BOSS_LEG,  1, CPU);
    VDP_loadTileData(tShot,     T_SHOT,      1, CPU);
}

static void drawScenery(void) {
    setupPaletteForStage();
    for (u16 y = 7; y < 25; y++) {
        for (u16 x = 0; x < 40; x++) {
            VDP_setTileMapXY(BG_B, T_EMPTY, x, y);
        }
    }

    for (u16 dy = 0; dy < 4; dy++) {
        for (u16 dx = 0; dx < 4; dx++) {
            if ((dx == 0 || dx == 3) && (dy == 0 || dy == 3)) continue;
            VDP_setTileMapXY(BG_B, T_MOON, 32 + dx, 7 + dy);
        }
    }

    for (u16 x = 1; x < 39; x += 7) {
        VDP_setTileMapXY(BG_B, T_CLOUD, x, 9 + (x & 1));
        VDP_setTileMapXY(BG_B, T_CLOUD, x + 1, 9 + (x & 1));
    }

    for (u16 x = 0; x < 40; x += 3) {
        VDP_setTileMapXY(BG_B, T_MOUNT, x, 18);
    }

    for (u16 x = 2; x < 39; x += 9) {
        VDP_setTileMapXY(BG_B, T_TREE_T, x, 19);
        VDP_setTileMapXY(BG_B, T_TREE_M, x, 20);
        VDP_setTileMapXY(BG_B, T_TREE_B, x, 21);
    }
    for (u16 x = 5; x < 39; x += 6) {
        VDP_setTileMapXY(BG_B, T_GRAVE_T, x, 20);
        VDP_setTileMapXY(BG_B, T_GRAVE_B, x, 21);
    }

    for (u16 x = 0; x < 40; x++) {
        VDP_setTileMapXY(BG_B, T_FOG,      x, 22);
        VDP_setTileMapXY(BG_B, T_GROUND_T, x, 23);
        VDP_setTileMapXY(BG_B, T_GROUND_B, x, 24);
    }
}

static void spawnBoss(void) {
    boss.active = TRUE;
    boss.x = FIX16(256);
    boss.maxHp = 14 + stage * 4 + difficulty * 6;
    boss.hp = boss.maxHp;
    boss.dir = -1;
    musicStep = 0;
    musicTick = 0;
    playBeep(140);
}

static void initStage(u8 st) {
    stage = st;
    stageFrames = 0;
    distancePx = 0;
    spawnTimer = 50;
    boss.active = FALSE;
    shot.active = FALSE;
    musicStep = 0;
    musicTick = 0;
    for (u16 i = 0; i < MAX_ENEMIES; i++) enemies[i].active = FALSE;
    for (u16 i = 0; i < MAX_SUMMONS; i++) summons[i].active = FALSE;
    drawScenery();
}

static void resetGame(void) {
    playerX = FIX16(40);
    playerY = GROUND_Y;
    playerVy = FIX16(0);
    facing = 1;
    moving = FALSE;
    lives = 3;
    armor = 3;
    continues = 3;
    weapon = 0;
    soul = 100;
    difficulty = 1;
    soundOn = 1;
    volume = 10;
    inMenu = FALSE;
    gameOver = FALSE;
    victory = FALSE;
    attackTimer = 0;
    shakeTimer = 0;
    sfxTimer = 0;
    startAnimTimer = 0;
    initStage(0);
}

static void triggerEskeletonOfDeath(void) {
    if (soul < 50) return;
    soul -= 50;
    shakeTimer = 18;
    playBeep(190);
    for (u16 i = 0; i < MAX_SUMMONS; i++) {
        summons[i].active = TRUE;
        summons[i].x = playerX + FIX16(facing * (20 + i * 26));
        summons[i].timer = 300;
    }
}

static void drawEntities(void) {
    for (u16 y = 13; y <= 22; y++) {
        for (u16 x = 0; x < 40; x++) {
            VDP_setTileMapXY(BG_A, T_EMPTY, x, y);
        }
    }

    u8 step = moving && ((stageFrames >> 3) & 1);

    s16 pcol = fix16ToInt(playerX) / 8;
    s16 prow = 20 - (fix16ToInt(GROUND_Y - playerY) / 16);
    if (pcol < 1) pcol = 1;
    if (pcol > 36) pcol = 36;
    if (prow < 13) prow = 13;

    VDP_setTileMapXY(BG_A, T_ALIK_TL, pcol,     prow);
    VDP_setTileMapXY(BG_A, T_ALIK_TR, pcol + 1, prow);
    VDP_setTileMapXY(BG_A, T_ALIK_ML, pcol,     prow + 1);
    VDP_setTileMapXY(BG_A, T_ALIK_MR, pcol + 1, prow + 1);
    VDP_setTileMapXY(BG_A, step ? T_ALIK_BL2 : T_ALIK_BL1, pcol,     prow + 2);
    VDP_setTileMapXY(BG_A, step ? T_ALIK_BR2 : T_ALIK_BR1, pcol + 1, prow + 2);

    if (attackTimer > 0) {
        s16 acol = (facing > 0) ? (pcol + 2) : (pcol - 1);
        if (acol >= 1 && acol <= 38) {
            VDP_setTileMapXY(BG_A, T_SHOT, acol, prow + 1);
        }
    }

    if (shot.active) {
        s16 scol = fix16ToInt(shot.x) / 8;
        if (scol >= 1 && scol <= 38) {
            VDP_setTileMapXY(BG_A, T_SHOT, scol, prow + 1);
        }
    }

    u8 zstep = (stageFrames >> 4) & 1;
    for (u16 i = 0; i < MAX_ENEMIES; i++) {
        if (!enemies[i].active) continue;
        s16 ecol = fix16ToInt(enemies[i].x) / 8;
        if (ecol >= 1 && ecol <= 37) {
            VDP_setTileMapXY(BG_A, T_ZMB_TL, ecol,     20);
            VDP_setTileMapXY(BG_A, T_ZMB_TR, ecol + 1, 20);
            VDP_setTileMapXY(BG_A, T_ZMB_ML, ecol,     21);
            VDP_setTileMapXY(BG_A, T_ZMB_MR, ecol + 1, 21);
            VDP_setTileMapXY(BG_A, zstep ? T_ZMB_BL2 : T_ZMB_BL1, ecol,     22);
            VDP_setTileMapXY(BG_A, zstep ? T_ZMB_BR2 : T_ZMB_BR1, ecol + 1, 22);
        }
    }

    for (u16 i = 0; i < MAX_SUMMONS; i++) {
        if (!summons[i].active) continue;
        s16 kcol = fix16ToInt(summons[i].x) / 8;
        if (kcol >= 1 && kcol <= 37) {
            VDP_setTileMapXY(BG_A, T_SKL_TL, kcol,     20);
            VDP_setTileMapXY(BG_A, T_SKL_TR, kcol + 1, 20);
            VDP_setTileMapXY(BG_A, T_SKL_M,  kcol,     21);
            VDP_setTileMapXY(BG_A, T_SKL_M,  kcol + 1, 21);
            VDP_setTileMapXY(BG_A, T_SKL_B,  kcol,     22);
            VDP_setTileMapXY(BG_A, T_SKL_B,  kcol + 1, 22);
        }
    }

    if (boss.active) {
        s16 bcol = fix16ToInt(boss.x) / 8;
        if (bcol >= 1 && bcol <= 35) {
            VDP_setTileMapXY(BG_A, T_BOSS_ARM,  bcol,     19);
            VDP_setTileMapXY(BG_A, T_BOSS_CRN,  bcol + 1, 19);
            VDP_setTileMapXY(BG_A, T_BOSS_CRN,  bcol + 2, 19);
            VDP_setTileMapXY(BG_A, T_BOSS_ARM,  bcol + 3, 19);

            VDP_setTileMapXY(BG_A, T_BOSS_ARM,  bcol,     20);
            VDP_setTileMapXY(BG_A, T_BOSS_FACE, bcol + 1, 20);
            VDP_setTileMapXY(BG_A, T_BOSS_FACE, bcol + 2, 20);
            VDP_setTileMapXY(BG_A, T_BOSS_ARM,  bcol + 3, 20);

            VDP_setTileMapXY(BG_A, T_BOSS_ARM,  bcol,     21);
            VDP_setTileMapXY(BG_A, T_BOSS_CORE, bcol + 1, 21);
            VDP_setTileMapXY(BG_A, T_BOSS_CORE, bcol + 2, 21);
            VDP_setTileMapXY(BG_A, T_BOSS_ARM,  bcol + 3, 21);

            VDP_setTileMapXY(BG_A, T_BOSS_LEG,  bcol,     22);
            VDP_setTileMapXY(BG_A, T_BOSS_LEG,  bcol + 1, 22);
            VDP_setTileMapXY(BG_A, T_BOSS_LEG,  bcol + 2, 22);
            VDP_setTileMapXY(BG_A, T_BOSS_LEG,  bcol + 3, 22);
        }
    }
}

static void drawHud(void) {
    char buf[40];
    VDP_drawText("ALIKHIN: GUERRA DE 1810", 8, 0);
    VDP_drawText(stageNames[stage], 1, 1);

    sprintf(buf, "V:%d ARM:%d CONT:%d DIF:%s", lives, armor, continues, diffNames[difficulty]);
    VDP_drawText(buf, 1, 2);

    sprintf(buf, "ARMA:%s ALMA:%3d SOM:%s%2d", weaponNames[weapon], soul, soundOn ? "ON" : "OF", volume);
    VDP_drawText(buf, 1, 3);

    u16 sec = (u16)(stageFrames / 60);
    sprintf(buf, "TEMPO:%02d:%02d/10:00 DIST:%5lu", sec / 60, sec % 60, distancePx);
    VDP_drawText(buf, 1, 4);

    if (boss.active) {
        sprintf(buf, "CHEFE:%s HP:%02d", bossNames[stage], boss.hp);
        VDP_drawText(buf, 1, 5);
    } else {
        VDP_clearTextLine(5);
    }

    VDP_drawText("A:ATQ B:PULO C:ESKELETON CIMA:ARMA", 2, 26);
}

static void handleInput(u16 joy, u16 changed, u16 state) {
    if (joy != JOY_1) return;
    u16 pressed = changed & state;

    if (pressed & BUTTON_START) {
        triggerStartAnim();
        if (victory) {
            resetGame();
            return;
        }
        if (gameOver && continues > 0) {
            continues--;
            lives = 3;
            armor = 3;
            soul = 100;
            gameOver = FALSE;
            VDP_clearTextLine(11);
            VDP_clearTextLine(12);
        } else {
            inMenu = !inMenu;
            for (u16 l = 9; l <= 14; l++) VDP_clearTextLine(l);
        }
        return;
    }

    if (inMenu) {
        if (pressed & BUTTON_A) difficulty = (difficulty + 1) % 3;
        if (pressed & BUTTON_B) {
            volume = (volume + 2) % 12;
            soundOn = (volume > 0);
            playBeep(480);
        }
        if (pressed & BUTTON_C) weapon = (weapon + 1) % MAX_WEAPONS;
        if ((pressed & BUTTON_UP) && !boss.active) {
            inMenu = FALSE;
            for (u16 l = 9; l <= 14; l++) VDP_clearTextLine(l);
            spawnBoss();
        }
        return;
    }

    if (gameOver || victory) return;

    if (pressed & BUTTON_B) {
        if (playerY >= GROUND_Y) {
            playerVy = JUMP_SPEED;
            playBeep(420);
        }
    }
    if (pressed & BUTTON_A) {
        attackTimer = 12;
        playBeep(620);
        if (weapon == 1 && !shot.active) {
            shot.active = TRUE;
            shot.x = playerX + FIX16(facing * 16);
            shot.dir = facing;
        }
    }
    if (pressed & BUTTON_C) {
        triggerEskeletonOfDeath();
    }
    if (pressed & (BUTTON_UP | BUTTON_X)) {
        weapon = (weapon + 1) % MAX_WEAPONS;
        playBeep(520);
    }
}

static void hurtPlayer(void) {
    playBeep(110);
    shakeTimer = 10;
    if (armor > 1) {
        armor--;
    } else if (lives > 1) {
        lives--;
        armor = 3;
    } else {
        lives = 0;
        armor = 0;
        gameOver = TRUE;
    }
}

int main(bool hardReset) {
    VDP_setScreenWidth320();
    VDP_setTextPalette(PAL0);
    loadCustomTiles();
    resetGame();
    JOY_setEventHandler(handleInput);

    while (TRUE) {
        u16 pad = JOY_readJoypad(JOY_1);
        updateDarkMusic();
        updateStartAnim();

        if (shakeTimer > 0) {
            shakeTimer--;
            VDP_setHorizontalScroll(BG_B, (shakeTimer & 2) ? 3 : -3);
        } else {
            VDP_setHorizontalScroll(BG_B, -(s16)(distancePx / 8));
        }

        if (inMenu) {
            VDP_drawText("==== PAUSA / OPCOES (START VOLTA) ====", 1, 9);
            VDP_drawText("A: DIFICULDADE (FACIL/NORMAL/DIFICIL)", 1, 10);
            VDP_drawText("B: VOLUME E LIGA/DESLIGA MUSICA PSG", 1, 11);
            VDP_drawText("C: TROCAR ARMA DE 1810", 1, 12);
            VDP_drawText("CIMA: CHAMAR CHEFAO DA FASE (TESTE)", 1, 13);
        } else if (victory) {
            VDP_drawText("VITORIA NA GUERRA DE 1810!", 7, 11);
            VDP_drawText("APERTE START PARA JOGAR DE NOVO", 4, 12);
        } else if (gameOver) {
            VDP_drawText("FIM DE LINHA", 14, 11);
            VDP_drawText(continues > 0 ? "APERTE START PARA CONTINUE" : "SEM CONTINUES", 7, 12);
        } else {
            stageFrames++;
            if (!boss.active && stageFrames >= STAGE_GOAL && distancePx >= STAGE_GOAL) {
                spawnBoss();
            }

            moving = FALSE;
            if (pad & BUTTON_LEFT) {
                playerX -= MOVE_SPEED;
                facing = -1;
                moving = TRUE;
            } else if (pad & BUTTON_RIGHT) {
                playerX += MOVE_SPEED;
                facing = 1;
                distancePx += 2;
                moving = TRUE;
            }

            if (playerX < FIX16(8)) playerX = FIX16(8);
            if (playerX > FIX16(288)) playerX = FIX16(288);

            playerVy += GRAVITY;
            playerY += playerVy;
            if (playerY > GROUND_Y) {
                playerY = GROUND_Y;
                playerVy = FIX16(0);
            }

            if (attackTimer > 0) attackTimer--;

            if (shot.active) {
                shot.x += FIX16(shot.dir * 5.0);
                if (shot.x < FIX16(4) || shot.x > FIX16(312)) shot.active = FALSE;
            }

            if (!boss.active) {
                if (spawnTimer > 0) {
                    spawnTimer--;
                } else {
                    spawnTimer = (difficulty == 0) ? 130 : (difficulty == 1 ? 92 : 62);
                    for (u16 i = 0; i < MAX_ENEMIES; i++) {
                        if (!enemies[i].active) {
                            enemies[i].active = TRUE;
                            enemies[i].x = FIX16(296);
                            enemies[i].hp = 1 + difficulty;
                            break;
                        }
                    }
                }
            }

            s16 reach = (weapon == 2) ? 50 : 34;
            s16 dmg = (weapon == 3) ? 2 : 1;

            for (u16 i = 0; i < MAX_ENEMIES; i++) {
                if (!enemies[i].active) continue;
                enemies[i].x -= FIX16(1.1 + difficulty * 0.35);

                s16 d = fix16ToInt(enemies[i].x - playerX);
                if (d < 0) d = -d;

                if (attackTimer > 0 && d < reach) {
                    enemies[i].hp -= dmg;
                    if (enemies[i].hp <= 0) {
                        enemies[i].active = FALSE;
                        soul = (soul <= 85) ? (soul + 15) : 100;
                        continue;
                    }
                }

                if (shot.active) {
                    s16 sd = fix16ToInt(enemies[i].x - shot.x);
                    if (sd < 0) sd = -sd;
                    if (sd < 16) {
                        shot.active = FALSE;
                        enemies[i].active = FALSE;
                        soul = (soul <= 85) ? (soul + 15) : 100;
                        continue;
                    }
                }

                for (u16 s = 0; s < MAX_SUMMONS; s++) {
                    if (!summons[s].active) continue;
                    s16 kd = fix16ToInt(enemies[i].x - summons[s].x);
                    if (kd < 0) kd = -kd;
                    if (kd < 22) {
                        enemies[i].active = FALSE;
                        break;
                    }
                }

                if (enemies[i].active && d < 14 && playerY >= GROUND_Y - FIX16(10)) {
                    enemies[i].active = FALSE;
                    hurtPlayer();
                }

                if (enemies[i].x < FIX16(8)) enemies[i].active = FALSE;
            }

            if (boss.active) {
                boss.x += FIX16(boss.dir * (0.9 + difficulty * 0.25));
                if (boss.x < FIX16(48)) boss.dir = 1;
                if (boss.x > FIX16(272)) boss.dir = -1;

                s16 bd = fix16ToInt(boss.x - playerX);
                if (bd < 0) bd = -bd;

                if (attackTimer == 11 && bd < reach + 12) boss.hp -= dmg;
                if (shot.active) {
                    s16 sbd = fix16ToInt(boss.x - shot.x);
                    if (sbd < 0) sbd = -sbd;
                    if (sbd < 24) {
                        shot.active = FALSE;
                        boss.hp -= 2;
                    }
                }
                for (u16 s = 0; s < MAX_SUMMONS; s++) {
                    if (summons[s].active && (stageFrames % 30 == 0)) {
                        s16 kbd = fix16ToInt(boss.x - summons[s].x);
                        if (kbd < 0) kbd = -kbd;
                        if (kbd < 28) boss.hp -= 1;
                    }
                }

                if (bd < 18 && playerY >= GROUND_Y - FIX16(10) && (stageFrames % 45 == 0)) {
                    hurtPlayer();
                }

                if (boss.hp <= 0) {
                    boss.active = FALSE;
                    if (stage == 9) {
                        victory = TRUE;
                    } else {
                        initStage(stage + 1);
                    }
                }
            }

            for (u16 i = 0; i < MAX_SUMMONS; i++) {
                if (summons[i].active) {
                    summons[i].x += FIX16(facing * 1.5);
                    if (summons[i].x < FIX16(8)) summons[i].x = FIX16(292);
                    if (summons[i].x > FIX16(296)) summons[i].x = FIX16(8);
                    summons[i].timer--;
                    if (summons[i].timer == 0) summons[i].active = FALSE;
                }
            }

            drawEntities();
        }

        drawHud();
        SYS_doVBlankProcess();
    }
    return 0;
}
