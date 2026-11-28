#include "sf3/x014.h"

#include "sf3/x002.h"

#include "sf3/1st.h"

#if SCENARIO == 1
#include "sf3/gbr.h"
#endif

// -------------------------------------------------------------------------------------------------------------------

#define ZERO_IF_NULL(x, y) ((x) == NULL ? 0 : ((x)->y))

// -------------------------------------------------------------------------------------------------------------------

#if SCENARIO == 1
constexpr int c_labelCount = 9;
#else
constexpr int c_labelCount = 13;
#endif

[[gnu::section(".writeDebugBattleInfoStrings")]]
alignas(4) static const char c_writeDebugBattleInfoStrings[c_labelCount][5] = {
    "Text", "TVer", "TPol", "DPol",
    "OBJ ", "PART", "SEFF",
#if SCENARIO != 1
    // No polygon counts for characters or stages in Scenario 1
    "ChrA", "ChrB", "StgA", "StgB",
#endif
    "frmA", "frmB"
};

#define C(y) (uint16_t) ((60 + (y) * 0x80u))

[[gnu::section(".writeDebugBattleInfoLabelYs")]]
alignas(4) static uint16_t c_labelCoord[c_labelCount] = {
#if SCENARIO == 1
    C( 9), C(10), C(11), C(13),
    C(15), C(16), C(17),
    // No polygon counts for characters or stages in Scenario 1
    C(24), C(25),
#else
    C(10), C(11), C(12), C(13),
    C(15), C(16), C(17),
    C(19), C(20), C(21), C(22),
    C(24), C(25),
#endif
};

// -------------------------------------------------------------------------------------------------------------------

static uint16_t *TC(size_t idx)
    { return (uint16_t *) (c_labelCoord[idx] + 0x25e58000u); }
static uint16_t *VC(size_t idx)
    { return TC(idx) + 1; }

// -------------------------------------------------------------------------------------------------------------------

static void writeAndTrackDebugPolyCharAnimFrame(
    polyChar_t *polyChar,
#if SCENARIO != 1
    FIXED frames[3],
#endif
    uint16_t *pos
) {
#if SCENARIO != 1
    if (polyChar == NULL)
        return;
#endif

    polyCharAnimDef_t *animDef = getPolyCharAnimDef(polyChar, polyChar->animId);
    FIXED startFrame = getAnimDefStartFrame(animDef) * 0x10000 + polyChar->currentFrameFixed;

#if SCENARIO != 1
    frames[2] = frames[1];
    frames[1] = frames[0];
    frames[0] = startFrame;
    startFrame = frames[2];
#endif

    writeDebugFixed(startFrame, pos);
}

// -------------------------------------------------------------------------------------------------------------------

[[gnu::section(".writeDebugBattleInfo")]]
void writeDebugBattleDebug(void) {
    if (!(g_debugMode && g_debugMode_X014))
        return;

#if SCENARIO != 1
    writeDebugPolyCharAnimationInfo(g_polyCharAttacker);
#endif
    writeDebugBattleLoadingInfo();

    constexpr int c_valueCount = c_labelCount - 3;
    const int32_t c_value[c_valueCount] = {
#if SCENARIO == 1
        GBR.totalVertices,
        GBR.totalPolygons,
        GBR.dispPolygons,
#else
        g_totalVertices,
        g_totalPolygons,
        g_dispPolygons,
#endif

        getPolyCharBoneCount(),
        getPolyCharModelPartCount(),
        getSprEffCount(),

#if SCENARIO != 1
        ZERO_IF_NULL(g_polyCharAttacker, polygonCount),
        ZERO_IF_NULL(g_polyCharVictim,   polygonCount),
        g_someStageLoadingVariable1,
        g_someStageLoadingVariable2,
#endif
    };

    // Write all values first.
    writeDebugUIntWithoutZeroes(0x25c7d000u - getSomeAvailableVRamThingBackwards(), VC(0));
    for (size_t i = 0; i < c_valueCount; i++)
        writeDebugUIntWithoutZeroes(hexToDec((uint32_t) c_value[i]), VC(i + 1));

#if SCENARIO == 1
    writeAndTrackDebugPolyCharAnimFrame(g_polyCharAttackerVictim[0], VC(c_labelCount - 2));
    writeAndTrackDebugPolyCharAnimFrame(g_polyCharAttackerVictim[1], VC(c_labelCount - 1));
#else
    writeAndTrackDebugPolyCharAnimFrame(g_polyCharAttackerVictim[0], g_debugLastThreeAttackerFrames, VC(c_labelCount - 2));
    writeAndTrackDebugPolyCharAnimFrame(g_polyCharAttackerVictim[1], g_debugLastThreeVictimFrames,   VC(c_labelCount - 1));
#endif

    // Write the labels last so they override values.
    for (size_t i = 0; i < c_labelCount; i++)
        writeDebugStr(c_writeDebugBattleInfoStrings[i], TC(i));
}
