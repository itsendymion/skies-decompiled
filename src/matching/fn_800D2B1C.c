typedef signed int s32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct LightAreaMarkFileState {
    char pad_00[0x30];
    u8 *container_30;
    char pad_34[8];
    s32 generation_3C;
} LightAreaMarkFileState;

extern LightAreaMarkFileState fade_layer_current;
extern u8 *field_record_find_key(void *table, u16 key);

void light_area_mark_file(void *table)
{
    u8 *table_bytes = table;
    s32 generation = fade_layer_current.generation_3C - 1;
    s32 count;

    if ((count = *(s32 *)table_bytes) > 0) {
        u8 *entry = *(u8 **)(table_bytes + 4);

        do {
            *(s32 *)(entry + 0x34) = generation;
            entry += 0x68;
        } while (--count > 0);
    }

    {
        u8 *container = fade_layer_current.container_30;

        if (container != 0) {
            u8 *keys = *(u8 **)(container + 0x0C);
            s32 *key;
            s32 key_count;
            s32 current_generation = fade_layer_current.generation_3C;

            if (keys != 0 && (key_count = *(s32 *)keys) > 0) {
                key = (s32 *)(keys + 4);

                do {
                    if (*key < 0) {
                        u8 *found =
                            field_record_find_key(table, *key);
                        if (found != 0) {
                            *(s32 *)(found + 0x34) = current_generation;
                        }
                    }
                    key++;
                    key_count--;
                } while (key_count > 0);
            }
        }
    }
}
