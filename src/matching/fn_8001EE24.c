typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn8001EE24Vec {
    f32 x;
    f32 y;
    f32 z;
} Fn8001EE24Vec;

typedef struct Fn8001EE24Route {
    u8 pad_00[0x8];
    u32 flags_08;
    u8 pad_0C[0xC];
} Fn8001EE24Route;

typedef struct Fn8001EE24State {
    s8 id_00;
    u8 pad_01[0x3];
    s8 target_04;
    u8 pad_05[0x1];
    s16 kind_06;
    u8 pad_08[0x18];
    s16 mode_20;
    u8 pad_22[0x26];
    s8 leader_48;
    u8 pad_49[0x93];
    Fn8001EE24Route *routes_DC;
    u8 pad_E0[0x4];
    s16 route_E4;
    u8 pad_E6[0xF6];
    u32 field_1DC;
} Fn8001EE24State;

typedef struct Fn8001EE24Inner {
    u8 pad_00[0x1C];
    Fn8001EE24Vec position_1C;
    u8 pad_28[0x24];
    Fn8001EE24State *state_4C;
} Fn8001EE24Inner;

typedef struct Fn8001EE24Object {
    u8 pad_00[0x24];
    Fn8001EE24Inner *inner_24;
} Fn8001EE24Object;

typedef struct Fn8001EE24Slot {
    u8 pad_00[0xD];
    s8 target_0D;
    u8 pad_0E[0x2];
} Fn8001EE24Slot;

typedef struct Fn8001EE24Spot {
    f32 x;
    f32 z;
    u8 pad_08[0x8];
} Fn8001EE24Spot;

typedef struct Fn8001EE24Stage {
    u8 pad_00[0x1C];
    Fn8001EE24Spot spots_1C[12];
} Fn8001EE24Stage;

extern Fn8001EE24Object *battle_character_tasks[];
extern Fn8001EE24Slot battle_slots[];
extern Fn8001EE24Stage battle_setup;
extern s32 current_battle_phase;
extern const f32 lbl_803482D0;
extern const f32 lbl_803482FC;

extern s32 battle_actor_find_or_free_entry(Fn8001EE24Object *object, Fn8001EE24Vec *out);
extern void battle_vector_copy(Fn8001EE24Vec *source, Fn8001EE24Vec *destination);
extern void direction_angles_from_a_to_b(Fn8001EE24Vec *output, Fn8001EE24Vec *from, Fn8001EE24Vec *to);
extern void position_offset_along_angles(f32 scale, Fn8001EE24Vec *output, Fn8001EE24Vec *position, Fn8001EE24Vec *delta);
extern u8 battle_move_targeting_code(s32 id);

/* Finds the actor with this id in the actor table, else the first free entry. */
static inline Fn8001EE24Object *fn_8001EE24_find(Fn8001EE24Object **slot, s8 id)
{
    Fn8001EE24Object **cursor = slot;
    Fn8001EE24Object *found;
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

s32 battle_actor_find_target_position(Fn8001EE24Object *object, Fn8001EE24Vec *out)
{
    Fn8001EE24Inner *inner = object->inner_24;
    Fn8001EE24State *state = object->inner_24->state_4C;
    Fn8001EE24Object *found;
    Fn8001EE24Vec *position;
    Fn8001EE24Vec result;
    Fn8001EE24Vec delta;
    Fn8001EE24Vec target;
    Fn8001EE24Vec saved;
    Fn8001EE24Vec from;
    s32 ok;
    s32 kind;

    if (state->field_1DC == 0) {
        return battle_actor_find_or_free_entry(object, out);
    }
    if (current_battle_phase == 8) {
        found = fn_8001EE24_find(battle_character_tasks, state->target_04);
        position = &inner->position_1C;
        battle_vector_copy(&found->inner_24->position_1C, &target);
        target.y += lbl_803482D0;
        battle_vector_copy(position, &from);
        direction_angles_from_a_to_b(&delta, position, &target);
        position_offset_along_angles(lbl_803482FC, &result, &target, &delta);
        battle_vector_copy(&result, &saved);
        battle_vector_copy(&result, out);
        return 1;
    }
    switch (state->kind_06) {
    default:
        return 0;
    case 6:
    case 0x13:
        out->x = battle_setup.spots_1C[state->id_00].x;
        out->z = battle_setup.spots_1C[state->id_00].z;
        out->y = lbl_803482D0;
        return 1;
    case 2:
        if (state->routes_DC[state->route_E4].flags_08 & 0x10000) {
            out->z = lbl_803482D0;
            out->y = lbl_803482D0;
            out->x = lbl_803482D0;
            return 1;
        }
        if (state->mode_20 == 2 || state->mode_20 == 3) {
            found = fn_8001EE24_find(battle_character_tasks, battle_slots[state->id_00].target_0D);
            battle_vector_copy(&found->inner_24->position_1C, out);
            return 1;
        }
        return 0;
    case 0x10:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x1D:
        kind = (u8)battle_move_targeting_code(inner->state_4C->id_00);
        switch (kind) {
        case 1:
        case 3:
            ok = 1;
            break;
        default:
            if (kind >= 0x20 && kind < 0x40) {
                ok = 1;
            } else if (kind >= 0x60 && kind < 0xC8) {
                ok = 1;
            } else {
                ok = 0;
            }
            break;
        }
        if (!ok) {
            return 0;
        }
    case 4:
    case 5:
    case 8:
        found = fn_8001EE24_find(battle_character_tasks, object->inner_24->state_4C->target_04);
        battle_vector_copy(&found->inner_24->position_1C, out);
        return 1;
    case 9:
    case 0xA:
    case 0xB:
    case 0xD:
    case 0x20:
        found = fn_8001EE24_find(battle_character_tasks, inner->state_4C->leader_48);
        battle_vector_copy(&found->inner_24->position_1C, out);
        return 1;
    }
}
