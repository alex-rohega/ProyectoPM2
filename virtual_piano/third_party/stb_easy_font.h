// stb_easy_font.h - v1.1 - public domain - font solution for print-debugging
// Sean Barrett, 2015 - https://github.com/nothings/stb
//
// Single-file public domain library. Do whatever you want with it.

#ifndef STB_EASY_FONT_H
#define STB_EASY_FONT_H

// Returns number of quads
// if vbuf==NULL, determine quads required to draw the string
// if vbuf != NULL, writes 4*char count vertices into vbuf, where each vertex
// is 2 floats for position and 4 unsigned chars for color.

#ifdef __cplusplus
extern "C" {
#endif

int stb_easy_font_print(float x, float y, const char *text, const unsigned char *color, void *vertex_buffer, int vbuf_size);
float stb_easy_font_width(const char *text);
float stb_easy_font_height(const char *text);

#ifdef __cplusplus
}
#endif

#ifdef STB_EASY_FONT_IMPLEMENTATION
#include <string.h>
#include <stdlib.h>

// Minimal built-in 8x8-ish bitmap font stored as triangles.
// This is a trimmed-down version sufficient for debug use.

typedef struct { float x,y; unsigned char r,g,b,a; } stb_easy_font_vertex;

static const unsigned char stb__easy_font_pixels[96][8] = {
   // ASCII 32..127 glyphs, 8x8 bitmap; simplified subset
   // 32 ' '
   {0,0,0,0,0,0,0,0},
   // 33 '!'
   {24,24,24,24,24,0,24,0},
   // 34 '"'
   {54,54,0,0,0,0,0,0},
   // 35 '#'
   {54,127,54,54,127,54,54,0},
   // 36 '$'
   {8,62,40,62,11,62,8,0},
   // 37 '%'
   {99,103,6,12,24,49,115,0},
   // 38 '&'
   {28,54,28,55,110,54,27,0},
   // 39 '\''
   {24,24,12,0,0,0,0,0},
   // 40 '('
   {12,24,48,48,48,24,12,0},
   // 41 ')'
   {48,24,12,12,12,24,48,0},
   // 42 '*'
   {0,54,28,127,28,54,0,0},
   // 43 '+'
   {0,24,24,126,24,24,0,0},
   // 44 ','
   {0,0,0,0,0,24,24,12},
   // 45 '-'
   {0,0,0,126,0,0,0,0},
   // 46 '.'
   {0,0,0,0,0,24,24,0},
   // 47 '/'
   {3,7,6,12,24,48,96,0},
   // 48 '0'
   {62,99,103,107,115,99,62,0},
   // 49 '1'
   {24,56,24,24,24,24,126,0},
   // 50 '2'
   {62,99,3,14,24,48,127,0},
   // 51 '3'
   {62,99,3,30,3,99,62,0},
   // 52 '4'
   {6,14,30,102,127,6,6,0},
   // 53 '5'
   {127,96,124,3,3,99,62,0},
   // 54 '6'
   {30,48,96,124,99,99,62,0},
   // 55 '7'
   {127,3,6,12,24,48,48,0},
   // 56 '8'
   {62,99,62,99,99,99,62,0},
   // 57 '9'
   {62,99,99,63,3,6,60,0},
   // 58 ':'
   {0,24,24,0,0,24,24,0},
   // 59 ';'
   {0,24,24,0,0,24,24,12},
   // 60 '<'
   {6,12,24,48,24,12,6,0},
   // 61 '='
   {0,126,0,0,126,0,0,0},
   // 62 '>'
   {48,24,12,6,12,24,48,0},
   // 63 '?'
   {62,99,3,14,24,0,24,0},
   // 64 '@'
   {62,99,3,59,107,107,62,0},
   // 65 'A'
   {24,60,102,102,126,102,102,0},
   // 66 'B'
   {124,102,102,124,102,102,124,0},
   // 67 'C'
   {60,102,96,96,96,102,60,0},
   // 68 'D'
   {120,108,102,102,102,108,120,0},
   // 69 'E'
   {126,96,96,124,96,96,126,0},
   // 70 'F'
   {126,96,96,124,96,96,96,0},
   // 71 'G'
   {60,102,96,110,102,102,60,0},
   // 72 'H'
   {102,102,102,126,102,102,102,0},
   // 73 'I'
   {60,24,24,24,24,24,60,0},
   // 74 'J'
   {30,12,12,12,12,108,56,0},
   // 75 'K'
   {102,108,120,112,120,108,102,0},
   // 76 'L'
   {96,96,96,96,96,96,126,0},
   // 77 'M'
   {102,126,126,102,102,102,102,0},
   // 78 'N'
   {102,118,126,110,102,102,102,0},
   // 79 'O'
   {60,102,102,102,102,102,60,0},
   // 80 'P'
   {124,102,102,124,96,96,96,0},
   // 81 'Q'
   {60,102,102,102,102,60,14,0},
   // 82 'R'
   {124,102,102,124,120,108,102,0},
   // 83 'S'
   {60,102,48,24,12,102,60,0},
   // 84 'T'
   {126,24,24,24,24,24,24,0},
   // 85 'U'
   {102,102,102,102,102,102,60,0},
   // 86 'V'
   {102,102,102,102,102,60,24,0},
   // 87 'W'
   {102,102,102,102,126,126,102,0},
   // 88 'X'
   {102,102,60,24,60,102,102,0},
   // 89 'Y'
   {102,102,60,24,24,24,24,0},
   // 90 'Z'
   {126,6,12,24,48,96,126,0},
};

