typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;
typedef signed char s8;
int words_blocks_equal(const s8 *a, const s8 *b, u32 count)
{
    if(((u32)a&3)==0 && ((u32)b&3)==0) {
    while(count>=4) {
    s32 y;
    s32 x=*(const s32 *)a;
    y=*(const s32 *)b;
    a+=4; b+=4;
    if(x!=y)return 0;
    count-=4;
    }
    }
    if(((u32)a&1)==0 && ((u32)b&1)==0) {
    while(count>=2) {
    s16 x=*(const s16 *)a;
    s16 y=*(const s16 *)b;
    a+=2; b+=2;
    if(x!=y)return 0;
    count-=2;
    }
    }
    while(count>=1) {
    s8 x=*a++;
    s8 y=*b++;
    if(x!=y)return 0;
    count--;
    }
    return 1;
}
