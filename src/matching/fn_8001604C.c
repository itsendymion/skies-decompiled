typedef signed char s8;
typedef signed short s16;
typedef struct Vec {
    float x, y, z;
} Vec;
typedef struct State {
    s8 id;
} State;
typedef struct Middle {
    char pad[0x4c];
    State *state;
} Middle;
typedef struct Object {
    char pad[0x24];
    Middle *middle;
} Object;
extern const float lbl_80348248, lbl_8034826C, lbl_80348270;
extern void battle_vector_copy(Vec *, Vec *);
extern void battle_object_local_to_world(Vec *, Vec *, Object *);
extern s8 battle_grid_character_at(Vec *, s8);
extern int battle_point_xz_within_67_5(Vec *);
extern int battle_characters_on_opposite_sides(s8, Object *);
void battle_area_query_lanes(Object *object, s8 *output, s16 width, s8 mode) {
    Vec offset, world, position;
    s16 lane, i;
    s16 remaining;
    s8 id;
    State *state;
    state = object->middle->state;
    remaining = width;
    offset.x = lbl_80348248;
    offset.y = lbl_80348248;
    offset.z = lbl_80348248;
    for (i = 0; i < 8; i++)
        output[i] = -1;
    while (remaining > 0) {
        remaining = width;
        for (lane = 0; lane < width; lane++) {
            battle_vector_copy(&offset, &position);
            switch (lane) {
            case 1:
                position.x += lbl_8034826C;
                break;
            case 2:
                position.x -= lbl_8034826C;
                break;
            }
            battle_object_local_to_world(&position, &world, object);
            id = battle_grid_character_at(&world, 0);
            if (!battle_point_xz_within_67_5(&world))
                remaining--;
            if (id >= 0 && id != state->id) {
                if ((mode == 0 && battle_characters_on_opposite_sides(id, object)) ||
                    (mode == 1 && !battle_characters_on_opposite_sides(id, object)) || mode == 2) {
                    for (i = 0; i < 8; i++) {
                        if (output[i] < 0) {
                            output[i] = id;
                            break;
                        }
                        if (id == output[i])
                            break;
                    }
                }
            }
        }
        offset.z += lbl_80348270;
    }
}
