typedef unsigned char MusyxU8;
typedef unsigned short MusyxU16;
typedef signed int MusyxS32;
typedef unsigned int MusyxU32;

typedef struct MusyxControllerSource {
    MusyxU8 midiController;
    MusyxU8 combine;
    MusyxS32 scale;
} MusyxControllerSource;

typedef struct MusyxControllerDestination {
    MusyxControllerSource source[4];
    MusyxU16 oldValue;
    MusyxU8 sourceCount;
} MusyxControllerDestination;

extern MusyxControllerDestination lbl_8032BE2C[8][4];
extern MusyxU32 lbl_8033BA78[8][16];

extern MusyxU16 fn_80282390(void *voice,
                           MusyxControllerDestination *destination,
                           MusyxU8 channel,
                           MusyxU8 set);

MusyxU32 lbl_802FDB10[4] = {
    0x80000010,
    0x80000020,
    0x80000040,
    0x80000080
};

static inline MusyxU32 resetGlobalDirtyFlag(MusyxU8 channel,
                                             MusyxU8 set,
                                             MusyxU32 flag)
{
    MusyxU32 result;

    if ((result = (flag & lbl_8033BA78[set][channel]) != 0) != 0) {
        lbl_8033BA78[set][channel] &= ~flag;
    }
    return result;
}

static inline MusyxU16 getGlobalInputValue(
    MusyxControllerDestination *destination,
    MusyxU32 dirtyMask,
    MusyxU8 channel,
    MusyxU8 set)
{
    if (!resetGlobalDirtyFlag(channel, set, dirtyMask)) {
        return destination->oldValue;
    }
    return fn_80282390(0, destination, channel, set);
}

MusyxU16 fn_80282C44(MusyxU8 studio,
                     MusyxU8 index,
                     MusyxU8 channel,
                     MusyxU8 set)
{
    return getGlobalInputValue(&lbl_8032BE2C[studio][index],
                               lbl_802FDB10[index],
                               channel,
                               set);
}
