extern void resource_carry_point_resolved(void* dst, void* src, void* value);
extern void words_copy_block(void* dst, void* src, int size);

typedef struct PlayerPoseCarryAndSnapshotObj {
    char pad_00[0x38];
    char field_38[0x24];
    char pad_5c[0xA8];
    char field_104[0x24];
    char pad_128[0x90];
    void* field_1b8;
} PlayerPoseCarryAndSnapshotObj;

/*
 * Update the 0x24-byte state block at +0x38 in place through resource_carry_point_resolved (handle
 * at +0x1B8), then snapshot it to +0x104.
 */
void player_pose_carry_and_snapshot(PlayerPoseCarryAndSnapshotObj* arg) {
    resource_carry_point_resolved(arg->field_38, arg->field_38, arg->field_1b8);
    words_copy_block(arg->field_104, arg->field_38, 0x24);
}
