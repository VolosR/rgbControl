#include <Arduino_GFX_Library.h>
#include <TFT_eSPI.h>
#include "ssFont.h"
#include "sFont.h"
#include "mFont.h"
#include "bsp_cst816.h"
#include <Adafruit_NeoPixel.h>

#define LED_PIN    9
#define LED_COUNT  60

Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);

TFT_eSPI tft = TFT_eSPI();
TFT_eSprite sprite = TFT_eSprite(&tft);
TFT_eSprite spriteSeg = TFT_eSprite(&tft);
TFT_eSprite spriteCol = TFT_eSprite(&tft);


#define EXAMPLE_PIN_NUM_LCD_SCLK 39
#define EXAMPLE_PIN_NUM_LCD_MOSI 38
#define EXAMPLE_PIN_NUM_LCD_MISO 40
#define EXAMPLE_PIN_NUM_LCD_DC 42
#define EXAMPLE_PIN_NUM_LCD_RST -1
#define EXAMPLE_PIN_NUM_LCD_CS 45
#define EXAMPLE_PIN_NUM_LCD_BL 1
#define EXAMPLE_PIN_NUM_TP_SDA 48
#define EXAMPLE_PIN_NUM_TP_SCL 47

#define EXAMPLE_LCD_ROTATION 1
#define EXAMPLE_LCD_H_RES 240
#define EXAMPLE_LCD_V_RES 320



/* More data bus class: https://github.com/moononournation/Arduino_GFX/wiki/Data-Bus-Class */
Arduino_DataBus *bus = new Arduino_ESP32SPI(
  EXAMPLE_PIN_NUM_LCD_DC /* DC */, EXAMPLE_PIN_NUM_LCD_CS /* CS */,
  EXAMPLE_PIN_NUM_LCD_SCLK /* SCK */, EXAMPLE_PIN_NUM_LCD_MOSI /* MOSI */, EXAMPLE_PIN_NUM_LCD_MISO /* MISO */);

/* More display class: https://github.com/moononournation/Arduino_GFX/wiki/Display-Class */
Arduino_GFX *gfx = new Arduino_ST7789(
  bus, EXAMPLE_PIN_NUM_LCD_RST /* RST */, EXAMPLE_LCD_ROTATION /* rotation */, true /* IPS */,
  EXAMPLE_LCD_H_RES /* width */, EXAMPLE_LCD_V_RES /* height */);

/*******************************************************************************
 * End of Arduino_GFX setting
 ******************************************************************************/


 //COLORS
unsigned short c1=0x669F;
unsigned short c2=0x347A;
unsigned short red=0x9001;
unsigned short needle_col=TFT_ORANGE;
unsigned short bck=TFT_BLACK;
unsigned short grays[13];
unsigned short clss[3]={TFT_RED,TFT_GREEN,TFT_BLUE};

int data=12;
String sta;


double rad=0.01745;
float xpos[3][21];
float ypos[3][21];
float xpos2[3][21];
float ypos2[3][21];
float tx[3][21];
float ty[3][21];

float nx[3][101];
float ny[3][101];

int sx[3]={62,160,258};
int sy[3]={62,122,62};
int r[3]={38,22,38};

int digits[2][3]={{20,0,70},{70,6,36}};
int chosen,vol,deb,deb2=0;
bool found=0;
bool chosenColor=0;

int mode=0; 
String modesS[6]={"ALL OFF","ALL ON","BLINK","BLINK2","RUN","RANDOM"};
int speed=3;
int segments=3;
unsigned long timeBuff=0;
int period[7]={2000,1000,750,500,300,100,20};
int counter=0;
bool flipflop=0;

