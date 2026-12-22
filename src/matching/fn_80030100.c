typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleFieldStateResetGlobals {
    u8 pad_00[0x14];
    s8 grid_14[9][9];
    u8 pad_65[7];
    u32 flags_6C;
    s16 count_70;
    s8 slot_72;
    u8 pad_73[0x79];
    f32 scale_EC;
    u8 pad_F0[0xE0];
} BattleFieldStateResetGlobals;

typedef struct BattleFieldStateResetRuntime {
    u8 pad_00[0x88];
    u32 flags_88;
} BattleFieldStateResetRuntime;

typedef struct BattleFieldStateResetVec3 {
    f32 x;
    f32 y;
    f32 z;
} BattleFieldStateResetVec3;

extern u8 battle_camera_globals[0x244];
extern u8 battle_stage_state[0x2C];
extern u8 battle_character_tasks[0x38];
extern BattleFieldStateResetGlobals battle_state;
extern BattleFieldStateResetRuntime event_flag_bits;
extern BattleFieldStateResetVec3 lbl_80309168;
extern s32 lbl_80309118[20];
extern s32 battle_workspace_snapshot;
extern s32 lbl_803472F0;
extern s32 battle_debug_flags;
extern s32 lbl_803472F8;
extern s32 battle_debug_root;
extern const f32 lbl_80348560;
extern const f32 lbl_80348564;

extern void *memset(void *destination, int value, u32 size);
extern void battle_resource_allocate_lists(void);

void battle_field_state_reset(void)
{
    s16 i;
    s16 j;
    s8 k;
    s32 index;
    s32 *row;

    memset(battle_camera_globals, 0, 0x244);
    battle_resource_allocate_lists();
    memset(battle_stage_state, 0, 0x2C);
    memset(battle_character_tasks, 0, 0x38);
    memset(&battle_state, 0, 0x1D0);
    battle_workspace_snapshot = 0;
    if (!(event_flag_bits.flags_88 & 0x10)) {
        battle_state.flags_6C |= 0x10000u;
    }
    battle_state.scale_EC = lbl_80348560;
    battle_state.slot_72 = -1;
    battle_state.count_70 = 7;
    for (i = 0; i < 9; i++) {
        for (index = 0; (s16)index < 9; index += 3) {
            battle_state.grid_14[i][index] = -1;
            battle_state.grid_14[i][(s16)(index + 1)] = -1;
            battle_state.grid_14[i][(s16)(index + 2)] = -1;
        }
    }
    battle_debug_root = 0;
    lbl_803472F8 = 0;
    battle_debug_flags = 0;
    lbl_803472F0 = 0;
    lbl_80309168.x = lbl_80348564;
    lbl_80309168.y = lbl_80348564;
    lbl_80309168.z = lbl_80348564;
    for (k = 0; k < 20; k += 5) {
        row = &lbl_80309118[k];
        row[0] = 0;
        row[1] = 0;
        row[2] = 0;
        row[3] = 0;
        row[4] = 0;
    }
}
