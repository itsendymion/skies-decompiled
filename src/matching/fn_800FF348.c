typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct FieldSpriteGroupQueueEntry {
    u8 payload[0x1C];
    f32 first;
    f32 second;
    f32 third;
    s32 value;
} FieldSpriteGroupQueueEntry;

extern s32 reset_in_progress;
extern s32 field_queued_sprite_group_count;
extern FieldSpriteGroupQueueEntry *field_queued_sprite_groups;
extern void *memcpy(void *destination, const void *source, u32 size);

void field_sprite_group_queue(const void *source, s32 value,
                 f32 first, f32 second, f32 third)
{
    FieldSpriteGroupQueueEntry *entry;

    if (reset_in_progress == 0 && field_queued_sprite_groups != 0) {
        entry = &field_queued_sprite_groups[field_queued_sprite_group_count];
        memcpy(entry, source, 0x1C);
        entry->first = first;
        entry->second = second;
        entry->third = third;
        entry->value = value;
        field_queued_sprite_group_count++;
    }
}
