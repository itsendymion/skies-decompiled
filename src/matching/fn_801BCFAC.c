typedef int s32;
typedef unsigned char u8;

typedef struct {
    u8 *field0;
    u8 *field4;
} ShopSetEntryTextureRecordStruct;

extern float lbl_8034BB58;

/* Sets float +0x0C of the 0x14-byte record chosen by node arg1's index
 * word to 0.59.
 */
void shop_set_entry_texture_record(ShopSetEntryTextureRecordStruct *arg0, s32 arg1) {
    s32 index = *(s32 *)(arg0->field4 + arg1 * 0x34);
    *(float *)(arg0->field0 + index * 0x14 + 0xC) = lbl_8034BB58;
}
