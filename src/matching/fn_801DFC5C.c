typedef unsigned short u16;
typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

/* One animated vertex component group: phase input, rest position, amplitude. */
typedef struct VertexSetMoveAlongWavesWave {
    f32 phase;
    f32 base[3];
    f32 amplitude[3];
} VertexSetMoveAlongWavesWave;

typedef struct VertexSetMoveAlongWavesRecord {
    u8 *commands;
    VertexSetMoveAlongWavesWave *waves;
    s32 count;
} VertexSetMoveAlongWavesRecord;

typedef struct VertexSetMoveAlongWavesScale {
    f32 frequency;
    f32 amplitude;
} VertexSetMoveAlongWavesScale;

/* 65536 / 360: degrees to binary angle units. */
extern const f32 lbl_8034BF40;
extern s32 ninja_vertex_stride_words(s32 type);
extern f32 angle_sine_16bit(s32 angle);

void vertex_set_move_along_waves(VertexSetMoveAlongWavesScale *scale, VertexSetMoveAlongWavesRecord *records, s32 count, f32 offset) {
    f32 degrees_to_angle;
    f32 wave;
    s32 type;
    s32 advance;
    s32 element_count;
    VertexSetMoveAlongWavesWave *source;
    u8 *command;
    u8 *payload;
    s32 stride;
    f32 frequency;
    f32 amplitude;

    if (count == 0) {
        return;
    }

    frequency = scale->frequency;
    amplitude = scale->amplitude;
    do {
        if (records->count != 0) {
            command = records->commands;
            source = records->waves;
            do {
                /* Command header: u16 length (words), u16 type (low byte used). */
                type = (u8)*(u16 *)(command + 2);
                payload = command + 4;
                advance = *(u16 *)command;
                command = payload;
                stride = ninja_vertex_stride_words(type);
                if (stride >= 0) {
                    element_count = *(u16 *)payload;
                    payload += 4;
                } else {
                    advance = stride & 0xFFFF;
                }

                if (stride > 0) {
                    degrees_to_angle = lbl_8034BF40;
                    do {
                        wave = amplitude *
                               angle_sine_16bit((s32)(degrees_to_angle * (frequency * (source->phase + offset))));
                        ((f32 *)payload)[0] = source->base[0] + source->amplitude[0] * wave;
                        ((f32 *)payload)[1] = source->base[1] + source->amplitude[1] * wave;
                        ((f32 *)payload)[2] = source->base[2] + source->amplitude[2] * wave;
                        element_count--;
                        source++;
                        payload += stride * 4;
                    } while (element_count > 0);
                }

                command += advance * 4;
            } while (type != 0xFF);
        }

        records++;
        count--;
    } while (count > 0);
}
