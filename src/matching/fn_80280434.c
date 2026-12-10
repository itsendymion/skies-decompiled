typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn80280434Node {
    struct Fn80280434Node *next;
    struct Fn80280434Node *previous;
} Fn80280434Node;

extern u8 lbl_80347C80;
extern Fn80280434Node *lbl_80347DB0;

extern void fn_80285544(void);
extern void fn_8028550C(void);
extern u32 fn_8026CED0(u32 voice_id);

void fn_80280434(void)
{
    Fn80280434Node *node;

    node = lbl_80347DB0;
    while (node != 0) {
        Fn80280434Node *next = node->next;

        if (lbl_80347C80 != 0) {
            fn_80285544();
            if ((*(u32 *)((u8 *)node + 0x10) & 0x10000) != 0) {
                if (node->next != 0) {
                    node->next->previous = node->previous;
                }

                if (node->previous != 0) {
                    node->previous->next = node->next;
                } else {
                    lbl_80347DB0 = node->next;
                }

                {
                    u32 flags = *(u32 *)((u8 *)node + 0x10);
                    flags &= 0xFFFF;
                    *(u32 *)((u8 *)node + 0x10) = flags;
                }
                if (*(u32 *)((u8 *)node + 0x3C) != 0xFFFFFFFF) {
                    fn_8026CED0(*(u32 *)((u8 *)node + 0x3C));
                }
            }
            fn_8028550C();
        }

        node = next;
    }
}
