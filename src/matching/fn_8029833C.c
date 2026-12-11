/* Install the slot table and reset every slot to an empty handle. */
typedef signed int s32;
typedef unsigned int u32;

typedef struct RenderTextureInstallSlotTableSlot {
    u32 handle;
    u32 field04;
    u32 field08;
    u32 field0C;
    u32 field10;
    u32 field14;
    u32 field18;
    u32 field1C;
    u32 field20;
    unsigned char pad24[0x20];
    u32 field44;
} RenderTextureInstallSlotTableSlot;

extern s32 texture_slot_count;
extern RenderTextureInstallSlotTableSlot *texture_slot_table;

void render_texture_install_slot_table(RenderTextureInstallSlotTableSlot *slots, s32 count)
{
    s32 i;

    texture_slot_table = slots;
    texture_slot_count = count;
    for (i = 0; i < count; i++) {
        slots->handle = 0xFFFFFFFF;
        slots->field04 = 0;
        slots->field08 = 0;
        slots->field0C = 0;
        slots->field10 = 0;
        slots->field14 = 0;
        slots->field18 = 0;
        slots->field1C = 0;
        slots->field20 = 0;
        slots->field44 = 0;
        slots++;
    }
}
