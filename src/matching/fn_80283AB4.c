typedef struct {
    unsigned char pad_0[0x94];
    void *first_94;
    void *second_98;
    unsigned char pad_9C[0x58];
} Fn80283AB4Record;

extern Fn80283AB4Record *lbl_80347D8C;

void fn_80283AB4(int index, void *first, void *second) {
    lbl_80347D8C[index].first_94 = first;
    lbl_80347D8C[index].second_98 = second;
}
