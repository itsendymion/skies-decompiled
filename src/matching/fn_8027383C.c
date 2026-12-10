#include "musyx_synth_voice_types.h"

typedef struct MusyxSampleHeader {
    MusyxU32 info;
    MusyxU32 length;
    MusyxU32 loopOffset;
    MusyxU32 loopLength;
} MusyxSampleHeader;

typedef struct MusyxSampleDirectoryEntry {
    MusyxU16 id;
    MusyxU16 referenceCount;
    MusyxU32 offset;
    void *address;
    MusyxSampleHeader header;
    MusyxU32 extraData;
} MusyxSampleDirectoryEntry;

typedef struct MusyxSampleDirectory {
    MusyxSampleDirectoryEntry *entries;
    void *base;
    MusyxU16 sampleCount;
    MusyxU16 reserved;
} MusyxSampleDirectory;

typedef struct MusyxSampleInfo {
    MusyxU32 info;
    void *address;
    void *extraData;
    MusyxU32 offset;
    MusyxU32 length;
    MusyxU32 loop;
    MusyxU32 loopLength;
    MusyxU8 compressionType;
} MusyxSampleInfo;

extern MusyxSampleDirectory lbl_80333430[128];
extern MusyxSampleDirectoryEntry lbl_80338630;
extern MusyxSampleHeader *lbl_80347CEC;
extern MusyxSampleDirectoryEntry *lbl_80347CF0;
extern MusyxU16 lbl_80347D12;

extern MusyxS32 fn_8027382C(void *first, void *second);
extern void *fn_80283374(void *key, void *base,
                         MusyxU16 count, MusyxU32 size,
                         MusyxS32 (*compare)(void *, void *));

MusyxS32 fn_8027383C(MusyxU16 sampleId,
                     MusyxSampleInfo *sample)
{
    MusyxS32 index;

    lbl_80338630.id = sampleId;

    for (index = 0; index < lbl_80347D12; ++index) {
        if ((lbl_80347CF0 =
                 fn_80283374(
                     &lbl_80338630,
                     lbl_80333430[index].entries,
                     lbl_80333430[index].sampleCount,
                     sizeof(MusyxSampleDirectoryEntry),
                     fn_8027382C)) != 0) {
            if (lbl_80347CF0->referenceCount != 0xFFFF) {
                lbl_80347CEC = &lbl_80347CF0->header;
                sample->info = lbl_80347CEC->info;
                sample->address = lbl_80347CF0->address;
                sample->offset = 0;
                sample->loop = lbl_80347CEC->loopOffset;
                sample->length =
                    lbl_80347CEC->length & 0xFFFFFF;
                sample->loopLength =
                    lbl_80347CEC->loopLength;
                sample->compressionType =
                    lbl_80347CEC->length >> 24;

                if (lbl_80347CF0->extraData != 0) {
                    sample->extraData =
                        (void *)(
                            (MusyxU32)
                                lbl_80333430[index].entries +
                            lbl_80347CF0->extraData);
                }
                return 0;
            }
        }
    }

    return -1;
}
