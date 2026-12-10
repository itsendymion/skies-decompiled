typedef unsigned int u32;

typedef struct Record {
    void *field_0;
    void *field_4;
    u32 field_8;
} Record;

u32 sprite_group_can_draw(Record *record)
{
    if (record == 0) return 0;
    if (record->field_0 == 0) return 0;
    if (record->field_4 == 0) return 0;
    return record->field_8 >= 1;
}
