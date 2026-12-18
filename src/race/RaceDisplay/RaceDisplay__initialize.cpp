/* compiler: ee-gcc2.96-no-strict-aliasing */
/* RaceDisplay::initialize sets up the HUD on its first update. The display owns
 * the widgets below. The organization supplies race state and the default start logo.
 * The partial layouts describe fields used here or by the corresponding render
 * methods. Fields whose roles are uncertain retain their offsets. */
#include "types.h"

/* EE-GCC virtual table entries carry a signed adjustment to the receiver. */
struct DisplayMethod {
    s16 delta, index;
    void (*call)(void *, int);

    void invoke(void *receiver, int argument) const {
        call((char *)receiver + delta, argument);
    }
};

struct DisplayVTable {
    char pad00[0x40];
    DisplayMethod setRunMode;
    char pad48[0x1C0 - 0x48];
    DisplayMethod setDisplayTypeInReplay;
};

struct RaceQuery {
    s16 delta, index;
    int (*call)(void *);
};
struct DynamicsVTable {
    char pad00[0x128];
    RaceQuery getNumberOfLaps;
};

struct DynamicsConductor {
    char pad00[0x10140];
    DynamicsVTable *vtable;

    int totalLaps() {
        RaceQuery *entry = &vtable->getNumberOfLaps;
        return entry->call((char *)this + entry->delta);
    }
};

struct PGLUtexSet;
struct EntryCar {
    char pad00[4];
    DynamicsConductor *dynamics;
};
struct RaceEntry {
    char pad00[0x18];
    EntryCar *car;
};
struct EntryList {
    char pad00[8];
    RaceEntry **entries;
};
struct StartLogoResources {
    char pad00[0xC4];
    PGLUtexSet *texture;
};
struct ResourceLink {
    char pad00[4];
    StartLogoResources *resources;
};
struct Organization {
    char pad00[0x60];
    EntryList *list;
    char pad64[0x78 - 0x64];
    u64 raceId;
    ResourceLink *resourceLink;
    char pad84[0xF0 - 0x84];
    int flagF0;
    char padF4[0x924 - 0xF4];
    float scale924;
};

struct DisplaySettings {
    char pad00[0x39DF0];
    int displaySwitch;
    bool mode;
};
struct DisplayText {
    char pad00[0x88];
    const char *clockLabel;
};
struct RaceRecord {
    char pad00[0x12];
    u8 flag12;
    char pad13[5];
};
struct RaceMonitor {
    char pad00[0x12B4];
    PGLUtexSet *solidTexture, *metallicTexture;
};

struct AutomaticFader { char data[0x1C]; };
struct MiniMap {
    char pad00[0x34];
    float scaleX, scaleY;
    char pad3C[0x68 - 0x3C];
};
struct MessageDisplay {
    u32 flags;
    char pad04[8];
    float alpha;
    char pad10[0x10];
    u32 color;
    char pad24[0xC];
    PGLUtexSet *texture;
    char pad34[0x150 - 0x34];

    void setVisible(int visible) { flags = (flags & ~0xFFU) | visible; }
};
struct ReplayPlate {
    MessageDisplay message;
    PGLUtexSet *texture;
    int field154;
};
struct TimeDisplay {
    char pad00[0x18];
    u32 color, secondaryColor;
    PGLUtexSet *texture;
    float textWidth;
    AutomaticFader fader;
    s8 xOffset, yOffset;
    char label[0x20];
    char pad66[2];
    int alternateFormat;
    int time;
};
struct LapTimesDisplay {
    char pad00[0x20];
    int rows;
    char pad24[0x48 - 0x24];
};
struct LapCounter {
    char pad00[0x70];
    int maximum;
    char pad74[0x98 - 0x74];
};
struct TexturePanel { char data[0x1C]; };
struct Tooltip {
    char pad00[0x5C];
    u32 firstColor;
    char pad60[0x1AC - 0x60];
    u32 secondColor;
};
struct MusicDisplay {
    char pad00[0x18];
    int field18, field1C;
    float scaleX, scaleY;
    AutomaticFader fader;
};

