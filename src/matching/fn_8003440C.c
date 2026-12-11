typedef signed short s16;
typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleModelReferenceDrawBlendedRecord {
    u32 words[3];
} BattleModelReferenceDrawBlendedRecord;

typedef struct BattleModelReferenceDrawBlendedTable {
    BattleModelReferenceDrawBlendedRecord *entries;
    u32 count;
} BattleModelReferenceDrawBlendedTable;

typedef struct BattleModelReferenceDrawBlendedObject {
    void *resource_00;
    u8 pad_04[4];
    BattleModelReferenceDrawBlendedTable *table_08;
    u8 pad_0c[0x10];
    f32 position_1c[3];
    u32 rotation_28[3];
    f32 scale_34[3];
    u8 pad_40[4];
    u8 mode_44;
} BattleModelReferenceDrawBlendedObject;

extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_multiply(void *destination, void *source);
extern void render_matrix_translate(void *matrix, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_zyx(void *matrix, u32 x, u32 y, u32 z);
extern void render_matrix_scale(void *matrix, f32 x, f32 y, f32 z);
extern void render_matrix_pop(void);

extern void *battle_secondary_render_flags;
extern void render_command_run_00040000(void *handle, void *value0, void *value1,
                        f32 amount, void *global);
extern void render_command_run_00080000(void *handle, void *value0, void *value1,
                        f32 amount, void *global);
extern void render_command_run_00010000(void *handle, void *value0, void *value1,
                        f32 amount, void *global);
extern void render_command_run_00020000(void *handle, void *value0, void *value1,
                        f32 amount, void *global);
extern void render_command_run_00000040(void *handle, void *global);
extern void render_command_run_00000080(void *handle, void *global);
extern void render_command_run_00000010(void *handle, void *global);
extern void render_command_run_00000020(void *handle, void *global);

void battle_model_reference_draw_blended(BattleModelReferenceDrawBlendedObject *object, s16 index, void *matrix,
                 void *value0, void *value1, f32 amount) {
    void *handle;

    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    if (matrix != 0) {
        render_matrix_multiply(0, matrix);
    }
    render_matrix_translate(0, object->position_1c[0], object->position_1c[1],
                object->position_1c[2]);
    render_matrix_rotate_zyx(0, object->rotation_28[0], object->rotation_28[1],
                object->rotation_28[2]);
    render_matrix_scale(0, object->scale_34[0], object->scale_34[1],
                object->scale_34[2]);

    if (index >= 0) {
        if ((u16)index < object->table_08->count) {
            BattleModelReferenceDrawBlendedTable *table = object->table_08;
            BattleModelReferenceDrawBlendedRecord temporary;

            temporary = table->entries[0];
            table->entries[0] = table->entries[(u16)index];
            table->entries[(u16)index] = temporary;
        }
    }

    handle = object->resource_00;
    if (handle != 0) {
        if (value0 != 0 && value1 != 0) {
            switch (object->mode_44) {
            case 2:
                render_command_run_00040000(handle, value0, value1, amount, battle_secondary_render_flags);
                break;
            case 4:
                render_command_run_00080000(handle, value0, value1, amount, battle_secondary_render_flags);
                break;
            case 1:
                render_command_run_00010000(handle, value0, value1, amount, battle_secondary_render_flags);
                break;
            case 0:
                render_command_run_00020000(handle, value0, value1, amount, battle_secondary_render_flags);
                break;
            }
        } else {
            switch (object->mode_44) {
            case 2:
                render_command_run_00000040(handle, battle_secondary_render_flags);
                break;
            case 4:
                render_command_run_00000080(handle, battle_secondary_render_flags);
                break;
            case 1:
                render_command_run_00000010(handle, battle_secondary_render_flags);
                break;
            case 0:
                render_command_run_00000020(handle, battle_secondary_render_flags);
                break;
            }
        }
    }

    render_matrix_pop();

    if (index >= 0) {
        if ((u16)index < object->table_08->count) {
            BattleModelReferenceDrawBlendedTable *table = object->table_08;
            BattleModelReferenceDrawBlendedRecord temporary;

            temporary = table->entries[0];
            table->entries[0] = table->entries[(u16)index];
            table->entries[(u16)index] = temporary;
        }
    }
}
