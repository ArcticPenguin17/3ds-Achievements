// Drawing the theme's pictures: see ss_draw.h.
#include "ss_draw.h"

#include "assets.h"
#include "draw.h"

#include "theme_module.h"           // after every other header

static int s_clip0 = 0, s_clip1 = SCREEN_HEIGHT;

// ---- Unpacking: LZMA (lc 3, lp 0, pb 2), as make_assets.py packs it. Every bit is decoded with how
// likely it is to be 0 after what came before it (of 2048), which moves as they come.

#define LC          3
#define POS_MASK    3           // (1 << pb) - 1
#define STATES      12

typedef u16 Prob;
typedef struct { Prob choice, choice2, low[POS_MASK + 1][8], mid[POS_MASK + 1][8], high[256]; } LengthProbs;

static struct
{
    Prob        match[STATES][POS_MASK + 1], rep[STATES], rep0[STATES], rep1[STATES], rep2[STATES];
    Prob        rep0Long[STATES][POS_MASK + 1];
    Prob        slot[4][64], special[115], align[16];
    LengthProbs length, repLength;
    Prob        literal[1 << LC][0x300];
} s_probs;

static const u8 *s_in;
static u32       s_range, s_code;

static inline u32 Bit(Prob *p)
{
    u32 bound = (s_range >> 11) * *p, bit;
    if (s_code < bound)
        s_range = bound, *p += (2048 - *p) >> 5, bit = 0;
    else
        s_range -= bound, s_code -= bound, *p -= *p >> 5, bit = 1;
    if (s_range < 1u << 24)
        s_range <<= 8, s_code = s_code << 8 | *s_in++;
    return bit;
}

// A number of bits, the highest first (Bits) or the lowest first (BitsUp), each bit's odds by those before it.
static u32 Bits(Prob *probs, int bits)
{
    u32 m = 1;
    for (int i = 0; i < bits; i++)
        m = m << 1 | Bit(&probs[m]);
    return m - (1u << bits);
}

static u32 BitsUp(Prob *probs, int bits)
{
    u32 m = 1, n = 0;
    for (int i = 0; i < bits; i++)
    {
        u32 b = Bit(&probs[m]);
        m = m << 1 | b, n |= b << i;
    }
    return n;
}

static u32 Length(LengthProbs *l, u32 at)
{
    if (!Bit(&l->choice))
        return Bits(l->low[at], 3);
    if (!Bit(&l->choice2))
        return 8 + Bits(l->mid[at], 3);
    return 16 + Bits(l->high, 8);
}

void Ss_Unpack(void)
{
    static bool done;
    if (done)
        return;
    done = true;

    u32 state = 0, rep[4] = { 0, 0, 0, 0 };     // how far back the last few copies were from, - 1
    u8 *const end = g_pixels + SS_PIXELS;
    for (Prob *p = (Prob *)&s_probs; p < (Prob *)(&s_probs + 1); p++)
        *p = 1024;
    s_in = (const u8 *)PACKED + 1;              // (the first byte is always 0)
    s_range = 0xFFFFFFFF, s_code = 0;
    for (int i = 0; i < 4; i++)
        s_code = s_code << 8 | *s_in++;

    // (Made and checked by make_assets.py, so there's nothing to go wrong in it.)
    for (u8 *to = g_pixels; to < end;)
    {
        u32 at = (u32)(to - g_pixels) & POS_MASK, length;
        if (!Bit(&s_probs.match[state][at]))
        {
            // One byte: after a copy, its odds also go by the byte the copy would have had next.
            Prob *probs = s_probs.literal[to > g_pixels ? to[-1] >> (8 - LC) : 0];
            u32   m = 1;
            if (state >= 7)
                for (u32 like = to[-(s32)rep[0] - 1]; m < 0x100;)
                {
                    u32 wanted = like >> 7 & 1, b = Bit(&probs[((1 + wanted) << 8) + m]);
                    like <<= 1, m = m << 1 | b;
                    if (wanted != b)
                        break;
                }
            while (m < 0x100)
                m = m << 1 | Bit(&probs[m]);
            *to++ = (u8)m;
            state = state < 4 ? 0 : state < 10 ? state - 3 : state - 6;
            continue;
        }
        if (!Bit(&s_probs.rep[state]))
        {
            // A copy from somewhere new: its length, then how far back.
            rep[3] = rep[2], rep[2] = rep[1], rep[1] = rep[0];
            length = Length(&s_probs.length, at);
            state = state < 7 ? 7 : 10;
            u32 slot = Bits(s_probs.slot[length < 4 ? length : 3], 6), back = slot;
            if (slot >= 4)
            {
                int more = (int)(slot >> 1) - 1;
                back = (2 | (slot & 1)) << more;
                if (slot < 14)
                    back += BitsUp(s_probs.special + back - slot, more);
                else
                {
                    u32 n = 0;
                    for (int i = 0; i < more - 4; i++)
                    {
                        s_range >>= 1;
                        u32 b = s_code >= s_range;
                        if (b)
                            s_code -= s_range;
                        n = n << 1 | b;
                        if (s_range < 1u << 24)
                            s_range <<= 8, s_code = s_code << 8 | *s_in++;
                    }
                    back += (n << 4) + BitsUp(s_probs.align, 4);
                }
            }
            rep[0] = back;
        }
        else
        {
            // From as far back as one of the last four.
            if (!Bit(&s_probs.rep0[state]))
            {
                if (!Bit(&s_probs.rep0Long[state][at]))
                {
                    *to = to[-(s32)rep[0] - 1];
                    to++;
                    state = state < 7 ? 9 : 11;
                    continue;
                }
            }
            else
            {
                u32 back;
                if (!Bit(&s_probs.rep1[state]))
                    back = rep[1];
                else
                {
                    if (!Bit(&s_probs.rep2[state]))
                        back = rep[2];
                    else
                        back = rep[3], rep[3] = rep[2];
                    rep[2] = rep[1];
                }
                rep[1] = rep[0], rep[0] = back;
            }
            length = Length(&s_probs.repLength, at);
            state = state < 7 ? 8 : 11;
        }
        for (const u8 *from = to - rep[0] - 1, *stop = to + length + 2; to < stop && to < end;)
            *to++ = *from++;
    }
}

