/* The memory card access routines of the save overlay. */
#include "start_09.h"
#include "platform/card.h"
#include "platform/seams.h"

static void SAVE_PollCard(void);
static void SAVE_PollSoftwareEvents(void);
static void SAVE_PollCardLoad(void);
static s32  SAVE_OpenFile(u8 port, char* name, s32 mode);
static s32  SAVE_TransferFile(s32 fd, s32 mode, s32 size, s32 offset);
static void Menu_SaveRetryClearCard(void);

/* Card-name strings and patterns used by the save-card directory scan. */
static const CardNames s_CardNames = {
    {0x00000141}, "bu00:", "bu10:", "BASLUS", "bu00:*", "bu10:*", "*",
};

/* func_801EEC30 */
MATCH s8 SAVE_AccessFile(u8 port, char* name, s32 mode, s32 size, s32 offset) {
    u8  tries;
    u8  retry;
    u8  wait;
    s32 fd;

    tries            = 30;
    retry            = 60;
    wait             = 60;
    fd               = 0;
    g_SaveCardStatus = CARD_EVENT_PENDING;
    do {
        tries--;
        SAVE_PollCard();
        SAVE_PollSoftwareEvents();
        if (tries == 0) {
            return -1;
        }
    } while ((g_SaveCardStatus == CARD_EVENT_PENDING) | (g_SaveCardStatus == CARD_EVENT_TIMEOUT));

    while (retry != 0) {
        switch (g_SaveCardStatus) {
            case CARD_EVENT_OK:
                SAVE_PollCardLoad();
                if (g_SaveCardStatus != CARD_EVENT_OK) {
                    return -1;
                }
                if (mode == 0) {
                    return 0;
                }
                fd = SAVE_OpenFile(port, name, mode);
                if (fd == -1) {
                    return -1;
                }
                if (mode == 0x200) {
                    close(fd);
                    fd = SAVE_OpenFile(port, name, 1);
                    if (fd == -1) {
                        g_SaveCardStatus = CARD_EVENT_ERROR;
                        return -1;
                    }
                    SAVE_TransferFile(fd, 1, size, offset);
                } else {
                    SAVE_TransferFile(fd, mode, size, offset);
                }
                return 0;
            case CARD_EVENT_TIMEOUT:
                return -1;
            case CARD_EVENT_NEW:
                /* Retail clears the outer counter before the wait loop. */
                retry = 0;
                while (wait != 0) {
                    Menu_SaveRetryClearCard();
                    switch (g_SaveCardStatus) {
                        case CARD_EVENT_OK:
                            SAVE_PollCardLoad();
                            if (g_SaveCardStatus != CARD_EVENT_OK) {
                                return -1;
                            }
                            if (mode == 0) {
                                return 0;
                            }
                            if (SAVE_OpenFile(port, name, mode) == -1) {
                                return -1;
                            }
                            if (mode == 0x200) {
                                close(fd);
                                fd = SAVE_OpenFile(port, name, 1);
                                if (fd != -1) {
                                    SAVE_TransferFile(fd, 1, size, offset);
                                    return 0;
                                }
                                g_SaveCardStatus = CARD_EVENT_ERROR;
                                return -1;
                            } else {
                                SAVE_TransferFile(fd, mode, size, offset);
                            }
                            return 0;
                        case CARD_EVENT_TIMEOUT:
                            return -1;
                    }
                    wait--;
                    if (wait == 0) {
                        return -1;
                    }
                }
                break;
        }
        retry--;
        if (retry == 0) {
            return -1;
        }
    }
    return 0;
}

/* Tests software-card events in order and returns the first active event. */
/* func_801EEEC8 */
MATCH static s32 Menu_SaveWaitSoftwareEvent(void) {
    for (;;) {
        if (TestEvent(g_SysCardSoftwareIoEvent) != 0) {
            return CARD_EVENT_OK;
        }
        if (TestEvent(g_SysCardSoftwareTimeoutEvent) != 0) {
            return CARD_EVENT_TIMEOUT;
        }
        if (TestEvent(g_SysCardSoftwareNewEvent) != 0) {
            return CARD_EVENT_NEW;
        }
        if (TestEvent(g_SysCardSoftwareErrorEvent) != 0) {
            return CARD_EVENT_ERROR;
        }
    }
}

