#include <U8g2lib.h>
#include <Arduino.h>

#include "Icons.h"
U8G2_KS0108_ERM19264_F u8g2(U8G2_R2, 13, 12, 14, 27, 26, 25, 33, 32, 17, 16, 5, 18, 19, U8X8_PIN_NONE);
// U8G2_KS0108_ERM19264_F u8g2(U8G2_R2, D0, D1, D2, D3, D4, D5, D6, D7, EN, CS, CS0, CS1, CS2, RESET);

int Hou = 0, Min = 0;
int Spe = 0, Rsp = 0;
int Oil = 0, CooT = 0;
int BatV = 0;
int Odo = 0;
float Trip = 0;
float CurO = 0, AvaO = 0;
char Gear;
unsigned long BT1 = 0, BT2 = 0;
bool Button = 0;

void IRAM_ATTR button();
void display(int);

void IRAM_ATTR button()
{
  BT1 = millis();
  if (BT1 - BT2 > 250)
  {
    Button = 1;
    BT2 = BT1;
  }
}

void setup()
{
  pinMode(2, OUTPUT);
  u8g2.begin();
  Serial.begin(115200);
  u8g2.enableUTF8Print();
  pinMode(0, INPUT);
  attachInterrupt(digitalPinToInterrupt(0), button, FALLING);
}

void loop()
{
  static int i = 0, s = 0;
  i = i - (-1);
  i = i % 151;
  Spe = i;
  Rsp = i * 40;
  Oil = i * 100 / 150;
  CooT = i;
  Trip = CurO = AvaO = float(float(i) / 10.0);
  Trip *= 59;
  Odo = 4701 * i;
  // Gear = i;
  while (Button)
  {
    s++;
    s %= 3;
    Button = 0;
  }
  Button = 0;
  display(s);
  delay(375);
}