void Ss_Clip(int y0, int y1)
{
    s_clip0 = y0 < 0 ? 0 : y0;
    s_clip1 = y1 > SCREEN_HEIGHT ? SCREEN_HEIGHT : y1;
    Draw_ClipRows(y0, y1);
}

void Ss_Background(gfxScreen_t screen, const Picture *p)
{
    Ss_Unpack();
    Draw_Pixels(screen, 0, 0, p->w, p->h, p->data, p->h * 3);
}

void Ss_SpritePart(gfxScreen_t screen, const Picture *p, int from, int count, int x, int y)
{
    const int width = Draw_Width(screen);
    Ss_Unpack();
    if (from < 0)
        count += from, x -= from, from = 0;
    if (from + count > p->w)
        count = p->w - from;
    // Rows of the sprite (from its top) that are inside the clip: r0..r1.
    int r0 = s_clip0 - y, r1 = s_clip1 - y;
    r0 = r0 < 0 ? 0 : r0;
    r1 = r1 > p->h ? p->h : r1;
    if (count <= 0 || r0 >= r1)
        return;
    u8 *fb = Draw_Buffer(screen);
    for (int c = 0; c < count; c++)
    {
        int dx = x + c;
        if (dx < 0 || dx >= width)
            continue;
        // Both columns run from the bottom row up: the sprite's row r is (h - 1 - r) from its
        // start, the screen's row dy is (SCREEN_HEIGHT - 1 - dy) from the column's.
        const u8 *src = p->data + ((size_t)(from + c) * p->h + (p->h - r1)) * 4;
        u8 *dst = fb + ((size_t)dx * SCREEN_HEIGHT + (SCREEN_HEIGHT - (y + r1))) * 3;
        for (int r = r1 - 1; r >= r0; r--, src += 4, dst += 3)
        {
            int a = src[3];
            if (a == 0)
                continue;
            if (a == 255)
            {
                dst[0] = src[0], dst[1] = src[1], dst[2] = src[2];
                continue;
            }
            a += a >> 7;            // 0..256
            dst[0] = (u8)((src[0] * a + dst[0] * (256 - a)) >> 8);
            dst[1] = (u8)((src[1] * a + dst[1] * (256 - a)) >> 8);
            dst[2] = (u8)((src[2] * a + dst[2] * (256 - a)) >> 8);
        }
    }
}

void Ss_Sprite(gfxScreen_t screen, const Picture *p, int x, int y)
{
    Ss_SpritePart(screen, p, 0, p->w, x, y);
}

void Ss_Stretch(gfxScreen_t screen, const Picture *p, int x, int y, int w, int cap)
{
    if (w > p->w)
        w = p->w;
    if (cap > w / 2)
        cap = w / 2;
    Ss_SpritePart(screen, p, 0, w - cap, x, y);
    Ss_SpritePart(screen, p, p->w - cap, cap, x + w - cap, y);
}
