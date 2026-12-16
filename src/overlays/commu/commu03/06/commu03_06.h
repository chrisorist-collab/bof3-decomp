#ifndef OVERLAY_ETC_COMMU03_06_H
#define OVERLAY_ETC_COMMU03_06_H

/* The etc/commu03/06 overlay's local declarations. Only this image
 * includes the file. */

#include "shared/etc.h"

/* g_EmiOverlayHeader */
/* Steps of the music room overlay and its open/select/close phases. */
typedef enum FairyMusicStep {
    FAIRY_MUSIC_STEP_OPEN   = 0,
    FAIRY_MUSIC_STEP_SELECT = 1,
    FAIRY_MUSIC_STEP_CLOSE  = 2,
    COMMU03_STEP_COUNT      = 3,
} FairyMusicStep;

enum {
    COMMU03_STEP0_COUNT = 2,
    COMMU03_STEP1_COUNT = 2,
    COMMU03_STEP2_COUNT = 4,
};

#define FAIRY_MUSIC_GLYPH_LENGTH       4
#define FAIRY_MUSIC_SHORT_LABEL_BYTES  8
#define FAIRY_MUSIC_LONG_LABEL_BYTES   16
#define FAIRY_MUSIC_CHANNEL_COUNT      2
#define FAIRY_MUSIC_TRACK_COUNT        40
#define FAIRY_MUSIC_WINDOW_X           50
#define FAIRY_MUSIC_WINDOW_Y           40
#define FAIRY_MUSIC_WINDOW_WIDTH       220
#define FAIRY_MUSIC_WINDOW_HEIGHT      110
#define FAIRY_MUSIC_SLIDE_FRAMES       4
#define FAIRY_MUSIC_SLIDE_STEP_Y       50
#define FAIRY_MUSIC_TRACK_MESSAGE_BASE 0x271

/* g_FairyMusicTrackIndex, g_FairyMusicSavedBGM, and g_FairyMusicSlideTimer stay separate globals:
 * retail loads each via its own lui, while folding them into one struct hoists a shared base and
 * shifts GCC 2.7.2 function sizes across Fairy_InitMusicRoom and Fairy_SelectMusicTrack. */
/* g_FairyRooms + 3: the selected room's cue count. */

/* D_801D18C8 */
extern Callback g_Commu03StepHandlers[COMMU03_STEP_COUNT];
/* D_801D18D4 */
extern Callback g_Commu03Step0StepHandlers[COMMU03_STEP0_COUNT];
/* D_801D18DC */
extern Callback g_Commu03Step1StepHandlers[COMMU03_STEP1_COUNT];
/* D_801D18E4 */
extern Callback g_Commu03Step2StepHandlers[COMMU03_STEP2_COUNT];
/* D_801D18F4 */
extern u8       g_FairyMusicArrowLabel[FAIRY_MUSIC_GLYPH_LENGTH];
/* D_801D18F8 */
extern u8       g_FairyMusicPlayGlyph[FAIRY_MUSIC_GLYPH_LENGTH];
/* D_801D18FC */
extern u8       g_FairyMusicExitGlyph[FAIRY_MUSIC_GLYPH_LENGTH];
/* D_801D1904 */
extern u8*      g_FairyMusicStereoLabel;
/* D_801D1908 */
extern u8*      g_FairyMusicMonoLabel;
/* D_801D190C */
extern u8*      g_FairyMusicControlsLabel;
/* D_801D1918 */
extern u8       g_FairyMusicTrackIds[FAIRY_MUSIC_TRACK_COUNT];
/* D_801D1940 */
extern s16      g_FairyMusicTrackIndex;
/* D_801D1944 */
extern u8       g_FairyMusicSavedBGM;
/* D_801D1948 */
extern u8       g_FairyMusicSlideTimer;

/* func_801D0C80 */
void Fairy_RunMusicRoomOpen(void);

/* func_801D0CBC */
void Fairy_InitMusicRoom(void);

/* func_801D0D60 */
void Fairy_SlideInMusicRoom(void);

/* func_801D0DEC */
void Fairy_RunMusicRoomSelect(void);

/* func_801D0E28 */
void Fairy_SelectMusicTrack(void);

/* func_801D1000 */
void Fairy_PlayMusicTrack(void);

/* func_801D1058 */
void Fairy_RunMusicRoomClose(void);

/* func_801D1094 */
void Fairy_RestoreMusicRoomBGM(void);

/* func_801D1124 */
void Fairy_PlayRestoredBGM(void);

/* func_801D1184 */
void Fairy_SlideOutMusicRoom(void);

/* The overlay's state byte the guarded step advances. */

#endif
