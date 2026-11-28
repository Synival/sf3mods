#include <sf3/x014.h>

#include <sf3/1st.h>
#include <sf3/x002.h>
#include <sf3/x003.h>

// -------------------------------------------------------------------------------------------------------------------

[[gnu::section(".getPowerMsgDimensions")]]
void getPowerMsgDimensions(int32_t msgId, int32_t *widthOut, int32_t *heightOut) {
    getMsgDimensions(msgId & 0x7FFF, widthOut, heightOut);
    if (msgId & 0x8000)
        *widthOut += 44;
}

// -------------------------------------------------------------------------------------------------------------------

[[gnu::section(".writePowerMsgToDialog")]]
void writePowerMsgToDialog(int32_t msgId, dialog_t *dialog, int16_t x, int16_t y) {
    const int32_t realMsgId = msgId & 0x7FFF;

    if (msgId & 0x8000) {
        g_currentMessage[0] = 'P';
        g_currentMessage[1] = 'o';
        g_currentMessage[2] = 'w';
        g_currentMessage[3] = 'e';
        g_currentMessage[4] = 'r';
        g_currentMessage[5] = ' ';
        g_currentMessage[6] = '\0';
        g_currentMessageLength = 6;

        decodeMsgToMsgQueue(realMsgId);
        concatMsgQueueToCurrentMessage();
        g_currentMessage[g_currentMessageLength++] = '\0';

        //setDialogWriteColor(7 /* Light Blue */);
        writeWStrToDialog(g_currentMessage, dialog, x, y);
    }
    else
        writeMsgToDialog(realMsgId, dialog, x, y);
}
