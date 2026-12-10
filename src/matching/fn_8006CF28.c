typedef int s32;
typedef unsigned int u32;

typedef struct Fn8006CF28Child {
    u32 field_0;
    s32 field_4;
} Fn8006CF28Child;

typedef struct Fn8006CF28Record {
    char pad_0[0x14];
    Fn8006CF28Child *child;
    char pad_18[0x50];
} Fn8006CF28Record;

typedef struct Fn8006CF28Root {
    char pad_0[4];
    Fn8006CF28Record *records;
} Fn8006CF28Root;

/* Stores records[index].child->field_4 into *out, unless record 0's child
   word 0 is zero. */
void battle_model_record_first_chunk_item(Fn8006CF28Root *root, s32 *out, s32 index) {
    Fn8006CF28Record *records = root->records;

    /* Retail tests record 0, not record `index`. */
    if (records->child->field_0 == 0) {
        return;
    }

    *out = records[index].child->field_4;
}
