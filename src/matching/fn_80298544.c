/* Install the record table and reset every record (key -1, no object). */
typedef signed int s32;
typedef unsigned int u32;

typedef struct RenderTextureInstallRecordTableRecord {
    u32 field00;
    u32 field04;
    s32 key;
    void *object;
    u32 field10;
    u32 field14;
} RenderTextureInstallRecordTableRecord;

extern RenderTextureInstallRecordTableRecord *texture_record_table;
extern s32 texture_record_count;

void render_texture_install_record_table(RenderTextureInstallRecordTableRecord *records, s32 count)
{
    s32 i;

    texture_record_table = records;
    texture_record_count = count;
    for (i = 0; i < count; i++) {
        records->field00 = 0;
        records->field04 = 0;
        records->key = -1;
        records->object = 0;
        records->field10 = 0;
        records->field14 = 0;
        records++;
    }
}
