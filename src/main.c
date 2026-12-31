#include <genesis.h>

#define MAX_WEAPONS 4
#define MAX_SUMMONS 3
#define GRAVITY     FIX16(0.35)
#define JUMP_SPEED  FIX16(-6.8)
#define MOVE_SPEED  FIX16(2.0)
#define GROUND_Y    FIX16(176)

typedef struct {
    bool active;
    fix16 x;
    fix16 y;
    u16 timer;
} SkeletonSummon;

static const char *weaponNames[MAX_WEAPONS] = {
    "SABRE 1810",
    "MOSQUETE",
    "CORRENTE",
    "BAIONETA"
};

static const char *stageNames[10] = {
    "1. CEMITERIO",
    "2. TRINCHEIRA",
    "3. CAPELA QUEIMADA",
    "4. ARTILHARIA",
    "5. CATACUMBA",
    "6. PONTE NEGRA",
    "7. HOSPITAL",
    "8. MURALHA",
    "9. MAUSOLEU",
    "10. OSSARIO 1810"
};

static fix16 playerX = FIX16(48);
static fix16 playerY = GROUND_Y;
static fix16 playerVy = FIX16(0);
static s16 facing = 1;

static u8 stage = 0;
static u8 lives = 3;
static u8 armor = 3;
static u8 continues = 3;
static u8 weapon = 0;
static u8 soul = 100;
static bool gameOver = FALSE;

static u16 attackTimer = 0;
static SkeletonSummon summons[MAX_SUMMONS];

static void triggerEskeletonOfDeath(void) {
    if (soul < 50) return;
    soul -= 50;

    for (u16 i = 0; i < MAX_SUMMONS; i++) {
        summons[i].active = TRUE;
        summons[i].x = playerX + FIX16(facing * (20 + i * 24));
        summons[i].y = GROUND_Y;
        summons[i].timer = 300; // 5 segundos a 60 Hz
    }
}

static void drawHud(void) {
    char buf[40];
    VDP_drawText(stageNames[stage], 1, 1);

    sprintf(buf, "VIDAS:%d ARM:%d CONT:%d", lives, armor, continues);
    VDP_drawText(buf, 1, 2);

    sprintf(buf, "ARMA: %-10s ALMA:%3d", weaponNames[weapon], soul);
    VDP_drawText(buf, 1, 3);

    VDP_drawText("A:ATACAR B:PULAR C:ESKELETON X:ARMA", 1, 26);
}

static void handleInput(u16 joy, u16 changed, u16 state) {
    if (joy != JOY_1) return;

    if (gameOver) {
        if ((changed & state & BUTTON_START) && continues > 0) {
            continues--;
            lives = 3;
            armor = 3;
            soul = 100;
            gameOver = FALSE;
            VDP_clearTextLine(13);
            VDP_clearTextLine(14);
        }
        return;
    }

    if (changed & state & BUTTON_B) {
        if (playerY >= GROUND_Y) playerVy = JUMP_SPEED;
    }
    if (changed & state & BUTTON_A) {
        attackTimer = 14;
    }
    if (changed & state & BUTTON_C) {
        triggerEskeletonOfDeath();
    }
    if (changed & state & BUTTON_X) {
        weapon = (weapon + 1) % MAX_WEAPONS;
    }
    if (changed & state & BUTTON_Y) {
        // Atalho de teste para avancar entre as 10 fases
        stage = (stage + 1) % 10;
        VDP_clearTextLine(1);
    }
}

int main(bool hardReset) {
    VDP_setScreenWidth320();
    PAL_setColor(0, RGB24_TO_VDPCOLOR(0x100C18)); // Ceu sombrio de cemiterio
    PAL_setColor(15, RGB24_TO_VDPCOLOR(0xE6E0D4)); // Osso claro

    JOY_setEventHandler(handleInput);
    VDP_drawText("ALIKHIN: GUERRA DE 1810", 8, 0);

    while (TRUE) {
        u16 pad = JOY_readJoypad(JOY_1);

        if (!gameOver) {
            if (pad & BUTTON_LEFT) {
                playerX -= MOVE_SPEED;
                facing = -1;
            } else if (pad & BUTTON_RIGHT) {
                playerX += MOVE_SPEED;
                facing = 1;
            }

            playerVy += GRAVITY;
            playerY += playerVy;
            if (playerY > GROUND_Y) {
                playerY = GROUND_Y;
                playerVy = FIX16(0);
            }

            if (attackTimer > 0) attackTimer--;

            for (u16 i = 0; i < MAX_SUMMONS; i++) {
                if (summons[i].active) {
                    summons[i].x += FIX16(facing * 1.4);
                    summons[i].timer--;
                    if (summons[i].timer == 0) summons[i].active = FALSE;
                }
            }

            VDP_clearTextLine(18);
            VDP_clearTextLine(22);
            s16 col = fix16ToInt(playerX) / 8;
            if (col < 1) col = 1;
            if (col > 34) col = 34;

            VDP_drawText(attackTimer > 0 ? "[A]*" : "[A]", col, 22);

            for (u16 i = 0; i < MAX_SUMMONS; i++) {
                if (summons[i].active) {
                    s16 scol = fix16ToInt(summons[i].x) / 8;
                    if (scol >= 1 && scol <= 37) {
                        VDP_drawText("SKL", scol, 18);
                    }
                }
            }
        } else {
            VDP_drawText("FIM DE LINHA", 14, 13);
            VDP_drawText(continues > 0 ? "APERTE START PARA CONTINUE" : "SEM CONTINUES", 7, 14);
        }

        drawHud();
        SYS_doVBlankProcess();
    }
    return 0;
}
