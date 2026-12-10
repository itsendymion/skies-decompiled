typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;

typedef struct Nested8000CF94 {
    s16 tag_00;
} Nested8000CF94;

typedef struct Link8000CF94 {
    Nested8000CF94 *nested_00;
} Link8000CF94;

typedef struct Object8000CF94 {
    unsigned char pad_00[4];
    Link8000CF94 *link_04;
} Object8000CF94;

extern s16 battle_ninja_count_texture_chunks(Object8000CF94 *object);

s32 battle_ninja_has_chunk_tag_2a(Object8000CF94 *object)
{
    if (object->link_04 != 0 && battle_ninja_count_texture_chunks(object) != 0) {
        switch ((u8)object->link_04->nested_00->tag_00) {
        case 0x2A:
            return 1;
        }
    }

    return 0;
}
