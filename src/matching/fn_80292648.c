typedef float f32;

extern f32 lbl_8034D1F8;

extern void fn_802393C8(f32 *src, f32 *dst);
extern f32 fn_80239424(f32 *vec);

f32 vector_normalise(f32 *vec) {
    f32 length = fn_80239424(vec);

    if (lbl_8034D1F8 != length) {
        fn_802393C8(vec, vec);
    }

    return length;
}
