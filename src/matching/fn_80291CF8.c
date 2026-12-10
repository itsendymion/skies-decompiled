typedef float f32;

extern void fn_802394C4(const f32* first, const f32* second, f32* output, f32 blend);

void vector_blend(const f32* first, const f32* second, f32* output, f32 blend) {
    fn_802394C4(first, second, output, blend);
}
