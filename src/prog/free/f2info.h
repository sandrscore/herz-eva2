#ifndef F2INFO_H
#define F2INFO_H

struct Basket {
    int count;
    unsigned char items[16];
};

extern Basket *func_free_01F78B88(int cid);

extern void func_free_01F78E10(int menu);
extern void func_free_01F78E48(int menu);
extern int func_free_01F79838(int item);
extern int func_free_01F798B8(int item);
extern void func_free_01F79938(void);
extern void func_free_01F79958(void);
extern void func_free_01F79978(int item);
extern void func_free_01F799D0(const char *message);
extern void func_free_01F79A30(int sprite, int show);

#endif
