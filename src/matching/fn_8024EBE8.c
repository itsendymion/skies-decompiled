typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

static inline u32 GetNumXfbLines(u32 height, u32 scale)
{
    u32 numLines;
    u32 actualHeight;
    u32 newScale;

    numLines = (height - 1) * 0x100;
    actualHeight = numLines / scale + 1;
    newScale = scale;

    if (newScale > 0x80 && newScale < 0x100) {
        while (newScale % 2 == 0) {
            newScale /= 2;
        }
        if (height % newScale == 0) {
            actualHeight++;
        }
    }
    if (actualHeight > 0x400) {
        actualHeight = 0x400;
    }
    return actualHeight;
}

f32 fn_8024EBE8(u16 embeddedHeight, u16 externalHeight)
{
    u32 scale;
    u32 candidateHeight;
    u32 actualHeight;
    f32 upperScale;
    f32 lowerScale;

    candidateHeight = externalHeight;
    lowerScale = (f32)externalHeight / (f32)embeddedHeight;
    scale = (u32)(256.0f / lowerScale) & 0x1FF;
    actualHeight = GetNumXfbLines(embeddedHeight, scale);

    while (actualHeight > externalHeight) {
        candidateHeight--;
        lowerScale = (f32)candidateHeight / (f32)embeddedHeight;
        scale = (u32)(256.0f / lowerScale) & 0x1FF;
        actualHeight = GetNumXfbLines(embeddedHeight, scale);
    }

    upperScale = lowerScale;
    while (actualHeight < externalHeight) {
        upperScale = lowerScale;
        candidateHeight++;
        lowerScale = (f32)candidateHeight / (f32)embeddedHeight;
        scale = (u32)(256.0f / lowerScale) & 0x1FF;
        actualHeight = GetNumXfbLines(embeddedHeight, scale);
    }

    return upperScale;
}