void display(int s)
{
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_helvB12_te);
  u8g2.setCursor(75, 13);
  u8g2.printf("%02d %02d", Hou, Min);
  u8g2.setCursor(92, 11);
  u8g2.printf(":");
  switch (s)
  {
  case 0:
  {
    u8g2.setFont(u8g2_font_inb24_mr);
    u8g2.setCursor(85, 44);
    u8g2.printf("%c", 'N');
    u8g2.drawRFrame(75, 17, 40, 30, 5); /**/
    u8g2.setFont(u8g2_font_helvB12_te);
    break;
  }
  case 1:
  {
    if (CurO >= 0 && CurO < 10)
      u8g2.setCursor(75, 30);
    else
      u8g2.setCursor(66, 30);
    u8g2.printf("%d.%d", int(CurO), int(CurO * 10) % 10);
    u8g2.drawXBMP(98, 24, 28, 6, OPHKM);
    if (AvaO >= 0 && AvaO < 10)
      u8g2.setCursor(75, 46);
    else
      u8g2.setCursor(66, 46);
    u8g2.printf("%d.%d", int(AvaO), int(AvaO * 10) % 10);
    u8g2.drawXBMP(98, 40, 28, 6, OPHKM);
    /*if (Trip >= 0 && Trip < 10)
      u8g2.setCursor(89, 47);
    else if (Trip >= 10 && Trip < 100)
      u8g2.setCursor(80, 47);
    else
      u8g2.setCursor(71, 47);
    u8g2.printf("%d.%d", int(Trip), int(Trip * 10) % 10);
    u8g2.drawXBMP(111, 41, 10, 6, KM);*/
    break;
  }
  case 2:
  {
    u8g2.setCursor(75, 30);
    u8g2.printf("%02d.%dV", int(BatV), int(BatV * 10) % 10);
    if (CooT <= 99)
    {
      u8g2.setCursor(77, 46);
      u8g2.printf("%02d°C", CooT);
    }
    else
    {
      u8g2.setCursor(72, 46);
      u8g2.printf("%d°C", CooT);
    }
    break;
  }
  }
  u8g2.setCursor(64, 63);
  u8g2.printf("%06d", Odo);
  // u8g2.drawRFrame(1, 14, 62, 36, 5);
  // u8g2.drawRFhrame(129, 14, 62, 36, 5);
  u8g2.setFont(u8g2_font_logisoso32_tn);
  if (Spe >= 0 && Spe <= 9)
    u8g2.setCursor(22, 48);
  else if (Spe >= 10 && Spe <= 99)
    u8g2.setCursor(12, 48);
  else
    u8g2.setCursor(2, 48);
  u8g2.printf("%d", Spe);
  u8g2.setCursor(134, 48);
  u8g2.printf("%01d.%01d", (Rsp / 1000), (Rsp % 1000 / 100));
  for (int i = 4; i < 66; i++)
  {
    if (i % 4 == 0)
    {
      u8g2.drawVLine(i - 4, 57, 1);
      u8g2.drawVLine(i - 4, 62, 1);
    }
    if (i % 5 == 0)
    {
      u8g2.drawVLine(i + 126, 57, 1);
      u8g2.drawVLine(i + 126, 62, 1);
    }
  }
  // u8g2.drawFrame(-1, 56, 61, 8);
  // u8g2.drawFrame(132, 56, 61, 8);
  u8g2.drawHLine(0, 56, 61);
  u8g2.drawHLine(0, 63, 61);
  u8g2.drawHLine(131, 56, 61);
  u8g2.drawHLine(131, 63, 61);
  u8g2.drawBox(0, 58, Spe * 64 / 160 + 1, 4);
  u8g2.drawBox(191 - (Rsp / 100), 58, Rsp / 100 + 1, 4);

  u8g2.drawRFrame(20, 2, 39, 13, 3);
  u8g2.drawRFrame(133, 2, 39, 13, 3);
  if (Oil * 35 / 100 == 1)
  {
    u8g2.drawVLine(22, 5, 7);
  }
  else if (Oil * 35 / 100 == 2)
  {
    u8g2.drawVLine(22, 5, 7);
    u8g2.drawVLine(23, 5, 7);
  }
  else if (Oil * 35 / 100 >= 3)
  {
    u8g2.drawRBox(22, 4, Oil * 35 / 100, 9, 1);
  }
  if (CooT >= 50 && CooT <= 130)
  {
    if ((CooT - 50) * 35 / 80 == 1)
    {
      u8g2.drawVLine(169, 5, 7);
    }
    else if ((CooT - 50) * 35 / 80 == 2)
    {
      u8g2.drawVLine(168, 5, 7);
      u8g2.drawVLine(169, 5, 7);
    }
    else if ((CooT - 50) * 35 / 80 >= 3)
    {
      u8g2.drawRBox(170 - ((CooT - 50) * 35 / 80), 4, (CooT - 50) * 35 / 80, 9, 1);
    }
  }
  else if (CooT > 130)
  {
    u8g2.drawRBox(135, 4, 35, 9, 1);
  }
  for (int i = 0; i < 5; ++i)
  {
    u8g2.drawVLine(i * 6 + 27, 3, 1);
    u8g2.drawVLine(i * 6 + 140, 3, 1);
    u8g2.drawVLine(i * 6 + 27, 13, 1);
    u8g2.drawVLine(i * 6 + 140, 13, 1);
  }

  u8g2.drawXBMP(1, 2, 14, 12, FUEL);
  u8g2.drawXBMP(177, 2, 14, 12, WATEM);
  u8g2.drawXBMP(16, 6, 3, 5, EMPTY);
  u8g2.drawXBMP(60, 6, 3, 5, FULL);
  u8g2.drawXBMP(129, 6, 3, 5, HOT);
  u8g2.drawXBMP(173, 6, 3, 5, COOL);
  u8g2.drawXBMP(118, 57, 10, 6, KM);
  u8g2.drawXBMP(22, 49, 19, 6, KPH);
  u8g2.drawXBMP(147, 49, 25, 6, KRPM);
  // u8g2.drawVLine(64, 10, 44);
  // u8g2.drawVLine(127, 10, 44);
  u8g2.sendBuffer();
}

