typedef float f32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    char pad0[0x154];
    void *field_154;
} BattleEffectAttachmentMatrixCreateInner;

typedef struct {
    char pad0[0x1C];
    f32 field_1C;
    f32 field_20;
    f32 field_24;
    char pad28[0x4];
    void *field_2C;
    char pad30[0x1C];
    BattleEffectAttachmentMatrixCreateInner *field_4C;
} BattleEffectAttachmentMatrixCreateMid;

typedef struct {
    char pad0[0x24];
    BattleEffectAttachmentMatrixCreateMid *field_24;
} BattleEffectAttachmentMatrixCreateObj;

extern void battle_character_last_node_position(BattleEffectAttachmentMatrixCreateObj *obj, Vec3f *out);
extern int battle_motion_matrix_push(void *payload, void *arg1, u16 arg2, u8 state);
extern void *arena_allocate_tracked(int size);
extern void render_matrix_rotate_y(void *arg0, void *arg1);
extern void render_matrix_translate_by_vector(void *arg0, Vec3f *position);
extern void render_matrix_set_identity(void *arg0);

/*
 * Create the 0x40-byte effect attachment matrix for attach mode
 * flags & 0xF: 0/4/5 build translate + Y-rotate world matrices, 2
 * registers the buffer on model joint `index`; other modes do nothing.
 */
void battle_effect_attachment_matrix_create(u32 flags, BattleEffectAttachmentMatrixCreateObj *obj, u32 arg2, void **handle) {
    void **out = handle;
    u32 index = arg2;
    BattleEffectAttachmentMatrixCreateObj *object = obj;

    switch (flags & 0xF) {
    case 0:
        /* Mode 0 is suppressed by this flag. */
        if (flags & 0x04000000) {
            break;
        } else {
            Vec3f position;

            position.x = object->field_24->field_1C;
            /* Mode 5 keeps the object's own height. */
            position.y = object->field_24->field_20;
            position.z = object->field_24->field_24;

            *out = arena_allocate_tracked(0x40);
            render_matrix_set_identity(*out);
            /* Translation (PSMTXTrans + concat). */
            render_matrix_translate_by_vector(*out, &position);
            /* Y rotation by the integer heading +0x2C in degrees. */
            render_matrix_rotate_y(*out, object->field_24->field_2C);
        }
        break;
    case 2:
        *out = arena_allocate_tracked(0x40);
        /* Joint-attached: model at state +0x4C->+0x154. */
        battle_motion_matrix_push(*out, object->field_24->field_4C->field_154, (u16)index, 0);
        break;
    case 4:
        {
            Vec3f temp;
            Vec3f position;

            battle_character_last_node_position(object, &temp);
            position.x = temp.x;
            position.y = temp.y;
            position.z = temp.z;

            *out = arena_allocate_tracked(0x40);
            render_matrix_set_identity(*out);
            render_matrix_translate_by_vector(*out, &position);
            render_matrix_rotate_y(*out, object->field_24->field_2C);
        }
        break;
    case 5:
        {
            Vec3f temp;
            Vec3f position;

            battle_character_last_node_position(object, &temp);
            position.x = temp.x;
            position.y = object->field_24->field_20;
            position.z = temp.z;

            *out = arena_allocate_tracked(0x40);
            render_matrix_set_identity(*out);
            render_matrix_translate_by_vector(*out, &position);
            render_matrix_rotate_y(*out, object->field_24->field_2C);
        }
        break;
    }
}
