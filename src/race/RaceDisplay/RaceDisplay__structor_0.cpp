/* compiler: ee-gcc2.96-no-strict-aliasing */
/* RaceDisplay::RaceDisplay(): constructs the HUD's display elements (panels, meters, message and
 * time displays, tooltip, MTR meters, music display), clears the race state and display flags
 * (view flag -1, view mode -10, flag3B and flag3C set, flag48 set) and, when no other display is
 * alive, loads the shared GPB texture set (initialize_gpb); sGpbRefCount counts the displays.
 * Layout and names follow RaceDisplay::initialize (0039B3E8) and RaceDisplay::update (0039DBB8). */
#include "types.h"

class RText {
public:
    RText() __asm__("func_003AE850");
private:
    char body[0x4];
};

class AutomaticFader {
public:
    AutomaticFader() __asm__("func_003A9758");
private:
    char body[0x1C];
};

class TexSet {
public:
    TexSet() __asm__("func_00574D78");
private:
    char body[0x30];
};

class RaceOnboardPanel {
public:
    RaceOnboardPanel() __asm__("func_003A84F0");
private:
    char body[0xC50];
};

class RaceSimplePanel {
public:
    RaceSimplePanel() __asm__("func_003A7538");
private:
    char body[0x38C];
};

class RaceSteeringDisplay {
public:
    RaceSteeringDisplay() __asm__("func_003A5CC8");
private:
    char body[0x24];
};

class RaceMiniMap {
public:
    RaceMiniMap() __asm__("func_003BEC40");
private:
    char body[0x68];
};

class GTMiniLogo {
public:
    GTMiniLogo() __asm__("func_003A3900");
private:
    char body[0x40];
};

class RaceMessageDisplay {
public:
    RaceMessageDisplay() __asm__("func_003A49A0");
private:
    char body[0x150];
};

class RaceLapDisplay {
public:
    RaceLapDisplay() __asm__("func_003AB198");
private:
    char body[0x98];
};

class RaceRankDisplay {
public:
    RaceRankDisplay() __asm__("func_003A3AE0");
private:
    char body[0x58];
};

class RaceLapTimesDisplay {
public:
    RaceLapTimesDisplay() __asm__("func_003A4600");
private:
    char body[0x48];
};

class RaceTimeDisplay {
public:
    RaceTimeDisplay() __asm__("func_003A4360");
private:
    char body[0x70];
};

class RaceTexturePanel {
public:
    RaceTexturePanel() __asm__("func_003A5288");
private:
    char body[0x1C];
};

class RaceSpeedDisplay {
public:
    RaceSpeedDisplay() __asm__("func_003A6368");
private:
    char body[0x70];
};

class SmoothValue {
public:
    SmoothValue() __asm__("func_003DD7C8");
private:
    char body[0x4];
};

class RaceEventDisplay {
public:
    RaceEventDisplay() __asm__("func_003A4E68");
private:
    char body[0xAD0];
};

class RaceReplayModeDisplay {
public:
    RaceReplayModeDisplay() __asm__("func_003AE5A8");
private:
    char body[0x158];
};

class RaceCarIconDisplay {
public:
    RaceCarIconDisplay() __asm__("func_003A65C0");
private:
    char body[0x64];
};

class RaceRefuelMeter {
public:
    RaceRefuelMeter() __asm__("func_003A5998");
private:
    char body[0x28];
};

class RaceTooltipDisplay {
public:
    RaceTooltipDisplay() __asm__("func_003ADDA8");
private:
    char body[0xC5C];
};

class RacePriusPanel {
public:
    RacePriusPanel() __asm__("func_003A9D80");
private:
    char body[0x254];
};

class RaceMTRMeterPanel {
public:
    RaceMTRMeterPanel() __asm__("func_003AC3E8");
private:
    char body[0x1E0];
};

class RaceMTRGravityMeter {
public:
    RaceMTRGravityMeter() __asm__("func_003AC818");
private:
    char body[0x30];
};

class RaceMTRSpeedMeterPanel {
public:
    RaceMTRSpeedMeterPanel() __asm__("func_003ACE18");
private:
    char body[0x38];
};

class RaceMTRMultiFunctionDisplay {
public:
    RaceMTRMultiFunctionDisplay() __asm__("func_003AD4D8");
private:
    char body[0x54];
};

class RaceMusicDisplay {
public:
    RaceMusicDisplay() __asm__("func_003AE2D8");
private:
    char body[0x10];
};


class RaceDisplayBase {
public:
    virtual void cleanup();
};

class RaceDisplay : public RaceDisplayBase {
public:
    RaceDisplay();
    virtual void cleanup();
    void initialize_gpb();

    static s32 sGpbRefCount;

