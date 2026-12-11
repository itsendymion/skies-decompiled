typedef signed short s16;
typedef unsigned int u32;

typedef struct BattleCutObjectTaskPayload {
    char pad_00[0x12];
    s16 state;
    char pad_14[0xd0];
    s16 field_E4;
    char pad_E6[6];
    u32 flags;
    char pad_F0[0x44];
    u32 field_134;
    s16 field_138;
    char pad_13a[0xbe];
    s16 field_1f8;
} BattleCutObjectTaskPayload;

typedef struct BattleCutObjectTaskNested {
    char pad_00[0x30];
    void* field_30;
} BattleCutObjectTaskNested;

typedef struct BattleCutObjectTaskContainer {
    char pad_00[0x10];
    BattleCutObjectTaskNested* field_10;
    char pad_14[0x38];
    BattleCutObjectTaskPayload* field_4c;
} BattleCutObjectTaskContainer;

typedef struct BattleCutObjectTaskArg {
    char pad_00[0x24];
    BattleCutObjectTaskContainer* field_24;
} BattleCutObjectTaskArg;

extern void battle_character_restart_looping_motion(const BattleCutObjectTaskArg *object);
extern void battle_match_dispatch_entry_table(const BattleCutObjectTaskArg* arg0, void* arg1);
extern void battle_cut_draw_character(const BattleCutObjectTaskArg* arg0, s16 arg1);

/*
 * Kind-15 battle object task (effect_character_kind_callbacks entry 15): steps states
 * 0 -> 1 -> 2 (start transition and action list) -> 3 (wait for flag
 * 0x40000) -> 4 -> 7, counts down in state 9, and draws each frame
 * through battle_cut_draw_character.
 */
void battle_cut_object_task(const BattleCutObjectTaskArg* arg0) {
    BattleCutObjectTaskPayload* payload = arg0->field_24->field_4c;

    switch (payload->state) {
        case 0:
            payload->state = 1;
            break;
        case 1:
            payload->state = 2;
            break;
        case 2:
            battle_character_restart_looping_motion(arg0);
            battle_match_dispatch_entry_table(arg0, arg0->field_24->field_10->field_30);
            payload->state = 3;
            break;
        case 3:
            if (!(payload->flags & 0x00040000)) {
                payload->state = 4;
            }
            break;
        case 4:
            payload->field_134 = 1;
            payload->state = 7;
            break;
        case 9:
            if (payload->field_1f8 == 0) {
                u32 flags = payload->flags;
                /* Sets flag 0x00400000. */
                flags |= 0x40 << 16;
                payload->flags = flags;
            } else {
                payload->field_1f8--;
            }
            return;
    }

    if (payload->field_138 != 0) {
        payload->field_138--;
    }
    battle_cut_draw_character(arg0, payload->field_E4);
}