/* Tests hardware-card events in order and returns the first active event. */
/* func_801EEF40 */
MATCH static s32 SAVE_TestHardwareEvents(void) { /* func_801EEF40 */
    for (;;) {
        if (TestEvent(g_SysCardHardwareIoEvent) != 0) {
            return CARD_EVENT_OK;
        }
        if (TestEvent(g_SysCardHardwareTimeoutEvent) != 0) {
            return CARD_EVENT_TIMEOUT;
        }
        if (TestEvent(g_SysCardHardwareErrorEvent) != 0) {
            return CARD_EVENT_ERROR;
        }
    }
}

/* Polls the four software-card event descriptors. */
/* func_801EEFA0 */
MATCH static void SAVE_PollSoftwareEvents(void) { /* func_801EEFA0 */
    TestEvent(g_SysCardSoftwareIoEvent);
    TestEvent(g_SysCardSoftwareTimeoutEvent);
    TestEvent(g_SysCardSoftwareNewEvent);
    TestEvent(g_SysCardSoftwareErrorEvent);
}

/* Polls the three hardware-card event descriptors. */
/* func_801EEFF8 */
MATCH static void SAVE_PollHardwareEvents(void) { /* func_801EEFF8 */
    TestEvent(g_SysCardHardwareIoEvent);
    TestEvent(g_SysCardHardwareTimeoutEvent);
    TestEvent(g_SysCardHardwareErrorEvent);
}

/* Polls card info for up to 60 frames and stores its event result. */
/* func_801EF040 */
MATCH static void SAVE_PollCard(void) { /* func_801EF040 */
    s32 count;
    s32 status;

    count  = 60;
    status = -1;
    do {
        if (_card_info(g_SaveCardPort * 0x10) != 0) {
            count            = 0;
            g_SaveCardStatus = Menu_SaveWaitSoftwareEvent();
        } else {
            g_SaveCardStatus = status;
            count -= 1;
        }
    } while (count & BYTE_MASK);
}

/* Retries card load for up to 60 frames and stores its event result. */
/* func_801EF0B4 */
MATCH static void SAVE_PollCardLoad(void) { /* func_801EF0B4 */
    s32 count;
    s32 status;

    count  = 60;
    status = -1;
    do {
        if (_card_load(g_SaveCardPort * 0x10) != 0) {
            g_SaveCardStatus = Menu_SaveWaitSoftwareEvent();
            SAVE_PollSoftwareEvents();
            count = (g_SaveCardStatus == CARD_EVENT_PENDING) ? (count - 1) : 0;
        } else {
            g_SaveCardStatus = CARD_EVENT_PENDING;
            count -= 1;
        }
    } while (count & BYTE_MASK);
}

/* Retries card clear for up to 60 frames and stores its event handle. */
/* func_801EF148 */
MATCH static void Menu_SaveRetryClearCard(void) {
    s32 count;
    s32 status;

    count = 60;
    SAVE_PollHardwareEvents();
    status = -1;
    do {
        if (_card_clear(g_SaveCardPort * 0x10) != 0) {
            count            = 0;
            g_SaveCardStatus = SAVE_TestHardwareEvents();
        } else {
            g_SaveCardStatus = status;
            count -= 1;
        }
    } while (count & BYTE_MASK);
}

/* Clears the selected card and records its event result. */
/* func_801EF1C0 */
MATCH static void SAVE_ClearCard(void) { /* func_801EF1C0 */
    s32 result;

    if (_card_clear((*(s32*)&g_SaveCardPort) << 4) != 0) {
        result = Menu_SaveWaitSoftwareEvent();
    } else {
        result = CARD_EVENT_ERROR;
    }
    (*(s32*)&g_SaveCardStatus) = result;
}