    void *org;
    void *field08;
    void *monitor;
    void *dynamics;
    void *meterPanel;
    void *externalStartLogo;
    s32 raceMode;
    s32 runMode;
    s32 viewFlag;
    s32 viewMode;
    s8 target2C;
    s8 field2D;
    s8 carIndex;
    s8 playerSlot;
    /* The byte-sized bool fields occupy 32-bit allocation units on EE-GCC. */
    s8 target30;
    bool flag31:8, flag32:8, displayMode:8;
    bool flag34:8, flag35:8, flag36:8, flag37:8;
    bool flag38:8, flag39:8, goalAvailable:8, flag3B:8;
    bool flag3C:8, flag3D:8, initialized:8, flag3F:8;
    bool flag40:8, flag41:8, flag42:8, diveReplayMode:8;
    bool flag44:8, flag45:8, flag46:8;
    u8 flag47;
    u8 flag48;
    char pad49[3];
    s32 field4C;
    s32 field50;
    s32 field54;
    s32 field58;
    char pad5C[8];
    s32 replayDisplay;
    char pad68[0xB8 - 0x68];
    RText rtext;                  /* 0xB8 */
    AutomaticFader displayFader;  /* 0xBC */
    TexSet texSet;                /* 0xD8 */
    RaceOnboardPanel onboardPanel; /* 0x108 */
    RaceSimplePanel simplePanel;  /* 0xD58 */
    RaceSteeringDisplay steering; /* 0x10E4 */
    RaceMiniMap miniMap;          /* 0x1108 */
    GTMiniLogo miniLogo;          /* 0x1170 */
    RaceMessageDisplay startLogo; /* 0x11B0 */
    RaceLapDisplay lapCounter;    /* 0x1300 */
    RaceRankDisplay rankPanel;    /* 0x1398 */
    RaceLapTimesDisplay lapTimes; /* 0x13F0 */
    RaceTimeDisplay formatClock;  /* 0x1438 */
    RaceTimeDisplay firstRecordTime; /* 0x14A8 */
    RaceTimeDisplay labeledClock; /* 0x1518 */
    RaceTimeDisplay secondRecordTime; /* 0x1588 */
    RaceTimeDisplay lapTime;      /* 0x15F8 */
    RaceTexturePanel positionLabel; /* 0x1668 */
    RaceTexturePanel lapLabel;    /* 0x1684 */
    RaceTexturePanel texturePanel16A0; /* 0x16A0 */
    RaceTexturePanel texturePanel16BC; /* 0x16BC */
    RaceSpeedDisplay speed0;      /* 0x16D8 */
    RaceSpeedDisplay speed1;      /* 0x1748 */
    SmoothValue scale17B8;        /* 0x17B8 */
    RaceEventDisplay eventDisplay; /* 0x17BC */
    RaceMessageDisplay automobileMessage; /* 0x228C */
    RaceMessageDisplay message23DC; /* 0x23DC */
    RaceMessageDisplay message252C; /* 0x252C */
    RaceMessageDisplay resultLabel; /* 0x267C */
    RaceMessageDisplay resultScore; /* 0x27CC */
    RaceMessageDisplay message291C; /* 0x291C */
    RaceMessageDisplay replayMessage; /* 0x2A6C */
    RaceReplayModeDisplay replayPlate; /* 0x2BBC */
    RaceCarIconDisplay carIcon;   /* 0x2D14 */
    RaceRefuelMeter refuelMeter;  /* 0x2D78 */
    RaceTooltipDisplay tooltip;   /* 0x2DA0 */
    RacePriusPanel priusPanel;    /* 0x39FC */
    RaceMTRMeterPanel mtrMeter;   /* 0x3C50 */
    RaceMTRGravityMeter mtrGravity; /* 0x3E30 */
    RaceMTRSpeedMeterPanel mtrSpeed; /* 0x3E60 */
    RaceMTRMultiFunctionDisplay mtrMulti; /* 0x3E98 */
    RaceMusicDisplay music;       /* 0x3EEC */
};

RaceDisplay::RaceDisplay() {
    org = 0;
    field08 = 0;
    monitor = 0;
    dynamics = 0;
    meterPanel = 0;
    externalStartLogo = 0;
    raceMode = 0;
    runMode = 0;
    viewFlag = -1;
    viewMode = -10;
    target2C = 0;
    field2D = 0;
    carIndex = 0;
    playerSlot = 0;
    target30 = 0;
    flag31 = false;
    flag32 = false;
    displayMode = false;
    flag34 = false;
    flag35 = false;
    flag36 = false;
    flag37 = false;
    flag38 = false;
    flag39 = false;
    goalAvailable = false;
    flag3B = true;
    flag3C = true;
    flag3D = false;
    initialized = false;
    flag3F = false;
    flag41 = false;
    flag42 = false;
    diveReplayMode = false;
    flag44 = false;
    flag45 = false;
    flag46 = false;
    flag47 = 0;
    flag48 = 1;
    field4C = 0;
    field50 = 0;
    field54 = 0;
    field58 = 0;
    replayDisplay = 0;
    if (sGpbRefCount == 0)
        initialize_gpb();
    sGpbRefCount++;
}
