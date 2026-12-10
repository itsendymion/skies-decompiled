#ifndef _DOLPHIN_OS_H_
#define _DOLPHIN_OS_H_

#define OSCachedToUncached(address) ((void*)((u8*)(address) + 0x40000000))

#define __OSBusClock (*(unsigned long*)0x800000F8)

#endif
