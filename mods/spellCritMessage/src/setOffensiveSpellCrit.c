#include <sf3/x013.h>

#if SCENARIO == 1
    #define MSG_ID_CAST_SPELL 0x771
    #define MSG_ID_USE_ITEM   0x772
#elif SCENARIO == 2
    #define MSG_ID_CAST_SPELL 0x805
    #define MSG_ID_USE_ITEM   0x806
#elif SCENARIO == 3
    #define MSG_ID_CAST_SPELL 0x89e
    #define MSG_ID_USE_ITEM   0x89f
#elif SCENARIO == 4
    #define MSG_ID_CAST_SPELL 0x78f
    #define MSG_ID_USE_ITEM   0x790
#else
    #error Unknown scenario!
#endif

// -------------------------------------------------------------------------------------------------------------------

[[gnu::section(".setOffensiveSpellCrit")]]
void setOffensiveSpellCrit() {
    g_criticalHit = true;

    // Look for the "load battle popup dialog" command and set the 0x8000 bit on the message.
    // Only apply to the "cast spell" and "use item" messages. These are the only messages that could need this.
    const battleCmd_e16 *readUntil = g_battleCommandQueueWrite;
    for (battleCmd_e16 *bcmd = g_battleCommandQueue; bcmd + 1 != readUntil; bcmd++) {
        if (*bcmd != BCMD_START_BATTLE_POPUP_DIALOG)
            continue;
        battleCmd_e16 nextBCmd = *(bcmd + 1);
        if (nextBCmd == MSG_ID_CAST_SPELL || nextBCmd == MSG_ID_USE_ITEM) {
            *(bcmd + 1) |= 0x8000u;
            return;
        }
    }
}
