#ifndef GAME_ASSERT_H
#define GAME_ASSERT_H
extern void FUN_001051d0(const char *file, int line, const char *expr);
#define ASSERT(e) do { if (!(e)) FUN_001051d0(__FILE__, __LINE__, #e); } while (0)
#endif
