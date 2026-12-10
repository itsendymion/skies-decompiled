typedef signed char s8;
typedef signed short s16;
typedef struct Vec { float x,y,z; } Vec;
typedef struct Entry { char fields_00[0xE]; s16 height; char fields_10[8]; } Entry;
typedef struct Node { char fields[0x34]; } Node;
typedef struct State { char fields_00[0xDC]; Entry *entries; char fields_E0[0x74]; Node *nodes; } State;
typedef struct PathData { char fields_00[0x40]; float height; } PathData;
typedef struct Inner { char fields_00[0x10]; PathData *path; s16 count; char fields_16[6]; Vec position; char fields_28[0x24]; State *state; } Inner;
typedef struct Object { char fields_00[0x24]; Inner *inner; } Object;
extern Object *battle_character_find_by_id_or_first(s8);
extern s16 battle_actor_find_record_with_callback(Inner *, int, int, int);
extern void battle_chain_sum_first_children(s16, Node *, float *);
extern int chunk_edit_read_vertex_position(Vec *, Node *, int);
extern void battle_vector_copy(Vec *, Vec *);
extern const float lbl_80348248, lbl_8034826C, lbl_8034827C;

static inline int lookup_height(s8 id, float *output) {
    Object *object = battle_character_find_by_id_or_first(id);
    Inner *inner;
    State *state;
    s16 index, value;
    if (object == 0) return 0;
    inner = object->inner;
    state = inner->state;
    index = battle_actor_find_record_with_callback(inner, 0, -1, 1);
    if (index < 0) return 0;
    value = state->entries[index].height;
    if (value == 0) return 0;
    *output = lbl_8034827C * (lbl_8034826C * (float)value);
    return 1;
}

float battle_character_height_above_position(unsigned char id, Vec *output) {
    float height = lbl_80348248;
    Object *object = battle_character_find_by_id_or_first(id);
    State *state;
    Node *node;
    s16 i;
    int j;
    float base;
    Vec vertex;
    if (object->inner->path->height != lbl_80348248) {
        height = object->inner->path->height;
    } else {
        if (!lookup_height(id, &height)) {
            if (object == 0) {
                output->x = lbl_80348248;
                output->y = lbl_80348248;
                output->z = lbl_80348248;
                return lbl_80348248;
            }
            state = object->inner->state;
            for (i = 0; i < object->inner->count; i++) {
                node = &state->nodes[i];
                j = 0;
                base = lbl_80348248;
                battle_chain_sum_first_children(i, state->nodes, &base);
                while (chunk_edit_read_vertex_position(&vertex, node, j)) {
                    if (base + vertex.y > height) height = base + vertex.y;
                    j++;
                }
                if (base > height) height = base;
            }
        }
        object->inner->path->height = height;
    }
    battle_vector_copy(&object->inner->position, output);
    output->y = height;
    return height;
}
