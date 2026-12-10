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

int TRKGetNextEvent(TRKEvent *event) {
    int result = 0;

    fn_80257A10(&lbl_80319048);
    if (lbl_80319048.count > 0) {
        fn_800033D8(event, &lbl_80319048.events[lbl_80319048.next], sizeof(TRKEvent));
        lbl_80319048.count--;
        if (++lbl_80319048.next == 2) {
            lbl_80319048.next = 0;
        }
        result = 1;
    }
    fn_80257A08(&lbl_80319048);
    return result;
}
