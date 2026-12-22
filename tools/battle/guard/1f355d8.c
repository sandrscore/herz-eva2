/* Matches, but only with the pointer load written in both far cases. */
void func_battle_01F355D8(BtNpc *arg0)
{
    BtPos *p;

    if (func_battle_01F51028(arg0->x0->x9C) > 0.1f) {
        p = (BtPos *) arg0->x3C;
    } else {
        *(int *) &arg0->x44 = *(unsigned short *) &arg0->x44;
        if (*(int *) &arg0->x44 < 0x98E4 || *(int *) &arg0->x44 > 0xE71C) {
            p = (BtPos *) arg0->x3C;
        } else {
            func_battle_01F32438(arg0, 5, NULL);
            return;
        }
    }
    func_battle_01F32438(arg0, 6, p);
}
