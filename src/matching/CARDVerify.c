#include "src/matching/CARDTypes.h"

s32 fn_802478D8(CARDControl *card);
s32 fn_80247B5C(CARDControl *card, s32 *current_out);
s32 fn_80247D9C(CARDControl *card, s32 *current_out);

s32 fn_80248020(CARDControl *card)
{
    s32 result;
    s32 errors;

    result = fn_802478D8(card);
    if (result < 0) {
        return result;
    }

    errors = fn_80247B5C(card, 0);
    errors += fn_80247D9C(card, 0);
    switch (errors) {
    case 0:
        return 0;
    case 1:
        return -6;
    default:
        return -6;
    }
}
