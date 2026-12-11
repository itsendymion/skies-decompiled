typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;

typedef struct BattleStvReleaseCachedBankPool {
    u8 pad_00[0x72];
    s8 marker_72;
    u8 pad_73[1];
    u32 sizes_74[2];
    void *handles_7C[2];
    u8 buffers_84[2][0x20];
} BattleStvReleaseCachedBankPool;

extern BattleStvReleaseCachedBankPool battle_state;
extern void sound_track_load_and_wait(void *buffer, void *handle, u32 size);

/*
 * Release the cached STV sample bank in slot 0 of battle_state
 * (sound_track_load_and_wait with the 32-byte-rounded size), clear its handle and
 * size, and reset the marker byte +0x72 to -1.
 */
void battle_stv_release_cached_bank(void)
{
    s8 index;

    /* Only slot 0 of the two slots is processed. */
    for (index = 0; index < 1; index++) {
        if (battle_state.handles_7C[index] != 0) {
            sound_track_load_and_wait(battle_state.buffers_84[index], battle_state.handles_7C[index],
                        (battle_state.sizes_74[index] + 0x1F) & ~0x1F);
            battle_state.handles_7C[index] = 0;
            battle_state.sizes_74[index] = 0;
        }
    }
    battle_state.marker_72 = -1;
}
