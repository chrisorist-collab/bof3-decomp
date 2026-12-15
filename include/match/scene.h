#ifndef MATCH_SCENE_H
#define MATCH_SCENE_H

#include "platform/config.h"

/* Hardware calls each linked address directly. The native slot loader adapts
 * each loaded overlay's actual function signature to SceneActorCallback. */
#if PSX_ABI && !defined(BOF3_NATIVE_SLOTS_H)
  #define DECLARE_SCENE_HANDLERS(list, resident) struct scene_handler_decl
  #define BIND_SCENE_HANDLER(fn)                 (SceneActorCallback) fn
#else
  #define SCENE_SIGNATURE(fn) native_scene_##fn(void* actor, void* flags)
  #define DECLARE_SCENE_HANDLERS(list, resident) \
      static void SCENE_SIGNATURE(resident) {    \
          (void)actor;                           \
          (void)flags;                           \
          resident();                            \
      }                                          \
      void list(SCENE_SIGNATURE)
  #define BIND_SCENE_HANDLER(fn) native_scene_##fn
#endif
#endif
