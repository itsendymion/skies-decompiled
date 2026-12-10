#define _DOLPHIN_OS_H_
#define OSCachedToUncached(address) ((void*)((u8*)(address) + 0x40000000))

#define sndStreamFree fn_80270A98
#define sndStreamActivate fn_8027116C
#define streamInfo lbl_8032C730
#define GetPrivateIndex fn_8026ED50
#define sndStreamDeactivate fn_802717C4
#define hwExitStream fn_802841C4
#define hwDisableIrq fn_80285544
#define hwEnableIrq fn_8028550C
#define voiceBlock fn_802799AC

#include "stream.c"
