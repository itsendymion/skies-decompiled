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

extern void fn_80285544(void);
extern void fn_8028550C(void);

MusyxU32 fn_802729D0(MusyxSampleDirectoryEntry *entries,
                     void *sampleData)
{
    MusyxS32 directoryIndex;
    MusyxSampleDirectoryEntry *entry;
    MusyxU16 sampleCount;
    MusyxU16 sampleIndex;
    MusyxU16 searchIndex;

    for (directoryIndex = 0;
         directoryIndex < lbl_80347D12 &&
         lbl_80333430[directoryIndex].entries != entries;
         ++directoryIndex) {
    }

    if (directoryIndex == lbl_80347D12) {
        if (lbl_80347D12 < 128) {
            sampleCount = 0;
            for (entry = entries; entry->id != 0xFFFF;
                 ++entry) {
                ++sampleCount;
            }

            fn_80285544();
            for (sampleIndex = 0; sampleIndex < sampleCount;
                 ++sampleIndex) {
                for (directoryIndex = 0;
                     directoryIndex < lbl_80347D12;
                     ++directoryIndex) {
                    for (searchIndex = 0;
                         searchIndex <
                             lbl_80333430[directoryIndex]
                                 .sampleCount;
                         ++searchIndex) {
                        if (entries[sampleIndex].id ==
                            lbl_80333430[directoryIndex]
                                .entries[searchIndex]
                                .id) {
                            goto found_id;
                        }
                    }
                }
            found_id:
                if (directoryIndex != lbl_80347D12) {
                    entries[sampleIndex].referenceCount =
                        0xFFFF;
                } else {
                    entries[sampleIndex].referenceCount = 0;
                }
            }

            lbl_80333430[lbl_80347D12].entries = entries;
            lbl_80333430[lbl_80347D12].sampleCount =
                sampleCount;
            lbl_80333430[lbl_80347D12].base = sampleData;
            ++lbl_80347D12;
            fn_8028550C();
            return 1;
        } else {
            return 0;
        }
    }

    return 1;
}
