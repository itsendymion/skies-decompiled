#ifndef DOLSDK2004_MACROS_H
#define DOLSDK2004_MACROS_H

#define ALIGN_NEXT(value, alignment) \
    (((value) + ((alignment) - 1)) & ~((alignment) - 1))

#endif
