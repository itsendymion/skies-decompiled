typedef unsigned int u32;
typedef signed int s32;
typedef signed char s8;
typedef unsigned short u16;

typedef struct SoundTrackIndexFromNameEntry {
    u32 word_00;
    u32 word_04;
    u32 word_08;
    u32 word_0C;
    s32 state_10;
    u32 word_14;
    u32 word_18;
    u32 word_1C;
    u32 word_20;
    u32 word_24;
    u32 word_28;
    u32 word_2C;
    u32 word_30;
    u32 word_34;
    s8 kind_38;
    u16 word_3A;
} SoundTrackIndexFromNameEntry;

extern SoundTrackIndexFromNameEntry sound_tracks[];

int sound_track_index_from_name(s8 *path)
{
    s8 *last = path;
    int index = 0;
    s8 kind = 0x7f;

    while (*path != '\0') {
        if (*path++ == '/') {
            last = path;
        }
    }

    switch (*last) {
    case 't':
        index = 0;
        break;
    case 'S':
    case 's':
        if (*(last + 1) == '1') {
            index = 1;
            kind = 0x78;
        } else {
            index = 9;
        }
        break;
    case 'M':
    case 'm':
        if (*(last + 1) == '5') {
            index = 5;
            break;
        }
        if (*(last + 2) >= '2' && *(last + 2) <= '4') {
            index = *(last + 2) - '0';
            kind = 0x64;
        }
        break;
    case 'E':
    case 'e':
        index = 6;
        break;
    case 'C':
    case 'c':
    {
        unsigned int matched = __cntlzw(0x30 - *(last + 2));
        matched = (matched >> 5) + 10;
        index = matched;
        break;
    }
    case 'B':
    case 'b':
        index = 7;
        break;
    case 'F':
    case 'f':
        index = (*(last + 1) == '3') ? 3 : 7;
        break;
    case 'K':
    case 'k':
        if (*(last + 1) == '8') {
            index = 8;
        }
        break;
    default:
        break;
    }

    sound_tracks[index].kind_38 = kind;
    return index;
}
