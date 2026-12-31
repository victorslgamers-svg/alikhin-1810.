Abaixo está o src/main.c completo e pronto para copiar e salvar no seu repositório do GitHub (este chat não gera anexo binário direto para download, então o caminho para baixar o rom.bin compilado é colar o código em src/main.c e baixar o artefato alikhin_1810_rom na aba Actions).
Esta versão mantém os tiles gráficos na VRAM, as 10 fases, os 10 chefões, as 4 armas, a magia Eskeleton of Death, o menu de dificuldade e som no START e adiciona um sequenciador de música sombria no chip PSG do Mega Drive:
• Canal 1 (melodia) e Canal 2 (baixo) tocam continuamente a marcha fúnebre em Ré menor durante as fases.
• Quando o chefão aparece, a trilha muda automaticamente para um tema mais rápido e tenso.
• Canal 0 fica reservado para os efeitos sonoros (golpe, pulo, dano e invocação) sem cortar a música, e o controle B na tela de pausa (START) ajusta o volume ou desliga o áudio inteiro.

Código completo (src/main.c)

c
#include <genesis.h>

#define MAX_WEAPONS 4
#define MAX_SUMMONS 3
#define MAX_ENEMIES 4
#define GRAVITY     FIX16(0.36)
#define JUMP_SPEED  FIX16(-6.9)
#define MOVE_SPEED  FIX16(2.2)
#define GROUND_Y    FIX16(176)
#define STAGE_GOAL  36000UL

#define TILE_EMPTY   1
#define TILE_GROUND  2
#define TILE_GRAVE   3
#define TILE_MOON    4
#define TILE_SKULL   5
#define TILE_COAT    6
#define TILE_ENEMY_H 7
#define TILE_ENEMY_B 8
#define TILE_ALLY_H  9
#define TILE_BOSS    10
#define TILE_SHOT    11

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

static const u32 tileEmpty[8] = {
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000
};

static const u32 tileGround[8] = {
    0x22222222, 0x23322332, 0x23322332, 0x11111111,
    0x22332233, 0x22332233, 0x11111111, 0x11111111
};

static const u32 tileGrave[8] = {
    0x00222200, 0x02333320, 0x02311320, 0x02333320,
    0x02313320, 0x02333320, 0x22222222, 0x11111111
};

static const u32 tileMoon[8] = {
    0x00444400, 0x04444440, 0x44434444, 0x44444444,
    0x44443444, 0x44444444, 0x04444440, 0x00444400
};

static const u32 tileSkull[8] = {
    0x04444440, 0x44444444, 0x41144114, 0x41144114,
    0x44411444, 0x04444440, 0x04141440, 0x00444400
};

static const u32 tileCoat[8] = {
    0x05544550, 0x55544555, 0x55666655, 0x55544555,
    0x05555550, 0x05500550, 0x01100110, 0x11100111
};

static const u32 tileEnemyH[8] = {
    0x07777770, 0x77777777, 0x71177117, 0x77777777,
    0x77111177, 0x07777770, 0x07171770, 0x00777700
};

static const u32 tileEnemyB[8] = {
    0x08877880, 0x88888888, 0x88111188, 0x08888880,
    0x08800880, 0x08800880, 0x01100110, 0x11100111
};

static const u32 tileAllyH[8] = {
    0x09999990, 0x99999999, 0x91199119, 0x99911999,
    0x09999990, 0x09191990, 0x00900900, 0x09900990
};

static const u32 tileBoss[8] = {
    0x66666666, 0x64444446, 0x64144146, 0x64444446,
    0x64111146, 0x66444466, 0x66611666, 0x11666611
};

static const u32 tileShot[8] = {
    0x00000000, 0x00000000, 0x00444400, 0x44444444,
    0x44444444, 0x00444400, 0x00000000, 0x00000000
};

/* Frequencias (Hz) em Re menor harmonico para musica sombria PSG */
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
    0x0E0A18, 0x18100C, 0x1C0808, 0x16120A, 0x0A1014,
    0x08141C, 0x0B160D, 0x12101A, 0x160C18, 0x1E060A
};

static fix16 playerX;
static fix16 playerY;
static fix16 playerVy;
static s16 facing;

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

