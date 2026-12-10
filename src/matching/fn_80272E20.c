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

extern void fn_802842AC(MusyxSampleHeader **header,
                        void **address);

MusyxU32 fn_80272E20(MusyxU16 sampleId)
{
    MusyxU32 directoryIndex;
    MusyxSampleHeader *header;
    MusyxSampleDirectoryEntry *entry;
    MusyxSampleDirectoryEntry *sample;

    entry = 0;
    sample = 0;
    for (directoryIndex = 0;
         directoryIndex < lbl_80347D12;
         ++directoryIndex) {
        for (entry = lbl_80333430[directoryIndex].entries;
             entry->id != 0xFFFF; ++entry) {
            if (entry->id == sampleId &&
                entry->referenceCount != 0xFFFF) {
                sample = entry;
                goto found;
            }
        }
    }
found:

    if (sample->referenceCount == 0) {
        sample->address =
            (void *)(sample->offset +
                     (MusyxS32)
                         lbl_80333430[directoryIndex].base);
        header = &sample->header;
        fn_802842AC(&header, &sample->address);
    }

    ++sample->referenceCount;
    return 1;
}