/* Formats the save-module name for the selected card port. */
/* func_801EF200 */
MATCH s32 SAVE_FormatCard(void) { /* func_801EF200 */
    char name[SAVE_CARD_DEVICE_NAME_SIZE];

    if (g_SaveCardPort == 0) {
        memcpy(name, s_CardNames.port0_prefix, 6);
    } else {
        memcpy(name, s_CardNames.port1_prefix, 6);
    }
    if (format(name) == 1) {
        return 0;
    }
    SAVE_PollCard();
    return -1;
}

/* Builds the card file header for the selected save type: title and icon frames. */

/* func_801EF27C */
MATCH void SAVE_BuildFileHeader(s8 block_entry, s8 type, char* title) { /* func_801EF27C */
    u8 i;

    g_SaveHeader.magic[0]    = 'S';
    g_SaveHeader.magic[1]    = 'C';
    g_SaveHeader.type        = type;
    g_SaveHeader.block_entry = block_entry;
    for (i = 0; i < SAVE_RESERVE_SIZE; i++) {
        g_SaveHeader.reserve[i] = 0;
    }
    Seam_CopyCardTitle(g_SaveHeader.title, title, SAVE_TITLE_SIZE);
    g_SaveHeader.clut = asset_save_icons[0].clut.data.save_clut;
    switch (type & BYTE_MASK) {
        case 17:
            g_SaveHeader.icons[0] = asset_save_icons[0].image.data.save_icon;
            g_SaveHeader.icons[1] = asset_save_icons[0].image.data.save_icon;
            g_SaveHeader.icons[2] = asset_save_icons[0].image.data.save_icon;
            break;
        case 18:
            g_SaveHeader.icons[0] = asset_save_icons[0].image.data.save_icon;
            g_SaveHeader.icons[1] = asset_save_icons[1].image.data.save_icon;
            g_SaveHeader.icons[2] = asset_save_icons[1].image.data.save_icon;
            break;
        case 19:
            g_SaveHeader.icons[0] = asset_save_icons[0].image.data.save_icon;
            g_SaveHeader.icons[1] = asset_save_icons[1].image.data.save_icon;
            g_SaveHeader.icons[2] = asset_save_icons[2].image.data.save_icon;
            break;
    }
}

/* Opens a card file with up to 120 retries; on failure, reports directory capacity. */
/* func_801EF96C */
MATCH static s32 SAVE_OpenFile(u8 port, char* name, s32 mode) { /* func_801EF96C */
    char path[SAVE_CARD_PATH_SIZE];
    s32  total;
    s32  retries;
    s32  fd;

    total = 0;
    if (mode == 0x200) {
        mode = (port << 16) | 0x200;
    }
    if (g_SaveCardPort == 0) {
        memcpy(path, s_CardNames.port0_prefix, 6);
    } else {
        memcpy(path, s_CardNames.port1_prefix, 6);
    }
    strcat(path, name);
    retries = 0;
    do {
        fd = open(path, mode);
        if (fd != -1) {
            return fd;
        }
        VSync(1);
        retries++;
    } while ((retries & BYTE_MASK) < 120U);
    SAVE_PollCard();
    SAVE_PollSoftwareEvents();
    if (g_SaveCardStatus != CARD_EVENT_OK) {
        g_SaveCardStatus = CARD_EVENT_TIMEOUT;
        return -1;
    }
    if (mode != ((port << 16) | 0x200)) {
        g_SaveCardStatus = CARD_EVENT_ERROR;
        return -1;
    }
    SAVE_ScanDirectory(s_CardNames.game_id, 6);
    retries = 0;
    do {
        total += g_SaveCardDirectory[retries & BYTE_MASK].size;
        if ((total + (port << 13)) > 0x1E000U) {
            g_SaveCardStatus = CARD_EVENT_CAPACITY;
        } else {
            g_SaveCardStatus = CARD_EVENT_ERROR;
        }
        retries++;
    } while ((retries & BYTE_MASK) < 15U);
    return -1;
}

