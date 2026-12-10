typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 field_0;
    char pad_1[3];
    int field_4;
    int field_8;
} TRKEvent;

typedef struct {
    char pad_0[4];
    int count;
    int next;
    TRKEvent events[2];
    u32 next_id;
} TRKEventQueue;

extern TRKEventQueue lbl_80319048;

void fn_800033D8(void *dst, void *src, u32 size);
void fn_80257A08(TRKEventQueue *queue);
void fn_80257A10(TRKEventQueue *queue);

int fn_80253480(TRKEvent *event) {
    int result;
    int index;

    result = 0;
    fn_80257A10(&lbl_80319048);

    if (lbl_80319048.count == 2) {
        result = 0x100;
    } else {
        index = (lbl_80319048.next + lbl_80319048.count) % 2;
        fn_800033D8(&lbl_80319048.events[index], event, sizeof(TRKEvent));
        lbl_80319048.events[index].field_4 = lbl_80319048.next_id;
        lbl_80319048.next_id++;
        if (lbl_80319048.next_id < 0x100) {
            lbl_80319048.next_id = 0x100;
        }
        lbl_80319048.count++;
    }

    fn_80257A08(&lbl_80319048);
    return result;
}
