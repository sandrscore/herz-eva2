#ifndef GAME_ASSERT_H
#define GAME_ASSERT_H
/* debug.c assert reporter (0x1051d0). Expression form: matches the ELF. */
extern void func_001051D0(const char *file, int line, const char *expr);
#define ASSERT(e) ((e) ? (void)0 : func_001051D0(__FILE__, __LINE__, #e))
#endif
