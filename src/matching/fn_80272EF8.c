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

extern MusyxSampleDirectory lbl_80333430[128];
extern MusyxU16 lbl_80347D12;

extern void fn_80284340(MusyxSampleHeader *header,
                        void *address);

MusyxU32 fn_80272EF8(MusyxU16 sampleId)
{
    MusyxU32 directoryIndex;
    MusyxSampleDirectoryEntry *sample;

    for (directoryIndex = 0;
         directoryIndex < lbl_80347D12;
         ++directoryIndex) {
        for (sample = lbl_80333430[directoryIndex].entries;
             sample->id != 0xFFFF; ++sample) {
            if (sample->id == sampleId &&
                sample->referenceCount != 0xFFFF) {
                --sample->referenceCount;

                if (sample->referenceCount == 0) {
                    fn_80284340(&sample->header,
                                sample->address);
                }
                return 1;
            }
        }
    }
    return 0;
}
