#ifndef GT4_EE_TIME_H
#define GT4_EE_TIME_H

#ifdef __cplusplus
extern "C" {
#endif

/* Extended EE bus timer, and the elapsed time in microseconds. */
unsigned long long func_005B8450(void);
unsigned long long func_00578560(void);

/* Delay the calling thread using the EE alarm. */
int func_005AED18(unsigned int microseconds);
void func_00578B10(int microseconds);
int func_0053AE38(unsigned int microseconds);

#ifdef __cplusplus
}
#endif

#endif
