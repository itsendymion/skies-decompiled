typedef unsigned char u8;
typedef unsigned short u16;
typedef int BOOL;

extern u16 lbl_802F9DA8[];
extern u16 lbl_802F9F28[];
extern u16 fn_80234E58(void);

static inline BOOL IsSjisTrailByte(u8 c)
{
    return (0x40 <= c && c <= 0xFC) && (c != 0x7F);
}

int fn_80234B48(u16 code)
{
    if (fn_80234E58() == 1) {
        if (code >= 0x20 && code <= 0xDF) {
            return lbl_802F9DA8[code - 0x20];
        }

        if (code > 0x889E && code <= 0x9872) {
            int i = ((code >> 8) - 0x88) * 188;
            int j = (code & 0xFF);

            if (!IsSjisTrailByte(j)) {
                return 0;
            }

            j -= 0x40;
            if (j >= 0x40) {
                j--;
            }

            return (i + j + 0x2BE);
        }

        if (code >= 0x8140 && code < 0x879E) {
            int i = ((code >> 8) - 0x81) * 188;
            int j = (code & 0xFF);

            if (!IsSjisTrailByte(j)) {
                return 0;
            }

            j -= 0x40;
            if (j >= 0x40) {
                j--;
            }

            return lbl_802F9F28[i + j];
        }
    } else if (code > 0x20 && code <= 0xFF) {
        return code - 0x20;
    }

    return 0;
}
