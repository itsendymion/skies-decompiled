typedef unsigned int u32;

extern u32 SamplingRate_80347C58;
extern void SISetSamplingRate(u32 rate);

void fn_80266854(void) {
    SISetSamplingRate(SamplingRate_80347C58);
}
