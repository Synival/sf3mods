INCLUDE "x014_intern.ld"

INCLUDE "1st.ld"
INCLUDE "gbr.ld"
INCLUDE "x002_extern.ld"
INCLUDE "x003_extern.ld"

SECTIONS
{
    . = 0x06088658;
    .writeDebugBattleInfoStrings : {
        KEEP(*(.writeDebugBattleInfoStrings));
        KEEP(*(.writeDebugBattleInfoLabelYs));
        . = ALIGN(4);
    }

    . = 0x060886a0;
    .writeDebugBattleInfo : {
        KEEP(*(.writeDebugBattleInfo));
        KEEP(*(.writeDebugUIntWithoutZeroesAtHex));
        KEEP(*(.writeDebugUIntWithoutZeroesAtDec));
        KEEP(*(.writeDebugStrAt));
        KEEP(*(.writeDebugFixedAt));
        KEEP(*(.writeAndTrackDebugPolyCharAnimFrame));
        *(.text .text.*)
        . = ALIGN(4);
        *(.rodata .rodata.*)
        . = ALIGN(4);
        *(.bss .bss.*)
        . = ALIGN(4);
        *(.data .data.*)
        . = ALIGN(4);
    }

    . = 0x06088804;
    .getPowerMsgDimensions : {
        KEEP(*(.getPowerMsgDimensions));
        . = ALIGN(4);
    }

    . = 0x06088830;
    .writePowerMsgToDialog : {
        KEEP(*(.writePowerMsgToDialog));
        . = ALIGN(4);
    }

    /* Discard a bunch of irrelevant stuff. */
    /DISCARD/ : { *(.comment .note.* .rel.* .rela.*) }
}
