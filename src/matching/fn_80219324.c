typedef unsigned char u8;

typedef struct Entry {
    u8 pad_00[0x10];
    int state_10;
    u8 pad_14[0x28];
} Entry;

extern Entry sound_tracks[];
extern int sound_track_release(int mode);

void sound_track_release_until(int index)
{
    if (sound_tracks[index].state_10 >= 0) {
        while (sound_track_release(1) != index) {
        }
    }
}
