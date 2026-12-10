typedef struct TransferRecord {
    unsigned char bytes[0xBC];
} TransferRecord;

extern TransferRecord lbl_8033A598[];
extern void fn_8027F0F0(void* record, void* value);

void fn_80284008(unsigned char index, void* value) {
    fn_8027F0F0(&lbl_8033A598[index], value);
}
