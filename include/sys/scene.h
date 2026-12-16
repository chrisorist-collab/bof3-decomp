#ifndef SYS_SCENE_H
#define SYS_SCENE_H

#include "types.h"
#include "match/match.h"
#include "platform/platform.h"

/* The per-frame camera turn step, in the 4096-unit scene rotation. */
#define AREA_CAMERA_STEP 22

/* The scene camera rotation: x, y and z halfwords in the 4096-unit turn, as RotMatrix takes them. */
typedef SVECTOR CameraAngle;

/* D_801492D8 */
FAKE_ALIAS_DECL(CameraAngle g_AreaCameraAngle); /* x, y, z scene rotation halfwords */
/* D_801481E0 */
extern CameraAngle g_AreaCameraBias; /* per-area rotation bias added to the camera target */
/* D_801492E0 */
FAKE_ALIAS_DECL(CameraAngle g_AreaPreviousCameraAngle);
/* D_8018216C */
extern const CameraAngle g_AreaDefaultCameraBias;

#endif
