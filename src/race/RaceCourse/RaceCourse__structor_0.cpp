/* compiler: ee-gcc2.96-no-strict-aliasing */
// Partial layouts. The constructor labels and listener vtable identify the
// existing game symbols. The file and pit data have their own destructors.
struct PitmenData {
    char storage[0x70];
    PitmenData() __asm__("PitmenData__structor_0");
};

struct CourseFile {
    void *data;
    int state;
    CourseFile() __asm__("func_004072E0");
};

struct RaceCourse;
struct Listener {
    virtual ~Listener();
};

struct D_0067E1F0 : Listener {
    // Registered with course data by func_00394D48. The embedded listener
    // borrows its enclosing course for its entire lifetime.
    RaceCourse &owner;
    D_0067E1F0(RaceCourse &course) : owner(course) {}
    virtual ~D_0067E1F0();
};

struct CourseData;
struct RaceCourse {
    char *modelBuffer;
    CourseData *course;
    int stateA, stateB, stateC;  // Individual roles still unresolved.
    void *world;                 // Back pointer set by func_003BFF80.
    void *resource;              // Released by func_003951D0.
    PitmenData pitmen;
    CourseFile file;
    D_0067E1F0 listener;
    int adValues[5];             // Loaded from the .ad file by func_00395078.
    int section;
    int extraState;

    RaceCourse() __asm__("func_00394C20");
    virtual ~RaceCourse();
};

RaceCourse::RaceCourse()
    : modelBuffer(0), course(0), stateA(0), stateB(0), stateC(0),
      world(0), resource(0), listener(*this)
{
    adValues[4] = 0;
    extraState = 0;
    adValues[0] = 0;
    adValues[1] = 0;
    adValues[2] = 0;
    adValues[3] = 0;
    section = -1;  // Use the full runway until a section is selected.
}
