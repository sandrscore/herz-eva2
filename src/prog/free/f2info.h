#ifndef F2INFO_H
#define F2INFO_H

/* The window wrappers forward these arguments to the choice dialog. */
extern void func_0016B770(int win);
extern void func_0016C490(int win, const char *text);
extern void func_0016C4D0(int win, void (*select)(int, void *), void *arg);
extern int func_0016C510(int win, int start);
extern void func_0016C640(int win, void (*update)(int, void *), void *arg);

struct Basket {
    int count;
    unsigned char items[16];
};

extern Basket *func_free_01F78B88(int cid);

extern void func_free_01F78E10(int menu, void *arg);
extern void func_free_01F78E48(int menu, void *arg);
extern int func_free_01F79838(int item);
extern int func_free_01F798B8(int item);
extern void func_free_01F79938(void);
extern void func_free_01F79958(void);
extern void func_free_01F79978(int item);
extern void func_free_01F799D0(const char *message);
extern void func_free_01F79A30(int sprite, int show);

#endif