struct RaceDisplay {
    DisplayVTable *vtable;
    Organization *org;
    void *field08;
    RaceMonitor *monitor;
    DynamicsConductor *dynamics;
    void *meterPanel;
    PGLUtexSet *externalStartLogo;
    int raceMode, runMode, viewFlag, viewMode;
    s8 target2C, pad2D, carIndex, playerSlot;

    /* The byte-sized bool fields occupy 32-bit allocation units on EE-GCC.
     * The display also accesses some neighbors directly as bytes. */
    union {
        s8 target30;
        struct { unsigned :24; bool displayMode:8; };
    };
    union {
        struct { bool flag34:8; unsigned :16; bool flag37:8; };
        u8 bytes34[4];
    };
    bool flag38:8, flag39:8, goalAvailable:8, flag3B:8;
    unsigned :16;
    bool initialized:8;
    unsigned :8;
    union {
        struct { bool flag40:8; unsigned :16; bool diveReplayMode:8; };
        u8 bytes40[4];
    };
    union {
        struct { bool flag44:8, flag45:8, flag46:8; unsigned :8; };
        u8 bytes44[4];
    };
    u8 flag48;
    char pad49[3];
    int field4C, field50;
    char pad54[0x10];
    int replayDisplay, field68, field6C;
    char pad70[0x40];
    int width, height;
    char padB8[4];

    AutomaticFader displayFader;
    char padD8[0x1108 - 0xD8];
    MiniMap miniMap;
    char oscillatorPanel[0x40];
    MessageDisplay startLogo;
    LapCounter lapCounter;
    char rankPanel[0x24];
    AutomaticFader positionFader;
    char pad13D8[0x13F0 - 0x13D8];
    LapTimesDisplay lapTimes;
    TimeDisplay formatClock, firstRecordTime, labeledClock, secondRecordTime, lapTime;
    TexturePanel positionLabel, lapLabel;
    char pad16A0[0x17B8 - 0x16A0];
    float scale17B8;
    char eventDisplay[0x228C - 0x17BC];
    MessageDisplay automobileMessage, message23DC, message252C;
    MessageDisplay resultLabel, resultScore, message291C, replayMessage;
    ReplayPlate replayPlate;
    char carIcon[0x2DA0 - 0x2D14];
    Tooltip tooltip;
    char pad2F50[0x3EEC - 0x2F50];
    MusicDisplay music;

    bool usesReplayDisplay() const { return runMode == 2 || runMode == 3; }
};

extern "C" {
extern DisplaySettings *D_00622F4C;
extern DisplayText *DisplayRText__rtext_ptrs_;
extern u8 D_00621514, D_00621515, D_00621516;
extern int D_006184F0;
extern const char D_006A0460[], D_006A0470[], D_006A0478[];  // replay plate, font, lap time
extern const char D_006A0498[], D_006A04A8[], D_006A04B0[];  // position, lap, replay
extern const char D_006A04C0[], D_006A04D0[], D_006A04E0[];  // scaled font, solid and metallic chips

int DynamicsConductor__getLimitTime(DynamicsConductor *);
int func_0034C470(DynamicsConductor *);  // test the goal coordinate against the course length
void RaceDisplay__setProjectionMatrix(RaceDisplay *, float, float, float, float);
void func_0039BBE0(RaceDisplay *);
void func_003A09E8(RaceDisplay *);
PGLUtexSet *func_003A1E10(const char *textureName);
void RaceDisplay__setObjectDisplaySwitch(RaceDisplay *, int, int);
void func_003A3930(void *);
void func_003A4308(TimeDisplay *, const char *label);
void race__clearWordPairAt0x1CAnd0x18(LapTimesDisplay *);
void RaceMessageDisplay__setMessage(MessageDisplay *, const char *, float, float);
void RaceMessageDisplay__setFont(MessageDisplay *, const char *, int);
void RaceMessageDisplay__clear(MessageDisplay *);
void RaceEventDisplay__clear(void *, float);
void RaceCarIconDisplay__clear(void *);
void AutomaticFader__fadein(AutomaticFader *, float);
void AutomaticFader__reset(AutomaticFader *);
void RaceRichCountDisplay__setTotal(LapCounter *, int);
void func_003ADF00(Tooltip *);
void func_003AE2B8(Tooltip *, int enabled);
void RaceDisplayObjectBase__setLocation(void *, short x, short y);
void RaceMiniMap__writeHalfwordPairAt0xAAnd0x8(void *, short width, short height);
void RaceDisplayObjectBase__setAlignment(void *, int, int);
void RaceDisplayObjectBase__selectTexture(void *, const char *);
void func_003BECB0(MiniMap *, Organization *);
bool func_00447F48(u64 raceId, RaceRecord *);
}