void setup(void)
{
  Serial.begin(115200);
  // Serial.setDebugOutput(true);
  // while(!Serial);
  Serial.println("Arduino_GFX Hello World example");

#ifdef GFX_EXTRA_PRE_INIT
  GFX_EXTRA_PRE_INIT();
#endif

  // Init Display
  if (!gfx->begin())
  {
    Serial.println("gfx->begin() failed!");
  }
  gfx->fillScreen(BLACK);

#ifdef EXAMPLE_PIN_NUM_LCD_BL
  pinMode(EXAMPLE_PIN_NUM_LCD_BL, OUTPUT);
  digitalWrite(EXAMPLE_PIN_NUM_LCD_BL, HIGH);
#endif

  gfx->setCursor(4, 10);
  gfx->setTextColor(0x39C7);
  gfx->setTextSize(2);
  gfx->println("RGB CONTROL");
  gfx->setCursor(12, 208);
  gfx->println("DOWN");
  gfx->setTextSize(0);
  gfx->setCursor(4, 227);
  gfx->println("STRIP NEEDS TO BE CONNECTED DIRECTLY TO THE BATTERY.");
  delay(50); // 5 seconds
  sprite.createSprite(320, 170);
  spriteSeg.createSprite(82, 5);
  sprite.createSprite(320, 170);
  spriteCol.createSprite(120, 30);

  Wire.begin(EXAMPLE_PIN_NUM_TP_SDA, EXAMPLE_PIN_NUM_TP_SCL);
  bsp_touch_init(&Wire, gfx->getRotation(), gfx->width(), gfx->height());

  int st;
     for(int j=0;j<3;j++){
     st=270;
      for(int i=0;i<20;i++)
    {
       xpos[j][i]=(r[j]*cos(rad*(st)))+sx[j];
       ypos[j][i]=(r[j]*sin(rad*(st)))+sy[j];
       xpos2[j][i]=((r[j]-5)*cos(rad*(st)))+sx[j];
       ypos2[j][i]=((r[j]-5)*sin(rad*(st)))+sy[j];
       tx[j][i]=((r[j]+12)*cos(rad*(st)))+sx[j];
       ty[j][i]=((r[j]+12)*sin(rad*(st)))+sy[j];
      
       st=st+18;
       if(st>=360) st=0;
    }}

    float st2;
     for(int j=0;j<3;j++){
     st2=270;
      for(int i=0;i<100;i++)
    {
  
       nx[j][i]=((r[j]-10)*cos(rad*(st2)))+sx[j];
       ny[j][i]=((r[j]-10)*sin(rad*(st2)))+sy[j];
       st2=st2+3.6;
       if(st2>=360) st2=st2-360;
    }}

     int co=220;
     for(int i=0;i<13;i++)
     {grays[i]=tft.color565(co, co, co);
     co=co-20;}

  analogWrite(EXAMPLE_PIN_NUM_LCD_BL,100);

  strip.begin();
  strip.show();            // ugasi sve
  strip.setBrightness(80); // 0–255

  draw();
  drawCol();
}

void drawCol()
{
   spriteCol.fillSprite(TFT_BLACK); 
   spriteCol.loadFont(ssFont);
   spriteCol.setTextColor(grays[5],TFT_BLACK);
  
   spriteCol.drawString("COLOR1",0,10);
   spriteCol.drawString("COLOR2",60,10);

   spriteCol.fillRect(0+(chosenColor*60),24,50,2,grays[6]);
  

   //spriteCol.fillRect(60,6,90,18,tft.color565(digits[0][0], digits[0][1], digits[0][2]););


    uint16_t *buf2 = (uint16_t*)spriteCol.getPointer();  
    int n = 120 * 30;                     // širina * visina tvog spritea
    for (int i = 0; i < n; i++) {
      uint16_t p = buf2[i];
      buf2[i] = (p << 8) | (p >> 8);        // swap bajtova (RGB565 ↔ BGR565)
    }
  
   gfx->draw16bitRGBBitmap(200, 0, buf2, 120, 30);

}

