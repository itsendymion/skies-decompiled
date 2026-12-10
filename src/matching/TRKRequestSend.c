typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

enum {
    DS_NoError = 0,
    DS_Error800 = 0x800,
    DSMSG_ReplyACK = 0x80,
    DSREPLY_NoError = 0,
};

typedef struct TRKBuffer {
    u32 mutex;
    s32 isInUse;
    u32 length;
    u32 position;
    u8 data[0x880];
} TRKBuffer;

extern s32 fn_802537EC(TRKBuffer *buffer);
extern s32 fn_80254508(void);
extern TRKBuffer *TRKGetBuffer(s32 bufferId);
extern s32 fn_802541B8(TRKBuffer *buffer, u32 position);
extern s32 fn_80253DB8(TRKBuffer *buffer, u8 *data);
extern void fn_80254420(s32 bufferId);
extern void fn_80254228(s32 bufferId);

s32 fn_802575A0(
    TRKBuffer *messageBuffer, s32 *bufferId,
    u32 minimumLength, u32 retryCount, s32 useTimeout)
{
    s32 error = DS_NoError;
    TRKBuffer *buffer;
    u32 timer;
    s32 tries;
    u8 messageCommand;
    u8 messageError;
    s32 badReply = 1;

    *bufferId = -1;

    for (tries = retryCount + 1;
         tries != 0 && *bufferId == -1 && error == DS_NoError;
         tries--) {
        error = fn_802537EC(messageBuffer);
        if (error == DS_NoError) {
            if (useTimeout) {
                timer = 0;
            }

            while (1) {
                do {
                    *bufferId = fn_80254508();
                    if (*bufferId != -1) {
                        break;
                    }
                } while (!useTimeout || ++timer < 79999980);

                if (*bufferId == -1) {
                    break;
                }

                badReply = 0;

                buffer = TRKGetBuffer(*bufferId);
                fn_802541B8(buffer, 0);

                if ((error = fn_80253DB8(
                         buffer, &messageCommand)) != DS_NoError) {
                    break;
                }

                if (messageCommand >= DSMSG_ReplyACK) {
                    break;
                }

                fn_80254420(*bufferId);
                *bufferId = -1;
            }

            if (*bufferId != -1) {
                if (buffer->length < minimumLength) {
                    badReply = 1;
                }
                if (error == DS_NoError && !badReply) {
                    error = fn_80253DB8(buffer, &messageError);
                }
                if (error == DS_NoError && !badReply) {
                    if (messageCommand != DSMSG_ReplyACK ||
                        messageError != DSREPLY_NoError) {
                        badReply = 1;
                    }
                }
                if (error != DS_NoError || badReply) {
                    fn_80254228(*bufferId);
                    *bufferId = -1;
                }
            }
        }
    }

    if (*bufferId == -1) {
        error = DS_Error800;
    }

    return error;
}
