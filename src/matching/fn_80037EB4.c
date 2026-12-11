typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleSlotsResetFromSnapshotCopy {
    u32 words[25];
} BattleSlotsResetFromSnapshotCopy;

typedef struct BattleSlotsResetFromSnapshotWorkspace {
    BattleSlotsResetFromSnapshotCopy copy;
    float vectors_64[12][3];
    u32 words_F4[12][3];
} BattleSlotsResetFromSnapshotWorkspace;

extern BattleSlotsResetFromSnapshotCopy *battle_descriptor_registry_entry(int index);
extern BattleSlotsResetFromSnapshotWorkspace *battle_workspace_snapshot;
extern void *battle_character_tasks[12];
extern const float lbl_803485E4;
extern u8 battle_state[];
extern void battle_vector_copy(float *src, float *dst);
extern void battle_vector_copy_words(u32 *src, u32 *dst);

void battle_slots_reset_from_snapshot(void) {
    BattleSlotsResetFromSnapshotCopy *copy = battle_descriptor_registry_entry(0);
    short i;

    *copy = battle_workspace_snapshot->copy;
    for (i = 0; i < 12; i++) {
        u8 *entry = (u8 *)battle_character_tasks[i];

        if (entry != 0) {
            u8 *state = *(u8 **)(*(u8 **)(entry + 0x24) + 0x4C);

            *(u32 *)(state + 0xF0) &= ~0x80000000u;
            *(float *)(state + 0x164) = lbl_803485E4;
            *(float *)(state + 0x208) = lbl_803485E4;
            *(u32 *)(state + 0x194) = 0;
            if ((*(u32 *)(state + 0xF0) & 0x40000080) != 0) {
                u8 *inner = *(u8 **)(entry + 0x24);

                battle_vector_copy(&battle_workspace_snapshot->vectors_64[i][0],
                             (float *)(inner + 0x1C));
                battle_vector_copy_words(&battle_workspace_snapshot->words_F4[i][0],
                            (u32 *)(inner + 0x28));
                *(u32 *)(state + 0xF0) &= ~0x40000080u;
            }
        }
    }
    *(u32 *)(battle_state + 0x6C) &= ~0x00080000u;
}
