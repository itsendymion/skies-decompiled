typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleDrawWavyLineVector { f32 x; f32 y; f32 z; } BattleDrawWavyLineVector;
typedef struct BattleDrawWavyLineVertex { f32 x; f32 y; f32 z; } BattleDrawWavyLineVertex;
typedef struct BattleDrawWavyLineState {
    f32 start_x; f32 start_y; f32 start_z;
    f32 end_x; f32 end_y; f32 end_z;
    s16 field_18; u8 reserved_1a[2]; u32 field_1c; u32 flags20; f32 field_24;
    s16 count28; u16 field_2a; f32 field_2c; u32 field_30;
    u8 padding_34[4]; f32 field_38; f32 field_3c; u8 color40;
    s16 angle42; BattleDrawWavyLineVertex *vertices44;
} BattleDrawWavyLineState;
typedef struct BattleDrawWavyLineColor { u8 alpha, red, green, blue; } BattleDrawWavyLineColor;
typedef struct BattleDrawWavyLineRecord {
    u8 kind; u8 reserved_01[3];
    BattleDrawWavyLineVector first, second;
    u8 reserved_1c[0x0c];
    f32 width, height;
    u32 reserved_30;
    s16 material; u16 reserved_36;
    u32 flags;
    BattleDrawWavyLineColor colors[4];
    u32 resource;
} BattleDrawWavyLineRecord;

extern void battle_camera_project_distance_signed(BattleDrawWavyLineVector *, BattleDrawWavyLineState *, f32 *, f32, f32);
extern void draw_context_init_default(void *);
extern int draw_context_push(void *);
extern f32 angle_sine_16bit(int);
extern void battle_draw_record_quad(BattleDrawWavyLineRecord *);
extern void battle_character_pop_draw_context(void);
extern void *memset(void *, int, unsigned long);
extern void battle_vector_copy(const void *, void *);
extern const f32 lbl_803486A0;
extern const f32 lbl_803486BC;
extern const f32 lbl_803486C0;

#pragma fp_contract on
void battle_draw_wavy_line(BattleDrawWavyLineState *state)
{
    BattleDrawWavyLineVector position;
    BattleDrawWavyLineVector result;
    BattleDrawWavyLineRecord record;
    u32 query[10];
    u16 i;
    u16 color_index;
    u16 vertex_index;
    f32 step_x, step_y, step_z, alpha_step, alpha, sine;
    u8 value;

    alpha_step = lbl_803486BC / (f32)state->count28;
    state->vertices44[0].x = state->start_x;
    state->vertices44[0].y = state->start_y;
    state->vertices44[0].z = state->start_z;
    step_x = (state->end_x - state->start_x) / (f32)(state->count28 - 1);
    step_y = (state->end_y - state->start_y) / (f32)(state->count28 - 1);
    step_z = (state->end_z - state->start_z) / (f32)(state->count28 - 1);
    alpha = lbl_803486A0;
    battle_vector_copy(state, &position);
    for (i = 1; i < state->count28 - 1; i++) {
        position.x += step_x; position.y += step_y; position.z += step_z;
        alpha += alpha_step;
        state->vertices44[i].x = position.x;
        state->vertices44[i].y = position.y;
        state->vertices44[i].z = position.z;
        battle_camera_project_distance_signed(&result, state, &state->end_x, state->field_24, alpha);
        state->vertices44[i].y += result.y;
    }
    state->vertices44[i].x = state->end_x;
    state->vertices44[i].y = state->end_y;
    state->vertices44[i].z = state->end_z;
    draw_context_init_default(query);
    if (state->flags20 & 0x20000000) { query[7] = 8; query[8] = 10; }
    if (draw_context_push(query) != 0) {
        memset(&record, 0, 0x50);
        record.material = state->field_18;
        record.kind = 2;
        record.flags = 0;
        record.width = state->field_38;
        record.height = state->field_3c;
        record.resource = state->field_1c;
        record.colors[0].alpha = state->color40;
        record.colors[0].red = 0xff;
        record.colors[0].green = 0xff;
        record.colors[0].blue = 0xff;
        record.colors[1].alpha = state->color40;
        record.colors[1].red = 0xff;
        record.colors[1].green = 0xff;
        record.colors[1].blue = 0xff;
        record.colors[2].alpha = state->color40;
        record.colors[2].red = 0xff;
        record.colors[2].green = 0xff;
        record.colors[2].blue = 0xff;
        record.colors[3].alpha = state->color40;
        record.colors[3].red = 0xff;
        record.colors[3].green = 0xff;
        record.colors[3].blue = 0xff;
        vertex_index = 0;
        while (vertex_index < state->count28 - 1) {
            (void)angle_sine_16bit((s32)(lbl_803486C0 * (f32)(state->angle42 * 7 + vertex_index * 0x1b)));
            if (state->field_30 & 0x20000000) {
                value = state->color40 / state->count28;
                for (color_index = 0; color_index < 4; color_index++) {
                    switch (color_index) {
                    case 0: case 1:
                        record.colors[color_index].alpha = record.colors[2].alpha; break;
                    case 2:
                        if (record.colors[color_index].alpha >= value)
                            record.colors[color_index].alpha -= value;
                        break;
                    case 3:
                        record.colors[color_index].alpha = record.colors[2].alpha; break;
                    default: break;
                    }
                }
            }
            record.first.x = state->vertices44[vertex_index].x;
            record.first.y = state->vertices44[vertex_index].y;
            record.first.z = state->vertices44[vertex_index].z;
            if (vertex_index != 0) {
                sine = angle_sine_16bit((s32)(lbl_803486C0 * (f32)(state->angle42 + vertex_index * state->field_2a)));
                record.first.y += state->field_2c * sine;
            }
            record.second.x = state->vertices44[vertex_index + 1].x;
            record.second.y = state->vertices44[vertex_index + 1].y;
            record.second.z = state->vertices44[vertex_index + 1].z;
            if (vertex_index < state->count28 - 2) {
                sine = angle_sine_16bit((s32)(lbl_803486C0 * (f32)(state->angle42 + (vertex_index + 1) * state->field_2a)));
                record.second.y += state->field_2c * sine;
            }
            battle_draw_record_quad(&record);
            vertex_index++;
        }
        battle_character_pop_draw_context();
    }
}
