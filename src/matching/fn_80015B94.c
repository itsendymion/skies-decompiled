typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;

__declspec(section ".sdata2") extern char battle_secondary_texture_prefix_a[];
__declspec(section ".sdata2") extern char battle_secondary_texture_prefix_b[];

extern void *battle_character_find_by_id_or_first(s8 index);
extern s16 battle_texture_find_by_prefix(void *source, char *label);

void *battle_member_find_secondary_texture(s8 index, s16 *result_out)
{
    u8 *object = battle_character_find_by_id_or_first(index);
    void *source;
    s16 result;

    if (object == 0) {
        object = battle_character_find_by_id_or_first(0);
    }

    source = *(void **)(*(u8 **)(object + 0x24) + 0x48);
    if (source == 0) {
        return 0;
    }

    result = battle_texture_find_by_prefix(source, battle_secondary_texture_prefix_a);
    if (result < 0) {
        source = *(void **)(*(u8 **)(object + 0x24) + 0x48);
        result = battle_texture_find_by_prefix(source, battle_secondary_texture_prefix_b);
    }

    if (result >= 0) {
        *result_out = result;
        return *(void **)(*(u8 **)(object + 0x24) + 0x48);
    }

    return 0;
}
