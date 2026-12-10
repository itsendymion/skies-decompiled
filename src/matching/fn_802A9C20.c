typedef unsigned int u32;
typedef union StreamWord { u32 word; float value; } StreamWord;
typedef struct Frame { u32 unknown; float *values; } Frame;
extern StreamWord *shape_morph_output;
extern void motion_find_keys_32bit(void *,u32,u32,Frame **,Frame **,float *,float);
#pragma fp_contract on
void shape_morph_between_blended(void *position0,u32 timeP0,void *normal0,u32 timeN0,
    void *position1,u32 timeP1,void *normal1,u32 timeN1,
    StreamWord *input,StreamWord **output,float scale0,float scale1,float blend)
{
    float weight_p0;
    Frame *first_p0, *second_p0;
    float weight_n0;
    Frame *first_n0, *second_n0;
    float weight_p1;
    Frame *first_p1, *second_p1;
    float weight_n1;
    Frame *first_n1, *second_n1;
    float inverse_blend=1.0f-blend;
    float inverse_p0, inverse_n0, inverse_p1, inverse_n1;
    float *a_p0,*a_n0,*b_p0,*b_n0,*a_p1,*a_n1,*b_p1,*b_n1;
    u32 header;
    StreamWord *stream,*dest,*source;
    u32 length,kind;
    int count,index,position,normal,color,extra;
    if (position0) {
        motion_find_keys_32bit(position0,8,timeP0,&first_p0,&second_p0,&weight_p0,scale0);
        inverse_p0=1.0f-weight_p0;
        a_p0=first_p0->values; b_p0=second_p0->values;
    }
    if (normal0) {
        motion_find_keys_32bit(normal0,8,timeN0,&first_n0,&second_n0,&weight_n0,scale0);
        inverse_n0=1.0f-weight_n0;
        a_n0=first_n0->values; b_n0=second_n0->values;
    }
    if (position1) {
        motion_find_keys_32bit(position1,8,timeP1,&first_p1,&second_p1,&weight_p1,scale1);
        inverse_p1=1.0f-weight_p1;
        a_p1=first_p1->values; b_p1=second_p1->values;
    }
    if (normal1) {
        motion_find_keys_32bit(normal1,8,timeN1,&first_n1,&second_n1,&weight_n1,scale1);
        inverse_n1=1.0f-weight_n1;
        a_n1=first_n1->values; b_n1=second_n1->values;
    }
    *output=dest=shape_morph_output; stream=input;
    for (;;) {
        header=stream->word; kind=header&255;
        if (kind==255) {dest->word=header; break;}
        length=header>>16; count=stream[1].word>>16; source=stream;
        switch (kind) {
        case 0x22: position=1; normal=0; color=0; extra=0; break;
        case 0x23: position=1; normal=0; color=1; extra=0; break;
        case 0x24: position=1; normal=0; color=0; extra=1; break;
        case 0x29: position=1; normal=1; color=0; extra=0; break;
        case 0x2A: position=1; normal=1; color=1; extra=0; break;
        case 0x2B: position=1; normal=1; color=0; extra=1; break;
        case 0x2C: position=1; normal=1; color=0; extra=1; break;
        default: position=0; normal=0; color=0; extra=0; break;
        }
        dest[0].word = header;
        dest[1].word = stream[1].word;
        source += 2;
        dest += 2;
        for (index=0;index<count;++index) {
            if (position) {
                float x0,y0,z0,x1,y1,z1;
                if (position0) {
                    x0=a_p0[0]*inverse_p0+b_p0[0]*weight_p0;
                    y0=a_p0[1]*inverse_p0+b_p0[1]*weight_p0;
                    z0=a_p0[2]*inverse_p0+b_p0[2]*weight_p0;
                    a_p0+=3; b_p0+=3;
                } else {
                    x0=source[0].value;
                    y0=source[1].value;
                    z0=source[2].value;
                }
                if (position1) {
                    x1=a_p1[0]*inverse_p1+b_p1[0]*weight_p1;
                    y1=a_p1[1]*inverse_p1+b_p1[1]*weight_p1;
                    z1=a_p1[2]*inverse_p1+b_p1[2]*weight_p1;
                    a_p1+=3; b_p1+=3;
                } else {
                    x1=source[0].value;
                    y1=source[1].value;
                    z1=source[2].value;
                }
                dest[0].value=x0*inverse_blend+x1*blend;
                dest[1].value=y0*inverse_blend+y1*blend;
                dest[2].value=z0*inverse_blend+z1*blend;
                source+=3; dest+=3;
            }
            if (normal) {
                float x0,y0,z0,x1,y1,z1;
                if (normal0) {
                    x0=a_n0[0]*inverse_n0+b_n0[0]*weight_n0;
                    y0=a_n0[1]*inverse_n0+b_n0[1]*weight_n0;
                    z0=a_n0[2]*inverse_n0+b_n0[2]*weight_n0;
                    a_n0+=3; b_n0+=3;
                } else {
                    x0=source[0].value;
                    y0=source[1].value;
                    z0=source[2].value;
                }
                if (normal1) {
                    x1=a_n1[0]*inverse_n1+b_n1[0]*weight_n1;
                    y1=a_n1[1]*inverse_n1+b_n1[1]*weight_n1;
                    z1=a_n1[2]*inverse_n1+b_n1[2]*weight_n1;
                    a_n1+=3; b_n1+=3;
                } else {
                    x1=source[0].value;
                    y1=source[1].value;
                    z1=source[2].value;
                }
                dest[0].value=x0*inverse_blend+x1*blend;
                dest[1].value=y0*inverse_blend+y1*blend;
                dest[2].value=z0*inverse_blend+z1*blend;
                source+=3; dest+=3;
            }
            if (color) {dest->word=source->word; ++source; ++dest;}
            if (extra) {dest->word=source->word; ++source; ++dest;}
        }
        stream+=length+1;
    }
}
#pragma fp_contract reset
