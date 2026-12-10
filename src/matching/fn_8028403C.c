typedef struct TransferRecord {
    unsigned char bytes[0xBC];
} TransferRecord;

extern TransferRecord lbl_8033A598[];
extern void fn_8027F198(void* record, void* value);

void fn_8028403C(unsigned char index, void* value) {
    fn_8027F198(&lbl_8033A598[index], value);
}
