// LCD5110_Scrolling_Text 
// Copyright (C)2015 Rinky-Dink Electronics, Henning Karlsen. All right reserved
// web: http://www.RinkyDinkElectronics.com/
//
// This program is a demo of how to use print().
//
// This program requires a Nokia 5110 LCD module.
//display di 84X48, visibile a pixel (x e y) -2
// It is assumed that the LCD module is connected to
// the following pins:
//      SCK  - Pin 12
//      MOSI - Pin 11
//      DC   - Pin 10
//      RST  - Pin 8
//      CS   - Pin 9
//
#include <LCD5110_Graph.h>

#define button_pin A0
#define interrupt_pin 2
#define buzzer_pin 3

#define clock_pin 13 // pin 11 sul chip [_SRCLK_] [SH_CP]
#define latch_pin 12 // pin 12 sul chip [RCLK]    [ST_CP]
#define data_pin  11 // pin 14 sul chip [_SER_]   [DS]
#define rosso A5
#define verde A4
#define blu   A3

LCD5110 myGLCD(12,11,10,8,9);

extern unsigned char SmallFont[];

int status = true;
int y_menu = 5;
int y_scroll = 0;
int x_scroll = 0;
int y_ref = 5;
int x_ref = 10;
int cerchi= 4;
int lettere = 23;
int contrasto_lcd = 45;
int scelta = 0;
int freq_bassa = 500;
int freq_media = 1000;
int freq_alta = 2000;
String string1  = "test";
String string2  = "giro veloce";
String string3  = "tempo10giri";
String string4  = "tempo20giri";
String string5  = "tempo30giri";
String string6  = "media30sec.";
String string7  = "media 1min.";
String string8  = "media2:30min";
String string9  = "media 5min.";
String string10 = "test 500mt";
String string11 = "test 1 km";
String string12 = "test 2 km";


void setup(){
Serial.begin(9600);

  pinMode(button_pin,INPUT_PULLUP);
  pinMode(clock_pin,OUTPUT);
  pinMode(latch_pin,OUTPUT);
  pinMode(data_pin,OUTPUT);
  pinMode(A3,OUTPUT);
  pinMode(A4,OUTPUT);
  pinMode(A5,OUTPUT);
  
  myGLCD.InitLCD(contrasto_lcd);
  myGLCD.setFont(SmallFont);
  myGLCD.invert(false);

  /*
   * myGLCD.clrScr();
   * myGLCD.drawBitmap(0, 0, arduino_logo, 84, 48);
   * myGLCD.update();
   * delay(2000);
   */
   myGLCD.clrScr();
   //myGLCD.drawRect(0,0,82,46); 
   myGLCD.drawLine(0,0,84,0);
   myGLCD.drawLine(0,0,0,46);
   myGLCD.update();
   delay(2000);
  
}

void loop(){
  Serial.println(analogRead(button_pin));
   myGLCD.clrScr();
   myGLCD.drawLine(0,0,84,0);
   myGLCD.drawLine(0,0,0,46);
   myGLCD.drawCircle(5, y_ref+y_scroll, 3);
   myGLCD.print(string1,x_ref,1+y_scroll);
   myGLCD.drawCircle(5, y_ref+8*1+y_scroll, 3);
   myGLCD.print(string2,x_ref,y_ref-4+8*1+y_scroll);
   myGLCD.drawCircle(5, y_ref+8*2+y_scroll, 3);
   myGLCD.print(string3,x_ref,y_ref-4+8*2+y_scroll);
   myGLCD.drawCircle(5, y_ref+8*3+y_scroll,3);
   myGLCD.print(string4,x_ref,y_ref-4+8*3+y_scroll);
   myGLCD.drawCircle(5, y_ref+8*4+y_scroll, 3);
   myGLCD.print(string5,x_ref,y_ref-4+8*4+y_scroll);
   myGLCD.drawCircle(5, y_ref+8*5+y_scroll, 3);
   myGLCD.print(string6,x_ref,y_ref-4+8*5+y_scroll);
   myGLCD.drawCircle(5, y_ref+8*6+y_scroll, 3);
   myGLCD.print(string7,x_ref,y_ref-4+8*6+y_scroll);
   myGLCD.drawCircle(5, y_ref+8*7+y_scroll, 3);
   myGLCD.print(string8,x_ref,y_ref-4+8*7+y_scroll);
   myGLCD.drawCircle(5, y_ref+8*8+y_scroll, 3);
   myGLCD.print(string9,x_ref,y_ref-4+8*8+y_scroll);
   myGLCD.drawCircle(5, y_ref+8*9+y_scroll, 3);
   myGLCD.print(string10,x_ref,y_ref-4+8*9+y_scroll);

 myGLCD.drawCircle(5, y_ref+8*10+y_scroll, 3);
   myGLCD.print(string11,x_ref,y_ref-4+8*10+y_scroll);
    myGLCD.drawCircle(5, y_ref+8*11+y_scroll, 3);
   myGLCD.print(string12,x_ref,y_ref-4+8*11+y_scroll);
   


   
   myGLCD.drawCircle(5, y_menu, 2);
  
  if (analogRead(button_pin) == 14){y_menu = y_menu + 8;scelta--;delay(10);}
  if (analogRead(button_pin) == 16 || analogRead(button_pin) == 15){y_menu = y_menu - 8;scelta++;delay(10);}
  for (y_menu; y_menu >= 45; y_menu = y_menu-8){y_scroll = y_scroll-8; }
  for (y_menu; y_menu <= 0; y_menu = y_menu+8){y_scroll = y_scroll+8;} 
   myGLCD.update();  
    delay(100);

  if (analogRead(button_pin) == 94 || analogRead(button_pin) == 17){ 
   switch(scelta){
    case -1:
     //----------------->
     break;
    case 0:
    Serial.println("eccomi -1");status=false;
      //-------->
      while (status==false){
      digitalWrite (latch_pin,LOW);
      shiftOut(data_pin,clock_pin,LSBFIRST,0b11111111);    // chip 4              
      shiftOut(data_pin,clock_pin,LSBFIRST,0b11111111);   // chip 3  
      shiftOut(data_pin,clock_pin,LSBFIRST,0b11111111);  // chip 2        
      shiftOut(data_pin,clock_pin,LSBFIRST,0b11111111); // chip 1  
      digitalWrite (latch_pin,HIGH);
      
delay(100);

      tone(buzzer_pin,freq_bassa,1000);
      tone(buzzer_pin,freq_media,1000);
      tone(buzzer_pin,freq_alta,1000);

      while (true){Serial.println("hey sono in un doppio loop"); delay(1000);Serial.print("conto il tempo in secondi: "); Serial.println(millis());break;}
       if (analogRead(button_pin) == 22){Serial.println("io esco"); status=true; }
      }
      

      //break;

    case -2:
      //-------->
      break;

    case -3:
    Serial.println("eccomi -3");
      //-------->
      break;

    case -4:
      //-------->
      break;

    case -5:
      //-------->
      break;

    case -6:
      //-------->
      break;

    case -7:
      //-------->
      break;

    case -8:
      //-------->
      break;

    case -9:
    Serial.println("eccomi -9");
      //-------->
      break;

   case -10:
      //-------->
      break;

    case -11:
      //-------->
      break;

    case -12:
      //-------->
      break;
    
    
    
   }
    
    
    
    } 
  }
