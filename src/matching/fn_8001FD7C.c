typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleActorFaceOriginRecord {
    s16 kind_00;
    s16 state_02;
    u32 value_04;
    u32 flags_08;
    s16 value_0C;
    char reserved_0E[0xA];
} BattleActorFaceOriginRecord;

typedef struct BattleActorFaceOriginState {
    char reserved_00[0xDC];
    BattleActorFaceOriginRecord *records_DC;
    u32 value_E0;
    s16 index_E4;
} BattleActorFaceOriginState;

typedef struct BattleActorFaceOriginMiddle {
    char reserved_00[0x1C];
    f32 coordinate_1C;
    u32 value_20;
    f32 coordinate_24;
    u32 value_28;
    s32 result_2C;
    char reserved_30[0x1C];
    BattleActorFaceOriginState *state_4C;
} BattleActorFaceOriginMiddle;

typedef struct BattleActorFaceOriginObject {
    char reserved_00[0x24];
    BattleActorFaceOriginMiddle *middle_24;
} BattleActorFaceOriginObject;

extern f32 lbl_803482D0;
extern s32 battle_heading_to_point(f32 *object, f32 x, f32 y);

void battle_actor_face_origin(BattleActorFaceOriginObject *object) {
    BattleActorFaceOriginMiddle *middle = object->middle_24;
    BattleActorFaceOriginState *state = middle->state_4C;

    if (state->records_DC[state->index_E4].flags_08 & 0x10000) {
        middle->result_2C =
            battle_heading_to_point((f32 *)middle, lbl_803482D0, lbl_803482D0);
    }
}
