#include "bitmap_font.h"
#include <Adafruit_GFX.h>

extern void drawPixel(int x, int y);

Adafruit_GFX *gfxDisplay = nullptr;

void setGraphicsDisplay(Adafruit_GFX *display)
{
  gfxDisplay = display;
}

const byte *getBitmap(byte b1, byte b2)
{
  if (b1 < 0x7F)
  {
    switch (b1)
    {
    case '\'':
      return UA_APOSTROPHE;
    case '.':
      return UA_PERIOD;
    case ',':
      return UA_COMMA;
    case '!':
      return UA_EXCLAMATION;
    case '?':
      return UA_QUESTION;
    case '(':
      return UA_OPEN_PAREN;
    case ')':
      return UA_CLOSE_PAREN;
    case '+':
      return UA_PLUS;
    case '-':
      return UA_MINUS;
    case '=':
      return UA_EQUALS;
    case '0':
      return UA_0;
    case '1':
      return UA_1;
    case '2':
      return UA_2;
    case '3':
      return UA_3;
    case '4':
      return UA_4;
    case '5':
      return UA_5;
    case '6':
      return UA_6;
    case '7':
      return UA_7;
    case '8':
      return UA_8;
    case '9':
      return UA_9;
    case ' ':
      return nullptr;
    default:
      return nullptr;
    }
  }

  if (b1 == 0xD0)
  {
    switch (b2)
    {
    case 0x90:
      return UA_A_UPPER;
    case 0x91:
      return UA_B_UPPER;
    case 0x92:
      return UA_V_UPPER;
    case 0x93:
      return UA_H_UPPER;
    case 0x94:
      return UA_D_UPPER;
    case 0x95:
      return UA_E_UPPER;
    case 0x84:
      return UA_YE_UPPER;
    case 0x96:
      return UA_ZH_UPPER;
    case 0x97:
      return UA_Z_UPPER;
    case 0x98:
      return UA_U_UPPER;
    case 0x86:
      return UA_I_UPPER;
    case 0x87:
      return UA_YI_UPPER;
    case 0x99:
      return UA_YOT_UPPER;
    case 0x9A:
      return UA_K_UPPER;
    case 0x9B:
      return UA_L_UPPER;
    case 0x9C:
      return UA_M_UPPER;
    case 0x9D:
      return UA_N_UPPER;
    case 0x9E:
      return UA_O_UPPER;
    case 0x9F:
      return UA_P_UPPER;
    case 0xA0:
      return UA_R_UPPER;
    case 0xA1:
      return UA_S_UPPER;
    case 0xA2:
      return UA_T_UPPER;
    case 0xA3:
      return UA_UO_UPPER;
    case 0xA4:
      return UA_F_UPPER;
    case 0xA5:
      return UA_KH_UPPER;
    case 0xA6:
      return UA_C_UPPER;
    case 0xA7:
      return UA_CH_UPPER;
    case 0xA8:
      return UA_SH_UPPER;
    case 0xA9:
      return UA_SHCH_UPPER;
    case 0xAE:
      return UA_YU_UPPER;
    case 0xAF:
      return UA_YA_UPPER;
    case 0xB0:
      return UA_A_LOWER;
    case 0xB1:
      return UA_B_LOWER;
    case 0xB2:
      return UA_V_LOWER;
    case 0xB3:
      return UA_H_LOWER;
    case 0xB4:
      return UA_D_LOWER;
    case 0xB5:
      return UA_E_LOWER;
    case 0xB6:
      return UA_ZH_LOWER;
    case 0xB7:
      return UA_Z_LOWER;
    case 0xB8:
      return UA_U_LOWER;
    case 0xB9:
      return UA_YOT_LOWER;
    case 0xBA:
      return UA_K_LOWER;
    case 0xBB:
      return UA_L_LOWER;
    case 0xBC:
      return UA_M_LOWER;
    case 0xBD:
      return UA_N_LOWER;
    case 0xBE:
      return UA_O_LOWER;
    case 0xBF:
      return UA_P_LOWER;
    case 0xAC:
      return UA_SOFT_MARK_UPPER;
    }
  }
  else if (b1 == 0xD1)
  {
    switch (b2)
    {
    case 0x94:
      return UA_YE_LOWER;
    case 0x96:
      return UA_I_LOWER;
    case 0x97:
      return UA_YI_LOWER;
    case 0x80:
      return UA_R_LOWER;
    case 0x81:
      return UA_S_LOWER;
    case 0x82:
      return UA_T_LOWER;
    case 0x83:
      return UA_UO_LOWER;
    case 0x84:
      return UA_F_LOWER;
    case 0x85:
      return UA_KH_LOWER;
    case 0x86:
      return UA_C_LOWER;
    case 0x87:
      return UA_CH_LOWER;
    case 0x88:
      return UA_SH_LOWER;
    case 0x89:
      return UA_SHCH_LOWER;
    case 0x8C:
      return UA_SOFT_MARK_LOWER;
    case 0x8E:
      return UA_YU_LOWER;
    case 0x8F:
      return UA_YA_LOWER;
    }
  }

  return nullptr;
}

