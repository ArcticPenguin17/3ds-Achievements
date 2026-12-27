#ifndef SS_DRAW_H
#define SS_DRAW_H

// Drawing the theme's pictures (assets.c, made by make_assets.py): backgrounds copied whole,
// sprites blended over what's there by their alpha.

#include <3ds.h>

// A picture stored the way the framebuffer is: w columns, each from its bottom row up. A
// background is B G R (3 bytes a pixel), a sprite B G R A (4).
typedef struct
{
    u16       w, h;
    const u8 *data;
} Picture;

// Unpacks the pictures, once (drawing one does it too, so nothing has to call this first).
void    Ss_Unpack(void);

// A background filling the screen from its top left.
void    Ss_Background(gfxScreen_t screen, const Picture *p);

// A sprite with its top left at (x, y).
void    Ss_Sprite(gfxScreen_t screen, const Picture *p, int x, int y);

// Columns from..from + count of a sprite, the first of them at x.
void    Ss_SpritePart(gfxScreen_t screen, const Picture *p, int from, int count, int x, int y);

// A sprite made wider than it needs to be (a plate, a strip, a tag) shown w pixels wide: its left
// part, then its last cap columns (its right end).
void    Ss_Stretch(gfxScreen_t screen, const Picture *p, int x, int y, int w, int cap);

// Sprites only touch rows y0 to y1 (exclusive) from now on (and the app's drawing too:
// Draw_ClipRows), until called with 0 and SCREEN_HEIGHT.
void    Ss_Clip(int y0, int y1);

#endif
