typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct BattleModelReferenceDrawAttachedVector {
    f32 x;
    f32 y;
    f32 z;
} BattleModelReferenceDrawAttachedVector;

typedef struct BattleModelReferenceDrawAttachedEntry {
    u32 field_00;
    u32 field_04;
    u32 field_08;
} BattleModelReferenceDrawAttachedEntry;

typedef struct BattleModelReferenceDrawAttachedTable {
    BattleModelReferenceDrawAttachedEntry *entries;
    u32 count;
} BattleModelReferenceDrawAttachedTable;

typedef struct BattleModelReferenceDrawAttachedPacket {
    void *resource_00;
    u32 field_04;
    BattleModelReferenceDrawAttachedTable *table_08;
    u8 pad_0c[0x10];
    BattleModelReferenceDrawAttachedVector position_1c;
    s32 rotation_28[3];
    BattleModelReferenceDrawAttachedVector scale_34;
    u8 pad_40[4];
    u8 mode_44;
} BattleModelReferenceDrawAttachedPacket;

extern void *battle_secondary_render_flags;
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void battle_vector_copy(const BattleModelReferenceDrawAttachedVector *source,
                        BattleModelReferenceDrawAttachedVector *destination);
extern void battle_vector_copy_words(const u32 *source, u32 *destination);
extern void battle_context_apply_vector_pair(void *rotation, const BattleModelReferenceDrawAttachedVector *position,
                        void *matrix);
extern void battle_point_transform_optional(const BattleModelReferenceDrawAttachedVector *source,
                        BattleModelReferenceDrawAttachedVector *destination, void *matrix);
extern void render_matrix_multiply(s32 destination, void *source);
extern void render_matrix_translate(s32 matrix, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_yxz(s32 matrix, s32 x, s32 y, s32 z);
extern void render_matrix_scale(s32 matrix, f32 x, f32 y, f32 z);
extern void render_matrix_pop(void);
extern void render_command_run_00040000(void *, void *, void *, f32, void *);
extern void render_command_run_00080000(void *, void *, void *, f32, void *);
extern void render_command_run_00010000(void *, void *, void *, f32, void *);
extern void render_command_run_00020000(void *, void *, void *, f32, void *);
extern void render_command_run_00004000(void *, void *, f32, void *);
extern void render_command_run_00008000(void *, void *, f32, void *);
extern void render_command_run_00001000(void *, void *, f32, void *);
extern void render_command_run_00002000(void *, void *, f32, void *);
extern void render_command_run_00000040(void *, void *);
extern void render_command_run_00000080(void *, void *);
extern void render_command_run_00000010(void *, void *);
extern void render_command_run_00000020(void *, void *);

void battle_model_reference_draw_attached(BattleModelReferenceDrawAttachedPacket *packet, s16 index, void *matrix,
                 void *value0, void *value1, s32 apply_matrix, f32 amount) {
    u32 rotation[3];
    BattleModelReferenceDrawAttachedVector position;
    BattleModelReferenceDrawAttachedEntry saved;

    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    battle_vector_copy(&packet->position_1c, &position);
    battle_vector_copy_words((const u32 *)&packet->rotation_28, rotation);
    if (matrix != 0) {
        if (apply_matrix != 0) {
            battle_context_apply_vector_pair(rotation, &packet->position_1c, matrix);
            rotation[2] = packet->rotation_28[2];
            battle_point_transform_optional(&packet->position_1c, &position, matrix);
        } else {
            render_matrix_multiply(0, matrix);
        }
    } else if (apply_matrix != 0) {
        battle_context_apply_vector_pair(rotation, &packet->position_1c, matrix);
        rotation[2] = packet->rotation_28[2];
    }
    render_matrix_translate(0, position.x, position.y, position.z);
    render_matrix_rotate_yxz(0, rotation[0], rotation[1], rotation[2]);
    render_matrix_scale(0, packet->scale_34.x, packet->scale_34.y,
                packet->scale_34.z);

    if (index >= 0) {
        if ((u16)index < packet->table_08->count) {
            BattleModelReferenceDrawAttachedTable *table = packet->table_08;

            saved = table->entries[0];
            table->entries[0] = table->entries[(u16)index];
            table->entries[(u16)index] = saved;
        }
    }

    {
        void *resource = packet->resource_00;
        if (resource != 0) {
            if (value0 != 0 && value1 != 0) {
                switch (packet->mode_44) {
                case 2: render_command_run_00040000(resource, value0, value1, amount, battle_secondary_render_flags); break;
                case 4: render_command_run_00080000(resource, value0, value1, amount, battle_secondary_render_flags); break;
                case 1: render_command_run_00010000(resource, value0, value1, amount, battle_secondary_render_flags); break;
                case 0: render_command_run_00020000(resource, value0, value1, amount, battle_secondary_render_flags); break;
                default: break;
                }
            } else if (value0 != 0) {
                switch (packet->mode_44) {
                case 2: render_command_run_00004000(resource, value0, amount, battle_secondary_render_flags); break;
                case 4: render_command_run_00008000(resource, value0, amount, battle_secondary_render_flags); break;
                case 1: render_command_run_00001000(resource, value0, amount, battle_secondary_render_flags); break;
                case 0: render_command_run_00002000(resource, value0, amount, battle_secondary_render_flags); break;
                default: break;
                }
            } else {
                switch (packet->mode_44) {
                case 2: render_command_run_00000040(resource, battle_secondary_render_flags); break;
                case 4: render_command_run_00000080(resource, battle_secondary_render_flags); break;
                case 1: render_command_run_00000010(resource, battle_secondary_render_flags); break;
                case 0: render_command_run_00000020(resource, battle_secondary_render_flags); break;
                default: break;
                }
            }
        }
    }

    render_matrix_pop();

    if (index >= 0) {
        if ((u16)index < packet->table_08->count) {
            BattleModelReferenceDrawAttachedTable *table = packet->table_08;

            saved = table->entries[0];
            table->entries[0] = table->entries[(u16)index];
            table->entries[(u16)index] = saved;
        }
    }
}
