typedef signed short s16;
typedef unsigned char u8;
typedef float f32;

typedef struct Fn80018764Data {
    s16 index_00;
} Fn80018764Data;

typedef struct Fn80018764Object {
    u8 padding_00[0x24];
    Fn80018764Data *data_24;
} Fn80018764Object;

extern f32 battle_setup[];

void battle_object_table_float_pair(Fn80018764Object *object, f32 *first, f32 *second) {
    s16 index;

    if (object == 0) {
        return;
    }
    index = object->data_24->index_00;
    *first = battle_setup[index * 4 + 7];
    *second = battle_setup[index * 4 + 8];
}
