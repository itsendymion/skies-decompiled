typedef void (*Fn80243B38Callback)(void *);

typedef struct Fn80243B38Entry {
    struct Fn80243B38Entry *next;
    unsigned int pad4;
    unsigned int mode;
    unsigned int padC;
    unsigned int a;
    unsigned int b;
    unsigned int c;
    Fn80243B38Callback callback;
} Fn80243B38Entry;

extern Fn80243B38Entry *lbl_80347B40;
extern void *lbl_80347B50;
extern void *lbl_80347B54;
extern Fn80243B38Callback lbl_80347B58;
extern Fn80243B38Callback lbl_80347B5C;

extern void fn_80242004(unsigned int mode, unsigned int a, unsigned int b, unsigned int c);
extern void fn_80243A34(void);

void fn_80243B38(void) {
    if (lbl_80347B58 != 0) {
        lbl_80347B58(lbl_80347B50);
        lbl_80347B50 = 0;
        lbl_80347B58 = 0;
    } else {
        if (lbl_80347B5C != 0) {
            lbl_80347B5C(lbl_80347B54);
            lbl_80347B54 = 0;
            lbl_80347B5C = 0;
        }
    }

    if (lbl_80347B40 != 0) {
        if (lbl_80347B40->mode == 0) {
            fn_80242004(lbl_80347B40->mode, lbl_80347B40->a, lbl_80347B40->b, lbl_80347B40->c);
        } else {
            fn_80242004(lbl_80347B40->mode, lbl_80347B40->b, lbl_80347B40->a, lbl_80347B40->c);
        }

        lbl_80347B58 = lbl_80347B40->callback;
        lbl_80347B50 = lbl_80347B40;
        lbl_80347B40 = lbl_80347B40->next;
    }

    if (lbl_80347B50 == 0) {
        fn_80243A34();
    }
}