static void updateDarkMusic(void) {
    if (sfxTimer > 0) {
        sfxTimer--;
        if (sfxTimer == 0) PSG_setEnvelope(0, 0);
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
    VDP_loadTileData(tileEmpty,  TILE_EMPTY,   1, CPU);
    VDP_loadTileData(tileGround, TILE_GROUND,  1, CPU);
    VDP_loadTileData(tileGrave,  TILE_GRAVE,   1, CPU);
    VDP_loadTileData(tileMoon,   TILE_MOON,    1, CPU);
    VDP_loadTileData(tileSkull,  TILE_SKULL,   1, CPU);
    VDP_loadTileData(tileCoat,   TILE_COAT,    1, CPU);
    VDP_loadTileData(tileEnemyH, TILE_ENEMY_H, 1, CPU);
    VDP_loadTileData(tileEnemyB, TILE_ENEMY_B, 1, CPU);
    VDP_loadTileData(tileAllyH,  TILE_ALLY_H,  1, CPU);
    VDP_loadTileData(tileBoss,   TILE_BOSS,    1, CPU);
    VDP_loadTileData(tileShot,   TILE_SHOT,    1, CPU);
}

static void setupPaletteForStage(void) {
    PAL_setColor(0, RGB24_TO_VDPCOLOR(stageSkyColors[stage]));
    PAL_setColor(1, RGB24_TO_VDPCOLOR(0x16141C));
    PAL_setColor(2, RGB24_TO_VDPCOLOR(0x45424F));
    PAL_setColor(3, RGB24_TO_VDPCOLOR(0x757082));
    PAL_setColor(4, RGB24_TO_VDPCOLOR(0xEFEAD8));
    PAL_setColor(5, RGB24_TO_VDPCOLOR(0x284A7A));
    PAL_setColor(6, RGB24_TO_VDPCOLOR(0xB83228));
    PAL_setColor(7, RGB24_TO_VDPCOLOR(0x689A62));
    PAL_setColor(8, RGB24_TO_VDPCOLOR(0x4C3B2A));
    PAL_setColor(9, RGB24_TO_VDPCOLOR(0x7BE0FF));
    PAL_setColor(15, RGB24_TO_VDPCOLOR(0xF5F2E8));
}

static void drawScenery(void) {
    setupPaletteForStage();
    for (u16 y = 7; y < 25; y++) {
        for (u16 x = 0; x < 40; x++) {
            VDP_setTileMapXY(BG_B, TILE_EMPTY, x, y);
        }
    }

    VDP_setTileMapXY(BG_B, TILE_MOON, 33, 8);
    VDP_setTileMapXY(BG_B, TILE_MOON, 34, 8);
    VDP_setTileMapXY(BG_B, TILE_MOON, 33, 9);
    VDP_setTileMapXY(BG_B, TILE_MOON, 34, 9);

    for (u16 x = 3; x < 39; x += 6) {
        VDP_setTileMapXY(BG_B, TILE_GRAVE, x, 22);
    }

    for (u16 x = 0; x < 40; x++) {
        VDP_setTileMapXY(BG_B, TILE_GROUND, x, 23);
        VDP_setTileMapXY(BG_B, TILE_GROUND, x, 24);
    }
}

static void spawnBoss(void) {
    boss.active = TRUE;
    boss.x = FIX16(264);
    boss.maxHp = 12 + stage * 4 + difficulty * 6;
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
    initStage(0);
}

static void triggerEskeletonOfDeath(void) {
    if (soul < 50) return;
    soul -= 50;
    shakeTimer = 18;
    playBeep(190);
    for (u16 i = 0; i < MAX_SUMMONS; i++) {
        summons[i].active = TRUE;
        summons[i].x = playerX + FIX16(facing * (18 + i * 22));
        summons[i].timer = 300;
    }
}

static void drawEntities(void) {
    for (u16 y = 12; y <= 22; y++) {
        for (u16 x = 0; x < 40; x++) {
            VDP_setTileMapXY(BG_A, TILE_EMPTY, x, y);
        }
    }

    s16 pcol = fix16ToInt(playerX) / 8;
    s16 prow = 21 - (fix16ToInt(GROUND_Y - playerY) / 16);
    if (pcol < 1) pcol = 1;
    if (pcol > 37) pcol = 37;
    if (prow < 13) prow = 13;

    VDP_setTileMapXY(BG_A, TILE_SKULL, pcol, prow);
    VDP_setTileMapXY(BG_A, TILE_COAT,  pcol, prow + 1);
    if (attackTimer > 0) {
        s16 acol = pcol + facing;
        if (acol >= 1 && acol <= 38) {
            VDP_setTileMapXY(BG_A, TILE_SHOT, acol, prow + 1);
        }
    }

    if (shot.active) {
        s16 scol = fix16ToInt(shot.x) / 8;
        if (scol >= 1 && scol <= 38) {
            VDP_setTileMapXY(BG_A, TILE_SHOT, scol, prow);
        }
    }

    for (u16 i = 0; i < MAX_ENEMIES; i++) {
        if (!enemies[i].active) continue;
        s16 ecol = fix16ToInt(enemies[i].x) / 8;
        if (ecol >= 1 && ecol <= 38) {
            VDP_setTileMapXY(BG_A, TILE_ENEMY_H, ecol, 21);
            VDP_setTileMapXY(BG_A, TILE_ENEMY_B, ecol, 22);
        }
    }

Use o código com cuidado.
for (u16 i = 0; i < MAX_SUMMONS; i++) {
if (!summons[i].active) continue;
s16 kcol = fix16ToInt(summons[i].x) / 8;
if (kcol >= 1 && kcol <= 38) {
VDP_setTileMapXY(BG_A, TILE_ALLY_H, kcol, 21);
VDP_setTileMapXY(BG_A, TILE_COAT,   kcol, 22);
}
}
if (boss.active) {
s16 bcol = fix16ToInt(boss.x) / 8;
if (bcol >= 1 && bcol <= 37) {
for (u16 dy = 0; dy < 3; dy++) {
VDP_setTileMapXY(BG_A, TILE_BOSS, bcol,     20 + dy);
VDP_setTileMapXY(BG_A, TILE_BOSS, bcol + 1, 20 + dy);
}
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
shot.x = playerX + FIX16(facing * 12);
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
if (pad & BUTTON_LEFT) {
playerX -= MOVE_SPEED;
facing = -1;
} else if (pad & BUTTON_RIGHT) {
playerX += MOVE_SPEED;
facing = 1;
distancePx += 2;
}
if (playerX < FIX16(8)) playerX = FIX16(8);
if (playerX > FIX16(296)) playerX = FIX16(296);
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
enemies[i].x = FIX16(304);
enemies[i].hp = 1 + difficulty;
break;
}
}
}
}
s16 reach = (weapon == 2) ? 46 : 30;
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
if (sd < 14) {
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
if (kd < 20) {
enemies[i].active = FALSE;
break;
}
}
if (enemies[i].active && d < 12 && playerY >= GROUND_Y - FIX16(10)) {
enemies[i].active = FALSE;
hurtPlayer();
}
if (enemies[i].x < FIX16(8)) enemies[i].active = FALSE;
}
if (boss.active) {
boss.x += FIX16(boss.dir * (0.9 + difficulty * 0.25));
if (boss.x < FIX16(48)) boss.dir = 1;
if (boss.x > FIX16(280)) boss.dir = -1;
s16 bd = fix16ToInt(boss.x - playerX);
if (bd < 0) bd = -bd;
if (attackTimer == 11 && bd < reach + 8) boss.hp -= dmg;
if (shot.active) {
s16 sbd = fix16ToInt(boss.x - shot.x);
if (sbd < 0) sbd = -sbd;
if (sbd < 18) {
shot.active = FALSE;
boss.hp -= 2;
}
}
for (u16 s = 0; s < MAX_SUMMONS; s++) {
if (summons[s].active && (stageFrames % 30 == 0)) {
s16 kbd = fix16ToInt(boss.x - summons[s].x);
if (kbd < 0) kbd = -kbd;
if (kbd < 24) boss.hp -= 1;
}
}
if (bd < 14 && playerY >= GROUND_Y - FIX16(10) && (stageFrames % 45 == 0)) {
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
if (summons[i].x < FIX16(8)) summons[i].x = FIX16(300);
if (summons[i].x > FIX16(304)) summons[i].x = FIX16(8);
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

### Como baixar a nova ROM compilada
1. No GitHub, abra `src/main.c` no seu repositório `alikhin-1810.`, toque no lápis (**Edit file**), cole o código acima e toque em **Commit changes** duas vezes.
2. Abra a aba **Actions**, entre na execução nova assim que ficar verde, role até **Artifacts** e baixe **`alikhin_1810_rom`**.
3. Extraia o `.zip` baixado, pegue o arquivo `rom.bin` e abra no **Nostalgia MD** (se o som não tocar de cara, confira se o áudio do app não está no mudo).

<FollowUp>
Se você quiser melhorar ainda mais o jogo depois de testar, posso:
* Criar uma **melodia diferente para cada uma das 10 fases** no sequenciador PSG
* Adicionar **quadros de animação de caminhada** para Alikhin e para os soldados mortos-vivos
</FollowUp>