/////////
/*u8g2.drawHLine(16, 1, 47);
u8g2.drawHLine(16, 12, 47);
u8g2.drawHLine(129, 1, 47);
u8g2.drawHLine(129, 12, 47);
u8g2.drawVLine(16, 1, 12);
u8g2.drawVLine(62, 1, 12);
u8g2.drawVLine(129, 1, 12);
u8g2.drawVLine(175, 1, 12);
u8g2.drawFrame(16, 1, 46,12 );
u8g2.drawFrame(129, 1, 47, 12);*/
//////////////
//////////////
/*for (int i = 0; i < 65; i++)
  {
    if (i % 4 == 0 && i != 0)
    {
      u8g2.drawVLine(i - 1, 1, 3);
      u8g2.drawVLine(i - 1, 10, 3);
    }
    if (i % 8 == 0 && i != 0)
    {
      u8g2.drawVLine(i - 1, 4, 1);
      u8g2.drawVLine(i - 1, 9, 1);
    }
    if (i % 5 == 0)
    {
      u8g2.drawVLine(i + 127, 1, 3);
      u8g2.drawVLine(i + 127, 10, 3);
    }
    if (i % 10 == 0)
    {
      u8g2.drawVLine(i + 132, 4, 1);
      u8g2.drawVLine(i + 132, 9, 1);
    }
  }
  u8g2.drawHLine(0, 1, 64);
  u8g2.drawHLine(0, 12, 64);
  u8g2.drawHLine(128, 1, 64);
  u8g2.drawHLine(128, 12, 64);
  u8g2.drawBox(0, 1, Spe * 64 / 160, 12);
  u8g2.drawBox(192 - (Rsp / 100), 1, Rsp / 100, 12);*/
////////////

/*void display()
{
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_logisoso32_tn);
  u8g2.setCursor(9, 48);
  u8g2.printf("%03d", Spe);
  u8g2.setCursor(131, 48);
  u8g2.printf("%01d.%01d", (Rsp/1000),(Rsp%1000/100));
  for (int i = 0; i < 64; i++)
  {
    if (i % 4 == 0 && i % 8 != 0)
      u8g2.drawHLine(0, i, 3);
    if (i % 8 == 0)
      u8g2.drawHLine(0, i, 5);
    if (i % 10 == 0)
      u8g2.drawHLine(186, i - 6, 5);
  }
  u8g2.drawVLine(0, 0, 64);
  u8g2.drawVLine(9, 0, 64);
  u8g2.drawVLine(182, 0, 64);
  u8g2.drawVLine(191, 0, 64);
  u8g2.drawVLine(64, 0, 64);
  u8g2.drawVLine(127, 0, 64);
  u8g2.sendBuffer();
}*/
/*u8g2.setCursor(13, 63);
u8g2.printf("km/h");
u8g2.setCursor(136, 63);
u8g2.printf("kr/min");*/
/*for (int i = 1; i < 7; ++i)
 {
   u8g2.drawFrame(12 + 7 * i, 2, 6, 11);
 }
 for (int i = 1; i < 8; ++i)
 {
   u8g2.drawFrame(126 + 6 * i, 2, 5, 11);
 }*/
/*u8g2.drawVLine(182, 0, 64);
u8g2.drawVLine(191, 0, 64);*/
/*if (CurO >= 0 && CurO < 10)
      u8g2.setCursor(75, 13);
    else
      u8g2.setCursor(66, 13);
    u8g2.printf("%d.%d", int(CurO), int(CurO * 10) % 10);
    u8g2.drawXBMP(98, 7, 28, 6, OPHKM);
    if (AvaO >= 0 && AvaO < 10)
      u8g2.setCursor(75, 29);
    else
      u8g2.setCursor(66, 29);
    u8g2.printf("%d.%d", int(AvaO), int(AvaO * 10) % 10);
    u8g2.drawXBMP(98, 23, 28, 6, OPHKM);
    if (Trip >= 0 && Trip < 10)
      u8g2.setCursor(89, 47);
    else if (Trip >= 10 && Trip < 100)
      u8g2.setCursor(80, 47);
    else
      u8g2.setCursor(71, 47);
    u8g2.printf("%d.%d", int(Trip), int(Trip * 10) % 10);
    u8g2.drawXBMP(111, 41, 10, 6, KM);
    break;*/