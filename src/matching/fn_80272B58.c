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

MusyxU32 fn_80272B58(MusyxSampleDirectoryEntry *entries)
{
    MusyxS32 directoryIndex;
    MusyxS32 searchDirectory;
    MusyxS32 moveIndex;
    MusyxS32 sampleIndex;
    MusyxSampleDirectoryEntry *entry;

    directoryIndex = 0;
    for (; directoryIndex < lbl_80347D12 &&
           lbl_80333430[directoryIndex].entries != entries;
         ++directoryIndex) {
    }

    if (directoryIndex != lbl_80347D12) {
        fn_80285544();

        for (entry = entries; entry->id != 0xFFFF; ++entry) {
            if (entry->referenceCount != 0xFFFF &&
                entry->referenceCount != 0) {
                break;
            }
        }

        if (entry->id == 0xFFFF) {
            for (entry = entries; entry->id != 0xFFFF;
                 ++entry) {
                if (entry->referenceCount != 0xFFFF) {
                    for (searchDirectory = 0;
                         searchDirectory < lbl_80347D12;
                         ++searchDirectory) {
                        if (lbl_80333430[searchDirectory]
                                .entries == entries) {
                            continue;
                        }
                        for (sampleIndex = 0;
                             sampleIndex <
                                 lbl_80333430[searchDirectory]
                                     .sampleCount;
                             ++sampleIndex) {
                            if (entry->id ==
                                    lbl_80333430
                                        [searchDirectory]
                                            .entries[sampleIndex]
                                            .id &&
                                lbl_80333430
                                        [searchDirectory]
                                            .entries[sampleIndex]
                                            .referenceCount ==
                                    0xFFFF) {
                                lbl_80333430
                                    [searchDirectory]
                                        .entries[sampleIndex]
                                        .referenceCount = 0;
                                break;
                            }
                        }

                        if (sampleIndex !=
                            lbl_80333430[searchDirectory]
                                .sampleCount) {
                            break;
                        }
                    }
                }
            }

            for (entry = entries; entry->id != 0xFFFF;
                 ++entry) {
                entry->referenceCount = 0;
            }

            for (moveIndex = directoryIndex + 1;
                 moveIndex < lbl_80347D12; ++moveIndex) {
                lbl_80333430[moveIndex - 1] =
                    lbl_80333430[moveIndex];
            }

            --lbl_80347D12;
            fn_8028550C();
            return 1;
        }

        fn_8028550C();
    }
    return 0;
}
