#include <6502.h>
#include <lynx.h>
#include <tgi.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "4x6font.h"
#include "4x8font.h"


SCB_REHV_PAL char_sprite = {
    BPP_4 | TYPE_NORMAL,
    REHV,
    0x01,
    0,
    NULL,
    0, 0,	
    0x0100, 0x0100,
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }		// only two pens used, background, white
};

// static variables to reduce code size
unsigned char **font;
unsigned char xc;
char *c;


void _outtext_font(uint8_t fg, uint8_t bg)
{
  // initialize
  while (*c) {
    // Character in printable range?
    if ((*c > 0x20) && (*c < 0x7E)) {
        char_sprite.data = font[*c-0x20];
        char_sprite.hpos = xc;
        char_sprite.penpal[0] = (fg << 4) + (bg); 
    }
    else {
        char_sprite.data = font[0];         // space
        char_sprite.hpos = xc;
        char_sprite.penpal[0] = (bg << 4); 
    }
    
    tgi_sprite(&char_sprite);
    xc += 4;
    c++;
  }
}


void outtext_4x6(uint8_t x, uint8_t y, uint8_t fg, uint8_t bg, char *s)
{
    c = s;
    xc = x;
    char_sprite.vpos = y; 

    // set font
    font = &font4x6[0];

    _outtext_font(fg, bg);
}


void outtext_4x8(uint8_t x, uint8_t y, uint8_t fg, uint8_t bg, char *s)
{
    c = s;
    xc = x;
    char_sprite.vpos = y; 

    // set font
    font = &font4x8[0];

    _outtext_font(fg, bg);
}


void main (void)
{
  // Setup TGI
  tgi_install(tgi_static_stddrv);
  tgi_init();
  tgi_setdrawpage(0);
  tgi_setviewpage(0);
  tgi_clear();
  tgi_setcolor(TGI_COLOR_GREEN);
  tgi_bar(0, 0, 159, 101);
  tgi_setcolor(TGI_COLOR_WHITE);

                         //012345678901234567890
  outtext_4x8(0, 0, 0x0F, 0x00, "abcdefghijklmnopqrstuvwxyz");
  outtext_4x8(0, 8, 0x0F, 0x00, "012345679");
  outtext_4x8(0, 16, 0x0F, 0x00, "!@#$%^&*()-=_+[]{}\\|");
  outtext_4x8(0, 24, 0x0F, 0x00, ";':\",.<>/?~`");

  outtext_4x6(0, 40, 0x0F, 0x00, "abcdefghijklmnopqrstuvwxyz");
  outtext_4x6(0, 46, 0x0F, 0x00, "012345679");
  outtext_4x6(0, 52, 0x0F, 0x00, "!@#$%^&*()-=_+[]{}\\|");
  outtext_4x6(0, 58, 0x0F, 0x00, ";':\",.<>/?~`");

 
  tgi_outtextxy(0, 80, "This is TGI font!");

  while(1);
}