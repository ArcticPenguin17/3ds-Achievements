// Made by make_assets.py: don't edit.
#ifndef SS_ASSETS_H
#define SS_ASSETS_H

#include "ss_draw.h"

extern const Picture BG_TOP;
extern const Picture BG_SHARE_TOP;
extern const Picture PLATE;
extern const Picture LBL_ACH;
extern const Picture LBL_POINTS;
extern const Picture LBL_COINS;
extern const Picture LBL_BOUGHT;
extern const Picture LBL_PRICE;
extern const Picture DIGIT_0;
extern const Picture DIGIT_1;
extern const Picture DIGIT_2;
extern const Picture DIGIT_3;
extern const Picture DIGIT_4;
extern const Picture DIGIT_5;
extern const Picture DIGIT_6;
extern const Picture DIGIT_7;
extern const Picture DIGIT_8;
extern const Picture DIGIT_9;
extern const Picture DIGIT_SLASH;
extern const Picture BAR_TRACK;
extern const Picture BAR_FULL;
extern const Picture LBL_RECENT;
extern const Picture YBOX;
extern const Picture STRIP;
extern const Picture BTN_A;
extern const Picture BTN_B;
extern const Picture BTN_X;
extern const Picture BTN_Y;
extern const Picture BTN_START;
extern const Picture BRK_TL;
extern const Picture BRKS_TL;
extern const Picture BRK_TR;
extern const Picture BRKS_TR;
extern const Picture BRK_BL;
extern const Picture BRKS_BL;
extern const Picture BRK_BR;
extern const Picture BRKS_BR;
extern const Picture COIN;
extern const Picture PLAYCOIN;
extern const Picture BOX_ON;
extern const Picture BOX_OFF;
extern const Picture BG_ALBUM;
extern const Picture TAB_HOME_OFF;
extern const Picture TAB_HOME_ON;
extern const Picture TAB_LIBRARY_OFF;
extern const Picture TAB_LIBRARY_ON;
extern const Picture TAB_STORE_OFF;
extern const Picture TAB_STORE_ON;
extern const Picture TAG_L;
extern const Picture TAG_R;
extern const Picture BG_LIST;
extern const Picture BG_DETAILS_ON;
extern const Picture BG_DETAILS_OFF;
extern const Picture BG_SETTINGS;
extern const Picture BG_LIBRARY;
extern const Picture SORT_TAB;
extern const Picture STAR;
extern const Picture BG_PAGE;
extern const Picture NOTE;
extern const Picture BG_STORE;
extern const Picture STORE_ROW;
extern const Picture PTAG;
extern const Picture PRICE_0;
extern const Picture PRICE_1;
extern const Picture PRICE_2;
extern const Picture PRICE_3;
extern const Picture PRICE_4;
extern const Picture PRICE_5;
extern const Picture PRICE_6;
extern const Picture PRICE_7;
extern const Picture PRICE_8;
extern const Picture PRICE_9;
extern const Picture BANNER;
extern const Picture POPUP;
extern const Picture POPUP_BTN;
extern const Picture CLOCK;

// Every picture, unpacked (Ss_Unpack), and packed.
#define SS_PIXELS 3297860
extern u8        g_pixels[SS_PIXELS];
extern const u32 PACKED[43631];

// The share screen's picture: where it goes in its frame.
#define SHARE_X 110
#define SHARE_Y 30
#define SHARE_SHOWN 180

#endif
