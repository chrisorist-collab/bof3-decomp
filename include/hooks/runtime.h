#ifndef HOOKS_RUNTIME_H
#define HOOKS_RUNTIME_H

#include "platform/config.h"

#if MATCHING && (defined(HOOK_RESUME_SITE) || defined(HOOK_FRAME_BOUNDARY) || defined(HOOK_LOGO_MOVIE) ||             \
                 defined(HOOK_ROUTE_WAIT) || defined(HOOK_FIELD_CAMERA) || defined(HOOK_FIELD_CAMERA_RESET) ||        \
                 defined(HOOK_BEGIN_FIELD_SPRITE) || defined(HOOK_BEGIN_FIELD_MODEL) || defined(HOOK_END_FIELD_DRAW))
  #error "Host runtime hooks are invalid in a matching build"
#endif

/* Only mark suspension points where resumption reads no unsaved local values.
 * IDs persist in native snapshots. Zero is reserved for an unknown caller. */
#define HOOK_RESUME_MAIN_LOOP     1
#define HOOK_RESUME_FRONTEND_INIT 2
#define HOOK_RESUME_FIRST_LOAD    3
#define HOOK_RESUME_GAME_LOAD     4
#define HOOK_RESUME_TITLE_LOOP    5
#define HOOK_RESUME_TITLE_LOAD    6
#define HOOK_RESUME_GAME_LOOP     7
#ifndef HOOK_RESUME_SITE
  #define HOOK_RESUME_SITE(site) ((void)0)
#endif

#ifndef HOOK_FRAME_BOUNDARY
  #define HOOK_FRAME_BOUNDARY() ((void)0)
#endif

/* Observers must copy the pose before projection and never write back into the camera. */
#ifndef HOOK_FIELD_CAMERA
  #define HOOK_FIELD_CAMERA(frame, area, scene, camera, dx, dy, dz) ((void)0)
#endif
#ifndef HOOK_FIELD_CAMERA_RESET
  #define HOOK_FIELD_CAMERA_RESET() ((void)0)
#endif

/* The field scene names the owner of the primitives it adds next, until HOOK_END_FIELD_DRAW: an actor whose sprite
 * cells are placed from its screen_x and screen_y, or a scenery record or panel actor whose vertices are projected one
 * by one. The pointer is the same on every frame the owner stays loaded. */
#ifndef HOOK_BEGIN_FIELD_SPRITE
  #define HOOK_BEGIN_FIELD_SPRITE(actor) ((void)0)
#endif
#ifndef HOOK_BEGIN_FIELD_MODEL
  #define HOOK_BEGIN_FIELD_MODEL(owner) ((void)0)
#endif
#ifndef HOOK_END_FIELD_DRAW
  #define HOOK_END_FIELD_DRAW() ((void)0)
#endif

#ifndef HOOK_LOGO_MOVIE
  #define HOOK_LOGO_MOVIE() (0)
#endif

#ifndef HOOK_ROUTE_WAIT
  #define HOOK_ROUTE_WAIT(ticks) (ticks)
#endif

#endif /* HOOKS_RUNTIME_H */