/* Reads or writes a card file, retrying failed transfers for up to 60 frames. */
/* func_801EFB44 */
MATCH static s32 SAVE_TransferFile(s32 fd, s32 mode, s32 size, s32 offset) { /* func_801EFB44 */
    /* FAKE: pin the countdown to $s1. */
    FAKE_REG(s32, count, "s1");
    /* FAKE: pin the constant one to $s6. */
    FAKE_REG(s32, one, "s6");
    s32 file;
    s32 minus_one;
    s32 remain;

    count = 60;
    if (size & 0x7F) {
        size = (size & ~0x7F) + 0x80;
    }
    if (offset & 0x7F) {
        offset &= ~0x7F;
    }
    one       = 1;
    file      = SAVE_FILE_ADDR;
    minus_one = -1;

loop:
    if (mode != one) {
        if (mode == 2) {
            goto write_path; /* the mode 2 branch writes the file */
        }
        remain = count & BYTE_MASK;
        goto check;
    }
read_path:
    lseek(fd, offset, SEEK_SET);
    if (read(fd, MEM_PTR(void, offset + file), size) != minus_one) {
        close(fd);
        return 0;
    }
    goto retry;

write_path:
    lseek(fd, offset, SEEK_SET);
    if (write(fd, MEM_PTR(void, offset + file), size) != minus_one) {
        close(fd);
        return 0;
    }
    goto retry;

retry:
    SAVE_PollCard();
    if (g_SaveCardStatus == one) {
        close(fd);
        return -1;
    }
    if ((count & BYTE_MASK) == 0) {
        close(fd);
        return -1;
    }
    count--;
    remain = count & BYTE_MASK;
check:
    if (remain == 0) {
        return 0;
    }
    goto loop;
}

/* Copies matching card-directory entries into the 15-slot table. */
/* func_801EFCA8 */
MATCH s32 SAVE_ScanDirectory(const char* prefix, u8 length) { /* func_801EFCA8 */
    struct DIRENTRY dir;
    char            pattern[SAVE_CARD_PATTERN_SIZE];
    u8              i;
    u8              j;

    for (i = 0; i < 15; i++) {
        for (j = 0; j < 20; j++) {
            g_SaveCardDirectory[i].name[j] = 0;
        }
        g_SaveCardDirectory[i].size = 0;
    }
    i = 0;
    if (g_SaveCardPort == 0) {
        memcpy(pattern, s_CardNames.port0_pattern, 7);
    } else {
        memcpy(pattern, s_CardNames.port1_pattern, 7);
    }
    if (firstfile(pattern, &dir) == &dir) {
        do {
            if (TEXT_CompareN(prefix, s_CardNames.wildcard, 1) == 0 || TEXT_CompareN(dir.name, prefix, length) == 0) {
                Seam_GuardDirCopyAndNext(g_SaveCardDirectory[i].name, dir.name, i, ARRAY_COUNT(g_SaveCardDirectory),
                                         sizeof(g_SaveCardDirectory[0].name), g_SaveCardDirectory[i].size, dir.size);
            }
        } while (nextfile(&dir) == &dir);
    }
    return i;
}

