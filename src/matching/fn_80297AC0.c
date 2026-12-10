typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

typedef struct CloseRecord {
    u32 state;
    u32 cleanup_state;
    u32 key;
    void *object;
    s32 reference_count;
} CloseRecord;

extern u8 render_state_current[];

void render_texture_free_image(void *cleanup_state);
void render_texture_clear_released_record(CloseRecord *record);

s32 render_texture_release_record(CloseRecord *record)
{
    if (record->object == 0) {
        return -1;
    }

    if (record->reference_count > 0) {
        record->reference_count--;
    }

    if (*(s32 *)((u8 *)record->object + 0x44) > 0) {
        (*(s32 *)((u8 *)record->object + 0x44))--;
        if (*(s32 *)((u8 *)record->object + 0x44) == 0) {
            render_texture_free_image((u8 *)record->object + 4);
            *(s32 *)(render_state_current + 0x48) = -1;
        }
    }

    render_texture_clear_released_record(record);
    return 1;
}