void drawSeg()
{
    spriteSeg.fillSprite(TFT_BLACK); 
    for(int i=0;i<10;i++)
    if(i<segments)
    spriteSeg.fillRect(0+(i*8),0,5,5,TFT_ORANGE); 
    else
    spriteSeg.fillRect(0+(i*8),0,5,5,grays[8]); 

    uint16_t *buf2 = (uint16_t*)spriteSeg.getPointer();  
    int n = 82 * 5;                     // širina * visina tvog spritea
    for (int i = 0; i < n; i++) {
      uint16_t p = buf2[i];
      buf2[i] = (p << 8) | (p >> 8);        // swap bajtova (RGB565 ↔ BGR565)
    }
  
   gfx->draw16bitRGBBitmap(236, 206, buf2, 82, 5);

}

void draw()
  {
    sprite.fillSprite(TFT_BLACK); 
    sprite.setTextDatum(4);

    //sprite.drawLine(0,169,320,169,WHITE);
    sprite.loadFont(ssFont);
    sprite.drawRect(133,24,60,14,grays[5]); 

    sprite.fillCircle(10,10,6,tft.color565(digits[chosenColor][0]*2, digits[chosenColor][1]*2, digits[chosenColor][2]*2));

    for(int i=0;i<speed;i++)
    sprite.fillRect(137+(i*9),27,7,7,0x122E); 


   
    sprite.setTextColor(grays[0],0x020E);
    for(int i=0;i<3;i++){
    
    sprite.fillRect(133+(i*20),64,16,6,clss[i]);  
    sprite.drawString(String(digits[chosenColor][i]),140+(i*20),54);
    }
   

      sprite.setTextColor(grays[1],grays[9]);
      for(int j=0;j<3;j++){
        
        if(chosen==j)
        sprite.fillSmoothCircle(sx[j],sy[j], r[j]+23,c2,bck);
        else
        sprite.fillCircle(sx[j],sy[j], r[j]+23,grays[8]);
        sprite.fillCircle(sx[j],sy[j], r[j]+21,grays[11]);
      for(int i=0;i<20;i++){ 
      if(i%2==0)  
      {sprite.drawWedgeLine(xpos[j][i],ypos[j][i],xpos2[j][i],ypos2[j][i],1,1,c2,grays[9]);
      sprite.drawString(String(i/2),tx[j][i],ty[j][i]);
      }
      else
      {sprite.fillCircle(xpos[j][i],ypos[j][i], 1, c1);}
      sprite.drawWedgeLine(sx[j],sy[j],nx[j][digits[chosenColor][j]],ny[j][digits[chosenColor][j]],6,1,needle_col,grays[9]);
      
      }
      sprite.fillCircle(sx[j],sy[j], 3,TFT_BLACK);
      }
     
      sprite.unloadFont();
      sprite.loadFont(sFont);
      sprite.fillRect(4,130,60,17,red);
      sprite.setTextColor(grays[1],red);
      sprite.drawString("PRESS",34,141);

      sprite.fillRect(4,149,60,18,grays[1]);
      sprite.setTextColor(TFT_BLACK,grays[1]);
      sprite.drawString("UP",34,160);

      if(chosen==3)
      sprite.setTextColor(c1,TFT_BLACK);
      else
      sprite.setTextColor(grays[1],TFT_BLACK);
      sprite.drawString("MODE >>>>",276,140);
     
      sprite.setTextColor(grays[2],TFT_BLACK);
      sprite.drawString("..SPEED..",160,10);
      sprite.unloadFont();

      sprite.setTextColor(grays[6],grays[11]);
      sprite.drawString("RED",sx[0],sy[0]-18);
      sprite.drawString("BLUE",sx[2],sy[2]-18);
      sprite.setTextDatum(0);
      sprite.setTextColor(grays[6],TFT_BLACK);
      sprite.drawString(sta,160,68);
      sprite.drawString(modesS[mode],238,148,2);

      sprite.setTextColor(TFT_DARKGREEN,TFT_BLACK);
      sprite.drawString(String(vol)+" mV",72,148);
      sprite.setTextColor(grays[7],TFT_BLACK);
      sprite.drawString("VOLOS",72,160);

      sprite.drawRect(72,130,26,14,grays[5]);
      sprite.fillRect(98,134,3,6,grays[5]);
      sprite.fillRect(76,134,18,6,TFT_DARKGREEN);
    
    uint16_t *buf = (uint16_t*)sprite.getPointer();
  
  
    int n = 320 * 170;                     // širina * visina tvog spritea
    for (int i = 0; i < n; i++) {
      uint16_t p = buf[i];
      buf[i] = (p << 8) | (p >> 8);        // swap bajtova (RGB565 ↔ BGR565)
    }
  
   gfx->draw16bitRGBBitmap(0, 35, buf, 320, 170);
  }