static const u32 lightGray = 0x80C8C8C8;
static const u32 white = 0x80FFFFFF;

extern "C" void RaceDisplay__initialize(RaceDisplay *self) {
    RaceRecord record;
    Organization *org = self->org;
    self->dynamics = org->list->entries[0]->car->dynamics;
    if (!self->bytes40[1] && org->flagF0 && self->usesReplayDisplay()) {
        self->vtable->setRunMode.invoke(self, 4);
    }
    self->meterPanel = 0;
    self->viewFlag = 0;
    self->viewMode = -10;
    self->target2C = -1;
    self->carIndex = 0;
    self->target30 = -1;
    self->flag34 = false;
    self->displayMode = D_00622F4C->mode;
    self->flag38 = false;
    self->flag39 = false;
    self->goalAvailable = false;
    self->flag3B = true;
    self->initialized = true;
    self->flag40 = false;
    self->diveReplayMode = false;
    self->flag44 = false;
    self->flag45 = false;
    self->flag46 = false;
    self->flag48 = 1;
    self->bytes44[3] = 0;
    D_00621514 = 0;
    D_00621515 = 0;
    D_00621516 = 0;
    self->field68 = 0;
    self->field4C = 0;
    self->field50 = 0;
    self->field6C = 0;

    MessageDisplay *resultLabel = &self->resultLabel;
    MessageDisplay *resultScore = &self->resultScore;
    MessageDisplay *replay = &self->replayMessage;
    ReplayPlate *plate = &self->replayPlate;
    MiniMap *map = &self->miniMap;
    AutomaticFader__reset(&self->displayFader);
    RaceDisplay__setObjectDisplaySwitch(self, 0, D_00622F4C->displaySwitch);
    RaceDisplay__setObjectDisplaySwitch(self, 2, 0);
    self->replayDisplay = -1;
    self->vtable->setDisplayTypeInReplay.invoke(self, D_00622F4C->displaySwitch & 1);
    bool longRace = self->dynamics->totalLaps() >= 10;
    bool hasTimeLimit = DynamicsConductor__getLimitTime(self->dynamics) != 0;
    // Both race queries run when the display is initialized.
    bool longOrTimed = longRace | hasTimeLimit;
    self->flag37 = false;
    self->flag38 = longOrTimed;

    RaceMessageDisplay__clear(&self->message252C);
    RaceMessageDisplay__clear(resultLabel);
    RaceMessageDisplay__clear(resultScore);
    RaceDisplayObjectBase__setAlignment(resultLabel, 2, 2);
    RaceDisplayObjectBase__setAlignment(resultScore, 2, 2);
    RaceMiniMap__writeHalfwordPairAt0xAAnd0x8(resultLabel, 560, 0);
    RaceMiniMap__writeHalfwordPairAt0xAAnd0x8(resultScore, 560, 0);
    RaceDisplayObjectBase__setLocation(resultLabel, 320, 264);
    RaceDisplayObjectBase__setLocation(resultScore, 320, 304);
    resultLabel->setVisible(true);
    resultScore->setVisible(true);

    RaceMessageDisplay__clear(replay);
    RaceMessageDisplay__clear(&plate->message);
    plate->texture = func_003A1E10(D_006A0460);
    func_003A3930(self->oscillatorPanel);
    func_003BECB0(map, org);
    if (self->raceMode == 8 || self->raceMode == 9) {
        map->scaleX = 0.75f;
        map->scaleY = 0.75f;
    }

    AutomaticFader__fadein(&self->positionFader, 0.0f);
    RaceMessageDisplay__setFont(&self->automobileMessage, D_006A0470, 0);
    RaceCarIconDisplay__clear(self->carIcon);
    LapTimesDisplay *lapTimes = &self->lapTimes;
    race__clearWordPairAt0x1CAnd0x18(lapTimes);
    self->formatClock.alternateFormat = true;

    TimeDisplay *firstRecord = &self->firstRecordTime;
    firstRecord->color = lightGray;
    AutomaticFader__fadein(&firstRecord->fader, 0.0f);
    firstRecord->time = -1;
    TimeDisplay *labeled = &self->labeledClock;
    func_003A4308(labeled, DisplayRText__rtext_ptrs_->clockLabel);
    labeled->time = -1;
    TimeDisplay *secondRecord = &self->secondRecordTime;
    secondRecord->time = -1;
    secondRecord->color = lightGray;
    AutomaticFader__fadein(&secondRecord->fader, 0.0f);
    TimeDisplay *lapTime = &self->lapTime;
    lapTime->texture = func_003A1E10(D_006A0478);
    lapTime->xOffset = -8;
    lapTime->yOffset = 7;
    lapTime->time = -1;
    RaceDisplayObjectBase__selectTexture(&self->positionLabel, D_006A0498);
    RaceDisplayObjectBase__selectTexture(&self->lapLabel, D_006A04A8);
    self->scale17B8 = org->scale924;

    int laps = self->dynamics->totalLaps();
    int rows = laps;
    if (rows >= 4 || rows == 0)
        rows = 3;
    lapTimes->rows = rows;
    LapCounter *counter = &self->lapCounter;
    counter->maximum = 999;
    RaceRichCountDisplay__setTotal(counter, laps);
    if (func_0034C470(self->dynamics)) {
        self->goalAvailable = true;
    } else {
        bool found = func_00447F48(org->raceId, &record);
        self->goalAvailable = found && record.flag12 != 0;
    }
    func_0039BBE0(self);
    func_003A09E8(self);
    RaceEventDisplay__clear(self->eventDisplay, 0.0f);

    if (self->usesReplayDisplay() && !org->flagF0 && !self->bytes34[2]) {
        RaceMessageDisplay__setMessage(replay, D_006A04B0, 0.0f, 0.0f);
        replay->color = white;
    }
    MessageDisplay *message = &self->message23DC;
    RaceMessageDisplay__setFont(message, D_006A04C0, 1);
    message->color = lightGray;
    message->alpha = 1.0f;
    RaceMessageDisplay__clear(message);
    MessageDisplay *otherMessage = &self->message291C;
    RaceMessageDisplay__setFont(otherMessage, D_006A04C0, 1);
    otherMessage->color = lightGray;
    otherMessage->alpha = 1.0f;
    RaceMessageDisplay__clear(otherMessage);

    MessageDisplay *startLogo = &self->startLogo;
    RaceMessageDisplay__clear(startLogo);
    PGLUtexSet *texture;
    if (self->externalStartLogo)
        texture = self->externalStartLogo;
    else
        texture = org->resourceLink->resources->texture;
    startLogo->texture = texture;
    startLogo->color = white;
    RaceDisplayObjectBase__setLocation(startLogo, 604, 441);
    RaceDisplayObjectBase__setAlignment(startLogo, 13, 1);
    startLogo->alpha = 1.0f;

    float left, right;
    if (D_006184F0) {
        const float margin = (640.0f * 4.0f / 3.0f - 640.0f) * 0.5f;
        left = -margin;
        right = 640.0f + margin;
    } else {
        left = 0.0f;
        right = 640.0f;
    }
    RaceDisplay__setProjectionMatrix(self, left, right, 480.0f, 0.0f);
    self->width = 640;
    self->height = 448;
    RaceMonitor *monitor = self->monitor;
    if (monitor) {
        monitor->solidTexture = func_003A1E10(D_006A04D0);
        monitor = self->monitor;
        monitor->metallicTexture = func_003A1E10(D_006A04E0);
    }
    Tooltip *tooltip = &self->tooltip;
    MusicDisplay *music = &self->music;
    func_003ADF00(tooltip);
    self->tooltip.firstColor = 0x80A7A5A5;
    self->tooltip.secondColor = 0x80A7A5A5;
    func_003AE2B8(tooltip, true);
    music->scaleX = 1.0f;
    music->field18 = 0;
    music->scaleY = 1.0f;
    music->field1C = 0;
    RaceDisplayObjectBase__setLocation(music, 41, 432);
    RaceMiniMap__writeHalfwordPairAt0xAAnd0x8(music, 0, 0);
    AutomaticFader__reset(&self->music.fader);
}
