typedef int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn8006CF54Cursor {
    u8 *ptr;
} Fn8006CF54Cursor;

typedef struct Fn8006CF54Child {
    char pad_0[4];
    Fn8006CF54Cursor *cursor;
} Fn8006CF54Child;

typedef struct Fn8006CF54Record {
    char pad_0[0x14];
    Fn8006CF54Child *child;
    char pad_18[0x50];
} Fn8006CF54Record;

typedef struct Fn8006CF54List {
    u32 count;
    Fn8006CF54Record *records;
} Fn8006CF54List;

typedef struct Fn8006CF54Root {
    char pad_0[8];
    Fn8006CF54List *list;
} Fn8006CF54Root;

/* "NJCM" */
extern const u8 lbl_803489F8;
/* "NJBM" */
extern const u8 lbl_80348A00;

extern s32 fn_8025EF48(const u8 *left, const u8 *right, u32 count);
extern void ninja_tree_apply_mask_forward(u8 *arg0, u32 arg1, u8 arg2);

/* For each record of the node's payload list, skips an 8-byte Ninja "NJCM"
   or "NJBM" header on the model data pointer; chunk models also get flag
   0x80000000 ORed into every object of their hierarchy. */
void battle_model_skip_chunk_headers(Fn8006CF54Root *root) {
    u8 i;
    Fn8006CF54Record *records;
    Fn8006CF54List *list;

    i = 0;
    list = root->list;
    records = list->records;

    while (i < list->count) {
        Fn8006CF54Cursor *cursor;

        cursor = records[i].child->cursor;
        if (cursor != 0) {
            if (fn_8025EF48(cursor->ptr, &lbl_803489F8, 4) == 0) {
                cursor->ptr += 8;
                /* Operation 0 = OR the mask into each object's word 0. */
                ninja_tree_apply_mask_forward(cursor->ptr, 0x80000000, 0);
            } else if (fn_8025EF48(cursor->ptr, &lbl_80348A00, 4) == 0) {
                cursor->ptr += 8;
            }
        }
        i++;
    }
}
