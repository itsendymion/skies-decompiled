typedef void (*Fn8023D7E8Callback)(void);

extern Fn8023D7E8Callback lbl_80347A48;

void fn_8023D7E8(void) {
    if (lbl_80347A48 != 0) {
        lbl_80347A48();
    }
}
