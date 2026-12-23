/* Included before every game file: functions ee-gcc knows without a declaration.
 * Undeclared, the PC compiler would take them to return int. */
float sinf(float x);
float cosf(float x);
float sqrtf(float x);
float fabsf(float x);
double fabs(double x);
int abs(int x);
/* A call, so a longer translated text is copied whole. */
char *strcpy(char *d, const char *s);
#define __builtin_strcpy strcpy
