#include "musyx_synth_voice_types.h"

struct MusyxVidList {
    struct MusyxVidList *next;
    struct MusyxVidList *previous;
    MusyxU32 publicId;
    MusyxU32 rootVoiceId;
};

extern MusyxU8 lbl_80347C80;
extern MusyxSynthVoicePrefix *lbl_80347CB0;
extern MusyxVidList *lbl_80347D3C;

void fn_80279CC0(MusyxU32 voice);

static inline MusyxSynthVoicePrefix *voice_at(MusyxU32 index)
{
    return (MusyxSynthVoicePrefix *)((MusyxU8 *)lbl_80347CB0 +
                                     index * 0x404);
}

static inline MusyxVidList *find_public_id(MusyxU32 publicId)
{
    MusyxVidList *entry = lbl_80347D3C;

    while (entry != 0) {
        if (entry->publicId == publicId) {
            return entry;
        }
        if (entry->publicId > publicId) {
            break;
        }
        entry = entry->next;
    }
    return 0;
}

static inline MusyxU32 internal_voice_id(MusyxU32 publicId)
{
    MusyxVidList *entry;

    if (publicId != 0xFFFFFFFF) {
        if ((entry = find_public_id(publicId)) != 0) {
            return entry->rootVoiceId;
        }
    }
    return 0xFFFFFFFF;
}

MusyxS32 fn_80279EF4(MusyxU32 publicId)
{
    MusyxS32 result = -1;
    MusyxU32 nextVoiceId;
    MusyxU32 index;

    if (lbl_80347C80 != 0) {
        for (publicId = internal_voice_id(publicId);
             publicId != 0xFFFFFFFF;
             publicId = nextVoiceId) {
            index = publicId & 0xFF;
            nextVoiceId = voice_at(index)->childVoiceId;
            if (publicId == voice_at(index)->voiceId) {
                fn_80279CC0(index);
                result = 0;
            }
        }
    }
    return result;
}
