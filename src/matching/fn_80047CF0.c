typedef float f32;
typedef unsigned int u32;

typedef struct Fn80047CF0Vector {
    f32 component[3];
} Fn80047CF0Vector;

typedef struct Fn80047CF0Entry {
    u32 unknown_00[6];
    f32 target[3];
    f32 delta[3];
    u32 unknown_30[3];
} Fn80047CF0Entry;

typedef struct Fn80047CF0Container {
    u32 count;
    Fn80047CF0Entry *entries;
} Fn80047CF0Container;

extern void render_matrix_transform_point(void *matrix, Fn80047CF0Vector *input,
                        Fn80047CF0Vector *output);
extern void battle_vector_copy(Fn80047CF0Vector *source,
                        Fn80047CF0Vector *destination);
extern void battle_vector_normalise(Fn80047CF0Vector *vector);
extern int game_rand(void);

extern const f32 lbl_803486A0;
extern const f32 lbl_803486CC;
extern const f32 lbl_803486D0;

void battle_fragments_set_scatter_directions(Fn80047CF0Container *container,
                 Fn80047CF0Vector *source,
                 Fn80047CF0Vector *direction,
                 void *matrix)
{
    Fn80047CF0Vector transformed;
    Fn80047CF0Vector input_vector;
    Fn80047CF0Vector output;
    Fn80047CF0Entry *entry;
    f32 random_scale;
    u32 i;
    u32 j;

    if (matrix != 0) {
        input_vector.component[0] = source->component[0];
        input_vector.component[1] = source->component[1];
        input_vector.component[2] = source->component[2];
        render_matrix_transform_point(matrix, &input_vector, &output);
        transformed.component[0] = output.component[0];
        transformed.component[1] = output.component[1];
        transformed.component[2] = output.component[2];
    } else {
        battle_vector_copy(source, &transformed);
    }

    entry = container->entries;

    for (i = 0; i < container->count; entry++, i++) {
        for (j = 3; j-- != 0;) {
            if (direction->component[0] < lbl_803486A0 ||
                direction->component[1] < lbl_803486A0 ||
                direction->component[2] < lbl_803486A0) {
                entry->delta[j] = transformed.component[j] - entry->target[j];
            } else {
                entry->delta[j] = entry->target[j] - transformed.component[j];
            }
        }

        battle_vector_normalise((Fn80047CF0Vector *)entry->delta);
        random_scale = lbl_803486CC * (lbl_803486D0 * (f32)game_rand());

        for (j = 3; j-- != 0;) {
            entry->delta[j] *= random_scale;
            if (direction->component[j] < lbl_803486A0) {
                entry->delta[j] *= -direction->component[j];
            } else {
                entry->delta[j] *= direction->component[j];
            }
        }
    }
}
