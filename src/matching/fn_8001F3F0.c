typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleActorFindOrFreeEntryVec {
    f32 x;
    f32 y;
    f32 z;
} BattleActorFindOrFreeEntryVec;

typedef struct BattleActorFindOrFreeEntryState {
    s8 id_00;
    u8 pad_01[0x3];
    s8 target_04;
    u8 pad_05[0x1];
    s16 kind_06;
    u8 pad_08[0x40];
    s8 leader_48;
    u8 pad_49[0xAF];
    f32 x_F8;
    u8 pad_FC[0x4];
    f32 z_100;
} BattleActorFindOrFreeEntryState;

typedef struct BattleActorFindOrFreeEntryInner {
    u8 pad_00[0x1C];
    BattleActorFindOrFreeEntryVec position_1C;
    u8 pad_28[0x24];
    BattleActorFindOrFreeEntryState *state_4C;
} BattleActorFindOrFreeEntryInner;

typedef struct BattleActorFindOrFreeEntryRecord {
    u32 flags_00;
    u8 pad_04[0x20];
} BattleActorFindOrFreeEntryRecord;

typedef struct BattleActorFindOrFreeEntryObject {
    u8 pad_00[0x24];
    BattleActorFindOrFreeEntryInner *inner_24;
} BattleActorFindOrFreeEntryObject;

extern BattleActorFindOrFreeEntryObject *battle_character_tasks[];
extern BattleActorFindOrFreeEntryRecord lbl_8030A6D4[];
extern const f32 lbl_803482D4;
extern const f32 lbl_80348300;
extern const f32 lbl_80348304;
extern const f32 lbl_80348308;
extern const f32 lbl_8034830C;
extern const f32 lbl_80348310;

extern void battle_vector_copy(BattleActorFindOrFreeEntryVec *source, BattleActorFindOrFreeEntryVec *destination);
extern void vector_z_rotate_by_mode(BattleActorFindOrFreeEntryVec *value, s8 mode, f32 x, f32 z, f32 y);
extern void battle_point_rotate_degrees(BattleActorFindOrFreeEntryVec *input, BattleActorFindOrFreeEntryVec *output, u32 *rotation);

/* Finds the actor with this id in the actor table, else the first free entry. */
static inline BattleActorFindOrFreeEntryObject *fn_8001F3F0_find(BattleActorFindOrFreeEntryObject **slot, s8 id)
{
    BattleActorFindOrFreeEntryObject **cursor = slot;
    BattleActorFindOrFreeEntryObject *found;
    s8 i;

    for (i = 0; i < 14; cursor++, i++) {
        if (*cursor != 0 && (*cursor)->inner_24->state_4C->id_00 == id) {
            found = battle_character_tasks[i];
            goto done;
        }
    }
    found = 0;
done:
    if (found != 0) {
        return found;
    }
    for (i = 0; i < 14; slot++, i++) {
        if (*slot != 0 && (*slot)->inner_24->state_4C->id_00 == 0) {
            return battle_character_tasks[i];
        }
    }
    return 0;
}

s32 battle_actor_find_or_free_entry(BattleActorFindOrFreeEntryObject *object, BattleActorFindOrFreeEntryVec *out)
{
    BattleActorFindOrFreeEntryInner *inner = object->inner_24;
    BattleActorFindOrFreeEntryState *state = object->inner_24->state_4C;
    BattleActorFindOrFreeEntryObject *found;
    BattleActorFindOrFreeEntryVec offset;
    u32 rotation[3];

    switch (state->kind_06) {
    default:
        return 0;
    case 6:
    case 0x13:
        if (state->x_F8 == inner->position_1C.x && state->z_100 == inner->position_1C.z) {
            if (lbl_8030A6D4[2].flags_00 & 0x40) {
                vector_z_rotate_by_mode(&offset, 0, lbl_80348300, lbl_80348304, lbl_803482D4);
            } else {
                vector_z_rotate_by_mode(&offset, 0, lbl_80348300, lbl_80348308, lbl_8034830C);
            }
            rotation[0] = 0;
            offset.y += lbl_80348310;
            rotation[1] = 0;
            rotation[2] = 0;
            battle_point_rotate_degrees(&offset, out, rotation);
            out->x += inner->position_1C.x;
            out->y += inner->position_1C.y;
            out->z += inner->position_1C.z;
        } else {
            out->x = state->x_F8;
            out->y = inner->position_1C.y;
            out->z = state->z_100;
        }
        break;
    case 2:
        if (lbl_8030A6D4[2].flags_00 & 0x40) {
            found = fn_8001F3F0_find(battle_character_tasks, state->target_04);
            battle_vector_copy(&found->inner_24->position_1C, out);
        } else {
            return 0;
        }
        break;
    case 4:
    case 5:
    case 8:
    case 0x10:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x1D:
        found = fn_8001F3F0_find(battle_character_tasks, inner->state_4C->target_04);
        battle_vector_copy(&found->inner_24->position_1C, out);
        break;
    case 9:
    case 0xA:
    case 0xB:
    case 0xD:
    case 0x20:
        found = fn_8001F3F0_find(battle_character_tasks, inner->state_4C->leader_48);
        battle_vector_copy(&found->inner_24->position_1C, out);
        break;
    }
    return 1;
}
