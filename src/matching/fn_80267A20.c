#include "musyx_sequence_types.h"

void fn_80267A20(u32 sequenceId, u16 speed)
{
    u32 section;

    sequenceId = GetPrivateId(sequenceId);
    if ((sequenceId & 0x80000000) == 0) {
        for (section = 0; section < 16; ++section) {
            lbl_8031ED08[sequenceId].sections[section].speed = speed;
        }
    } else {
        sequenceId &= ~0x80000000;
        lbl_8031ED08[sequenceId].crossfade.flags |= 0x20;
        lbl_8031ED08[sequenceId].crossfade.secondSpeed = speed;
    }
}
