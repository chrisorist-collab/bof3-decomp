#ifndef OVERLAY_ETC_COMMU03_06_H
#define OVERLAY_ETC_COMMU03_06_H

/* The etc/commu03/06 overlay's local declarations. Only this image
 * includes the file. */

#include "shared/etc.h"

/* g_EmiOverlayHeader */
/* Entries of the handler tables. */
#define COMMU03_STEP_COUNT       3
#define COMMU03_STEP0_COUNT      2
#define COMMU03_STEP1_COUNT      2
#define COMMU03_STEP2_COUNT      4
#define FAIRY_MUSIC_GLYPH_LENGTH 4
#define FAIRY_MUSIC_TRACK_COUNT  40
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
