extern void RaceMonitor__renderCallback(void);

void race__forwardToRaceMonitor_renderCallback(void)
{
    RaceMonitor__renderCallback();
}
