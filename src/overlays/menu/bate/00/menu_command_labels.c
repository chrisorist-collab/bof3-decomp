#include "bate_00.h"

/* D_801D8BB4 */
u8 g_MenuCaptionIcon[MENU_SHORT_LABEL_SIZE] = {0x60, 0x00, 0x00, 0x00};

/* D_801D8BB8 */
u8 g_MenuClockColon[MENU_SHORT_LABEL_SIZE] = ">" T_END;

static u8 s_CommandUse[MENU_SHORT_LABEL_SIZE]        = "Use" T_END;
static u8 s_CommandSort[MENU_MEDIUM_LABEL_SIZE]      = "Sort" T_END;
static u8 s_CommandDrop[MENU_MEDIUM_LABEL_SIZE]      = "Drop" T_END;
static u8 s_CommandEquip[MENU_MEDIUM_LABEL_SIZE]     = "Eqip" T_END;
static u8 s_CommandOption[MENU_MEDIUM_LABEL_SIZE]    = "Opti" T_END;
static u8 s_CommandAbility[MENU_MEDIUM_LABEL_SIZE]   = "Abil" T_END;
static u8 s_CommandBuy[MENU_SHORT_LABEL_SIZE]        = "Buy" T_END;
static u8 s_CommandSell[MENU_MEDIUM_LABEL_SIZE]      = "Sell" T_END;
static u8 s_CommandChange[MENU_MEDIUM_LABEL_SIZE]    = "Chng" T_END;
static u8 s_CommandRead[MENU_MEDIUM_LABEL_SIZE]      = "Read" T_END;
static u8 s_CommandVital[MENU_MEDIUM_LABEL_SIZE]     = "Vtal" T_END;
static u8 s_CommandQuit[MENU_MEDIUM_LABEL_SIZE]      = "Quit" T_END;
static u8 s_CommandFormation[MENU_MEDIUM_LABEL_SIZE] = "Form" T_END;
static u8 s_CommandButton[MENU_MEDIUM_LABEL_SIZE]    = "Bttn" T_END;
static u8 s_CommandInit[MENU_MEDIUM_LABEL_SIZE]      = "Init" T_END;
static u8 s_CommandNote[MENU_MEDIUM_LABEL_SIZE]      = "Note" T_END;
static u8 s_CommandFast[MENU_MEDIUM_LABEL_SIZE]      = "Fast" T_END;
static u8 s_CommandPool[MENU_MEDIUM_LABEL_SIZE]      = "Pool" T_END;
static u8 s_CommandAlly[MENU_MEDIUM_LABEL_SIZE]      = "Ally" T_END;
static u8 s_CommandGene[MENU_MEDIUM_LABEL_SIZE]      = "Gene" T_END;
static u8 s_CommandType[MENU_MEDIUM_LABEL_SIZE]      = "Knd" T_END;
static u8 s_CommandLook[MENU_MEDIUM_LABEL_SIZE]      = "Look" T_END;
static u8 s_CommandEnd[MENU_SHORT_LABEL_SIZE]        = "End" T_END;

/* D_801D8C68 */
u8* g_MenuCommandLabels[MENU_COMMAND_LABEL_COUNT] = {
    s_CommandUse,       s_CommandSort,   s_CommandDrop,   s_CommandEquip, s_CommandOption, s_CommandAbility,
    s_CommandBuy,       s_CommandSell,   s_CommandChange, s_CommandRead,  s_CommandVital,  s_CommandQuit,
    s_CommandFormation, s_CommandButton, s_CommandInit,   s_CommandNote,  s_CommandFast,   s_CommandPool,
    s_CommandAlly,      s_CommandGene,   s_CommandType,   s_CommandLook,  s_CommandEnd,
};
