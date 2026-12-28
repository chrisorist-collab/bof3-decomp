#ifndef BOF3_REALTIME_PROFILE_H
#define BOF3_REALTIME_PROFILE_H
#include "realtime_controls.h"
/* Called only after the native online authentication success. The username is
 * canonicalized to the server's case-insensitive, trimmed account identity. */
void Bof3RtProfile_SetAccount(const unsigned char *username);
int Bof3RtProfile_Load(unsigned character,Bof3RtShortcuts *out);
int Bof3RtProfile_Save(unsigned character,const Bof3RtShortcuts *profile);
int Bof3RtProfile_HasAccount(void);
#endif
