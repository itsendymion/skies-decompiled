typedef unsigned char u8;

typedef struct Outer {
    u8 pad_00[0x24];
    u8* inner_24;
} Outer;

extern void battle_vector_copy(void* object, float *output);

void battle_object_copy_position_1c(Outer* object, float *output) {
    battle_vector_copy(object->inner_24 + 0x1C, output);
}