void loop()
{




  uint16_t touchpad_x;
  uint16_t touchpad_y;
  int ty;
  bsp_touch_read();
  
  found=0;

  if (bsp_touch_get_coordinates(&touchpad_x, &touchpad_y)) {
    ty=touchpad_y;
    touchpad_y=touchpad_y-35;
    for(int i=0;i<3;i++)
    {
      if(touchpad_x>sx[i]-r[i]  && touchpad_x<sx[i]+r[i] && touchpad_y>sy[i]-r[i] && touchpad_y<sy[i]+r[i] )
      {
      chosen=i;
      found=1;
      }
     }
    if(touchpad_x>230 && touchpad_x<320 && touchpad_y>130 && touchpad_y<172)
    {
       found=1;
      if(deb==0){
      deb=1;
      mode++;
      if(mode>5)
      mode=0;
      }
    }

      if(touchpad_x>133 && touchpad_x<193 && touchpad_y>0 && touchpad_y<50 )
    {
      found=1;
      if(deb==0){
      deb=1;
      speed++;
      if(speed>6)
      speed=0;
      }
    }

       if(touchpad_x>160 && touchpad_x<320 && ty>0 && ty<35 )
    {
      found=1;
      if(deb==0){
      deb=1;
     chosenColor=!chosenColor;
     drawCol();
     draw();
      }
    }

    if(touchpad_x>2 && touchpad_x<60 && touchpad_y>130 && touchpad_y<175)
      {
        digits[chosenColor][chosen]=digits[chosenColor][chosen]+2;
        if(digits[chosenColor][chosen]>98) digits[chosenColor][chosen]=0;
      }

       if(touchpad_x>2 && touchpad_x<60 && touchpad_y>175 && touchpad_y<240)
      {
        digits[chosenColor][chosen]=digits[chosenColor][chosen]-2;
        if(digits[chosenColor][chosen]<0) digits[chosenColor][chosen]=98;
      }
   

  draw();
  Serial.println(touchpad_y);
  }else deb=0;




if(millis()>timeBuff+period[speed])
{
segments++; if(segments>10) segments=0;
timeBuff=millis();
drawSeg();



if(mode==0)
{
  strip.clear();
  strip.show();
}

if(mode==1)
{
  for(int i=0;i<60;i++)
  strip.setPixelColor(i, strip.Color(digits[i%2][0], digits[i%2][1], digits[i%2][2]));
  strip.show();
}

if(mode==2)
{
  flipflop=!flipflop;
  if(flipflop)
  for(int i=0;i<60;i++)
  strip.setPixelColor(i, strip.Color(digits[i%2][0], digits[i%2][1], digits[i%2][2]));
  else
  strip.clear();
  strip.show();
}

if(mode==4){
    strip.clear(); // ugasi sve
    counter++; if(counter==60)counter=0;
    strip.setPixelColor(counter, strip.Color(digits[counter%2][0], digits[counter%2][1], digits[counter%2][2])); // red, green blue
    strip.show();
}

if(mode==3)
{
  flipflop=!flipflop;
  strip.clear();
  for(int i=flipflop;i<60;i=i+2)
  strip.setPixelColor(i, strip.Color(digits[i%2][0], digits[i%2][1], digits[i%2][2])); 
  strip.show();
}

if(mode==5)
{
  flipflop=!flipflop;
  strip.clear();
  for(int i=flipflop;i<60;i=i+2)
  strip.setPixelColor(i, strip.Color(random(10,100), random(10,100), random(10,100))); 
  strip.show();
}
}


}