void drawBitmapShape(int startX, int startY, const byte *bitmap)
{
  for (int y = 0; y < 16; y++)
  {
    byte row1 = pgm_read_byte(&bitmap[y * 2]);
    byte row2 = pgm_read_byte(&bitmap[y * 2 + 1]);
    for (int x = 0; x < 8; x++)
    {
      if (row1 & (1 << x))
      {
        drawPixel(startX + x, startY + y);
      }
      if (row2 & (1 << x))
      {
        drawPixel(startX + 8 + x, startY + y);
      }
    }
  }
}

byte getLetterWidth(const byte *bitmap)
{
  byte width = 0;

  for (byte col = 0; col < 16; col++)
  {
    bool isEmpty = true;

    for (byte row = 0; row < 16; row++)
    {
      byte idx = (col < 8) ? row * 2 : row * 2 + 1;
      byte shift = (col < 8) ? col : (col - 8);
      byte letterByte = pgm_read_byte(&bitmap[idx]);
      if (letterByte & (1 << shift))
      {
        isEmpty = false;
        break;
      }
    }

    if (!isEmpty)
    {
      width = col + 1;
    }
  }

  return width;
}

void drawLetters(int startX, int startY, const byte **letters, byte numLetters)
{
  int x = startX;

  for (byte i = 0; i < numLetters; i++)
  {
    drawBitmapShape(x, startY, letters[i]);

    byte letterWidth = getLetterWidth(letters[i]);
    x += letterWidth + 1;
  }
}

void drawString(int startX, int startY, const char *str)
{
  int x = startX;

  for (int i = 0; str[i] != '\0'; i++)
  {
    byte b = (byte)str[i];

    if (b == ' ')
    {
      x += 8;
    }
    // English ASCII characters and digits - use Adafruit_GFX
    else if (b >= 32 && b < 127)
    {
      if (gfxDisplay)
      {
        gfxDisplay->setCursor(x, startY);
        gfxDisplay->setTextSize(2);
        gfxDisplay->setTextColor(HIGH);
        gfxDisplay->write(b);
        x += 14;
      }
    }
    // UTF-8 Cyrillic
    else if (b >= 0x80)
    {
      byte b1 = b;
      byte b2 = (byte)str[i + 1];
      const byte *bitmap = getBitmap(b1, b2);

      if (bitmap)
      {
        drawBitmapShape(x, startY, bitmap);
        byte letterWidth = getLetterWidth(bitmap);
        x += letterWidth + 2;
      }
      i++;
    }
  }
}

const byte **stringToBitmaps(const char *str, byte *outLength)
{
  byte count = 0;

  for (int i = 0; str[i] != '\0'; i++)
  {
    if ((byte)str[i] > 0x7F)
    {
      byte b1 = (byte)str[i];
      byte b2 = (byte)str[i + 1];
      if (getBitmap(b1, b2) != nullptr)
      {
        count++;
      }
      i++;
    }
  }

  if (count == 0)
  {
    *outLength = 0;
    return nullptr;
  }

  const byte **bitmaps = (const byte **)malloc(count * sizeof(byte *));
  if (!bitmaps)
  {
    *outLength = 0;
    return nullptr;
  }

  byte idx = 0;
  for (int i = 0; str[i] != '\0'; i++)
  {
    if ((byte)str[i] > 0x7F)
    {
      byte b1 = (byte)str[i];
      byte b2 = (byte)str[i + 1];
      const byte *bitmap = getBitmap(b1, b2);
      if (bitmap != nullptr)
      {
        bitmaps[idx++] = bitmap;
      }
      i++;
    }
  }

  *outLength = count;
  return bitmaps;
}

int getStringWidth(const char *str)
{
  int width = 0;

  for (int i = 0; str[i] != '\0'; i++)
  {
    byte b = (byte)str[i];

    if (b == ' ')
    {
      width += 8;
    }
    else if (b >= 32 && b < 127)
    {
      width += 14; // English text with size 2
    }
    else if (b >= 0x80)
    {
      byte b1 = b;
      byte b2 = (byte)str[i + 1];
      const byte *bitmap = getBitmap(b1, b2);

      if (bitmap)
      {
        width += getLetterWidth(bitmap) + 2;
      }
      i++;
    }
  }

  return width;
}