TimIcon asset_save_icons[SAVE_ICON_COUNT] = {
    {
     {0x10, TIM_FLAG_CLUT},
     {{0x2C, 0x0100, 0x01E0, 16, 1},
         {{0x0000, 0x5BBE, 0x42BC, 0x31D7, 0x3152, 0x470C, 0x5A27, 0x5585, 0x4CE3, 0x1C87, 0x7B7B, 0x0CF4, 0x186F,
           0x5E94, 0x59D2, 0x0009}}},
     {{0x8C, 0x0200, 0x0000, 4, 16},
         {{0x8888, 0x0000, 0x0088, 0x0000, 0x7780, 0x0088, 0x0888, 0x0000, 0x7890, 0x8876, 0x9877, 0x0009, 0x7900,
           0x6555, 0x7656, 0x8098, 0x6788, 0x5556, 0x6666, 0x8878, 0x7880, 0x5666, 0x5A55, 0x0976, 0x8800, 0x5788,
           0x55AA, 0x8876, 0x8980, 0x8877, 0x8888, 0x8866, 0x9000, 0x4499, 0x8884, 0x8778, 0x9990, 0x4349, 0x8889,
           0x9888, 0x9E99, 0x9339, 0x349D, 0x0988, 0xF4E9, 0x9324, 0x339D, 0x0998, 0x99D9, 0x223F, 0x9993, 0x99C9,
           0xB9DF, 0xFFFB, 0xBCFF, 0xEECB, 0xB9EF, 0xEEBB, 0xBBBE, 0xDDDC, 0xC9FF, 0xBBBB, 0xEBBB, 0xFEEE}}},
     },
    {
     {0x10, TIM_FLAG_CLUT},
     {{0x2C, 0x0100, 0x01E0, 16, 1},
         {{0x0000, 0x5BBE, 0x42BC, 0x31D7, 0x3152, 0x470C, 0x5A27, 0x5585, 0x4CE3, 0x1C87, 0x7B7B, 0x0CF4, 0x186F,
           0x5E94, 0x59D2, 0x0009}}},
     {{0x8C, 0x0200, 0x0000, 4, 16},
         {{0x0888, 0x8000, 0x0008, 0x0000, 0x8789, 0x8088, 0x0087, 0x0000, 0x6890, 0x8876, 0x9877, 0x0009, 0x8900,
           0x6556, 0x6566, 0x8097, 0x6778, 0x5566, 0x6665, 0x8886, 0x7888, 0x6666, 0xA555, 0x0975, 0x8880, 0x5788,
           0x5AA5, 0x8876, 0x9988, 0x7689, 0x8887, 0x8668, 0x9000, 0x4849, 0x8844, 0x8778, 0x9990, 0x339E, 0x8994,
           0x8888, 0x9E99, 0x439E, 0x48E9, 0x9883, 0xF4E9, 0x4239, 0x49D9, 0x0994, 0x99D9, 0x224F, 0x9943, 0x99C9,
           0xB9DF, 0xFFFB, 0xBCFF, 0xEECB, 0xB9EF, 0xEEBB, 0xBBBE, 0xDDDC, 0xC9FF, 0xBBBB, 0xEBBB, 0xFEEE}}},
     },
    {
     {0x10, TIM_FLAG_CLUT},
     {{0x2C, 0x0100, 0x01E0, 16, 1},
         {{0x0000, 0x5BBE, 0x42BC, 0x31D7, 0x3152, 0x470C, 0x5A27, 0x5585, 0x4CE3, 0x1C87, 0x7B7B, 0x0CF4, 0x186F,
           0x5E94, 0x59D2, 0x0009}}},
     {{0x8C, 0x0200, 0x0000, 4, 16},
         {{0x8889, 0x8000, 0x0008, 0x0000, 0x7890, 0x8088, 0x0087, 0x0000, 0x9900, 0x8867, 0x9877, 0x0009, 0x9000,
           0x5578, 0x6666, 0x0897, 0x6778, 0x6665, 0x6665, 0x0876, 0x7880, 0x6667, 0xA556, 0x096A, 0x8800, 0x7788,
           0xAAA5, 0x8865, 0x9980, 0x6999, 0x8766, 0x8768, 0x9900, 0x334C, 0x8884, 0x8777, 0x9990, 0x39E4, 0x9743,
           0x9888, 0x9E99, 0x39E4, 0x9E94, 0x9884, 0xF4E9, 0x2339, 0x9D94, 0x0994, 0x99D9, 0x234F, 0x9432, 0x999F,
           0xB9DF, 0xFFFB, 0xBFFF, 0xEECB, 0xB9EF, 0xEEBB, 0xBBBE, 0xDDDC, 0xC9FF, 0xBBBB, 0xEBBB, 0xFEEE}}},
     },
};
