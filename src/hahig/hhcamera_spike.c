#include "game_assert.h"

#define HHCA_OBJTYPE 0x4143 /* 'CA' */

typedef struct HHCameraWork {
    char  pad0[240];
    float world_screen[4][4];   /* +240 */
    char  pad1[476 - 304];
    float fov;                  /* +476 */
    char  pad2[496 - 480];
    float dist;                 /* +496 */
    float p[8];                 /* +500..+528 */
} HHCameraWork;

typedef struct HHCamera {
    char          pad0[228];
    HHCameraWork *work;         /* +228 */
    char          pad1[244 - 232];
    unsigned short objtype;     /* +244 */
} HHCamera;

extern float FUN_001b4d80(float);          /* atanf */
extern void  FUN_00112558(HHCamera *self);

float *hh_camera_world_screen_matrix_get_001127b8(HHCamera *self)
{
#line 587
    ASSERT(self != 0 && "hh_camera_world_screen_matrix_get:ヌルオブジェクトが渡されました");
#line 589
    ASSERT(self->objtype == HHCA_OBJTYPE);
    return &self->work->world_screen[0][0];
}

void hh_camera_set_00111c28(HHCamera *self, float dist, float p0, float p1, float p2,
                            float p3, float p4, float p5, float p6, float p7)
{
    HHCameraWork *w;
#line 260
    ASSERT(self->objtype == HHCA_OBJTYPE);
    w = self->work;
    w->dist = dist;
    w->fov = FUN_001b4d80(512.0f / dist * 0.5f) * 2.0f;
    w->p[0] = p0; w->p[1] = p1; w->p[2] = p2; w->p[3] = p3;
    w->p[4] = p4; w->p[5] = p5; w->p[6] = p6; w->p[7] = p7;
    FUN_00112558(self);
}