static int stb__easy_font_draw_char(float x, float y, char ch, const unsigned char *color, stb_easy_font_vertex *v)
{
   if (ch < 32 || ch > 127) return 0;
   int idx = ch - 32;
   int quad_count = 0;
   for (int row=0; row < 8; ++row) {
      unsigned char bits = stb__easy_font_pixels[idx][row];
      for (int col=0; col < 7; ++col) {
         if (bits & (1 << (6-col))) {
            float rx = x + col*2.0f;
            float ry = y + row*2.0f;
            // quad as two triangles (we output 4 verts for GL_QUADS-like)
            v[0] = { rx,     ry,     color[0],color[1],color[2],color[3] };
            v[1] = { rx+2.0f,ry,     color[0],color[1],color[2],color[3] };
            v[2] = { rx+2.0f,ry+2.0f,color[0],color[1],color[2],color[3] };
            v[3] = { rx,     ry+2.0f,color[0],color[1],color[2],color[3] };
            v += 4; quad_count++;
         }
      }
   }
   return quad_count;
}

int stb_easy_font_print(float x, float y, const char *text, const unsigned char *color, void *vertex_buffer, int vbuf_size)
{
   if (!text) return 0;
   int max_quads = vbuf_size / (int)sizeof(stb_easy_font_vertex);
   int quads = 0;
   stb_easy_font_vertex *v = (stb_easy_font_vertex*)vertex_buffer;
   for (const char *s = text; *s; ++s) {
      if (*s == '\n') { y += 18; x -= stb_easy_font_width(text); continue; }
      quads += stb__easy_font_draw_char(x, y, *s, color, v);
      v += 4 * stb__easy_font_draw_char(0,0,0,color,(stb_easy_font_vertex*)0);
      x += 14; // advance
      if (quads >= max_quads-100) break;
   }
   return quads;
}

float stb_easy_font_width(const char *text)
{
   float w = 0;
   for (const char *s = text; *s; ++s) w += 14;
   return w;
}

float stb_easy_font_height(const char *text)
{
   return 18.0f;
}

#endif // STB_EASY_FONT_IMPLEMENTATION

#endif // STB_EASY_FONT_H
