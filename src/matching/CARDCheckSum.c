#include "src/matching/CARDTypes.h"

void fn_80247728(void *data, s32 length, u16 *checksum,
                 u16 *inverse_checksum)
{
    u16 *current;
    s32 index;

    length /= sizeof(u16);
    *checksum = *inverse_checksum = 0;
    for (index = 0, current = data; index < length;
         index++, current++) {
        *checksum += *current;
        *inverse_checksum += ~*current;
    }
    if (*checksum == 0xFFFF) {
        *checksum = 0;
    }
    if (*inverse_checksum == 0xFFFF) {
        *inverse_checksum = 0;
    }
}
