/*
 * nuovo cronometro per pump track Alex, versione 2.0 del 30/04/19
 * aggiunti 2 buzzer con resistenzza di 15 ohm al pin 10.
 * cambiato display con un nokia 5110 lcd collegato obbligatoriamente dal pin 8 al 12.
 * cambiato il cronomteraggio via ultrasuoni a fascio infrarosso, collegato tramite usb (12v) all'interupt 2 di arduino con resistenza di pulldown.
 * aggiunti bit shifter e 64 relay per strisce led rgb controllati dai pin 4-5-6.
 * aggiunto tastierino di 11 pulsanti per diversi prgrammi di allenamento su un pin analogico.
 * ancora 4 pin disponibili --> usati per controllare led di feedback ma rimovibili per estensioni del progetto. (pin 13-7-A0-A1)
 * 
 */

#include <LCD5110_Graph.h>
//-----------------------------------------------------------------------------------------> librerie usate
#define clock_pin 7 // pin 11 sul chip [_SRCLK_] [SH_CP]
#define latch_pin 6 // pin 12 sul chip [RCLK]    [ST_CP]
#define data_pin  5 // pin 14 sul chip [_SER_]   [DS]

#define rosso A5
#define verde A4
#define blu A3

#define button_pin A0
#define interrupt_pin 2
#define buzzer_pin 3
//----------------------------------------------------------------------------------------->  

LCD5110 myGLCD(12,11,10,8,9);
extern unsigned char SmallFont[];

//----------------------------------------------------------------------------------------->  variablili lcd
int status = true;
int y_menu = 5;
int y_scroll = 0;
int x_scroll = 0;
int y_ref = 5;
int x_ref = 10;
int cerchi= 4;
int lettere = 23;
int contrasto_lcd = 45;

int stato = false;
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

//----------------------------------------------------------------------------------------->  variabili funzionalità codice

int tempo = 7419;

int D1;
int D2;
int D3;
int D4;


void setup() {
  Serial.begin(9600);
  myGLCD.InitLCD();
  myGLCD.setFont(SmallFont);

  
  pinMode(button_pin,INPUT_PULLUP);
  pinMode(interrupt_pin,INPUT_PULLUP);
  pinMode (clock_pin,OUTPUT);
  pinMode (latch_pin,OUTPUT);
  pinMode (data_pin,OUTPUT);
  pinMode (buzzer_pin,OUTPUT);
  pinMode (blu,OUTPUT);
  pinMode (verde,OUTPUT);
  pinMode (rosso,OUTPUT);
  digitalWrite(rosso,LOW);
  digitalWrite(verde,LOW);
  digitalWrite(blu,LOW);
  tempo = millis();


// manca rappresentazione vettoriale artebici su lcd.
 // attachInterrupt(digitalPinToInterrupt(interrupt_pin), calcolo(), CHANGE);
}

void loop() {

  Serial.println(analogRead(button_pin)); // valori bottoni feedback (one loose);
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
   
   myGLCD.drawCircle(5, y_menu, 2); // pallino selezione tendina lcd

//-----------------------------------------------------------------------------------------> presentazione lcd  
  if (analogRead(button_pin) == 16){y_menu = y_menu + 8;scelta--;delay(10);}
  if (analogRead(button_pin) == 17 || analogRead(button_pin) == 15){y_menu = y_menu - 8;scelta++;delay(10);}
  for (y_menu; y_menu >= 45; y_menu = y_menu-8){y_scroll = y_scroll-8; }
  for (y_menu; y_menu <= 0; y_menu = y_menu+8){y_scroll = y_scroll+8;} 
   myGLCD.update();  
    delay(100);

if (analogRead(button_pin) == 96 || analogRead(button_pin) == 19){ 
   switch(scelta){
    
    case 0:
    Serial.println("eccomi 0");status=false;
      //-------->
      while (status==false){
      
      digitalWrite(rosso,HIGH);
      tempo = 1000;
      printTempo(tempo);
      delay(1000);
      digitalWrite(verde,HIGH);
      tempo = 2300;
      printTempo(tempo);
      delay(1000);
      digitalWrite(blu,HIGH);
      tempo = 3400;
      printTempo(tempo);
      delay(1000);

      tone(buzzer_pin,freq_bassa,1000);
      delay(1000);
      tone(buzzer_pin,freq_media,1000);
      delay(1000);
      tone(buzzer_pin,freq_alta,1000);
      delay(1000);*/
     tempo = tempo+43; 
     // while (true){Serial.println("hey sono in un doppio loop"); delay(1000);Serial.print("conto il tempo in secondi: "); Serial.println(millis());break;}
       if (analogRead(button_pin) == 23 || analogRead(button_pin) == 24){Serial.println("io esco"); status=true; }



      void printTempo(int tempo){
int num_1 = tempo/1000;
int num_2 = tempo/100-(tempo/1000)*10;
int num_3 = tempo/10-(tempo/100)*10;
int num_4 = tempo/1-(tempo/10)*10;
  
        
Serial.print("numero 1 = ");Serial.println(D1);
Serial.print("numero 2 = ");Serial.println(D2);
Serial.print("numero 3 = ");Serial.println(D3);
Serial.print("numero 4 = ");Serial.println(D4);
Serial.println(); 


  
  
if(num_1 == 0){D1 = 2; }  
if(num_1 == 1){D1 = 159; }  
if(num_1 == 2){D1 = 37; }  
if(num_1 == 3){D1 = 13; }  
if(num_1 == 4){D1 = 153; }  
if(num_1 == 5){D1 = 73; }  
if(num_1 == 6){D1 = 65; }  
if(num_1 == 7){D1 = 31; }  
if(num_1 == 8){D1 = 1; }  
if(num_1 == 9){D1 = 25; }  

if(num_2 == 0){D2 = 2; }  
if(num_2 == 1){D2= 159; }  
if(num_2 == 2){D2 = 37; }  
if(num_2 == 3){D2 = 13; }  
if(num_2 == 4){D2 = 153; }  
if(num_2 == 5){D2 = 73; }  
if(num_2 == 6){D2 = 65; }  
if(num_2 == 7){D2 = 31; }  
if(num_2 == 8){D2 = 1; }  
if(num_2 == 9){D2 = 25; }  

if(num_3 == 0){D3 = 2; }  
if(num_3 == 1){D3 = 159; }  
if(num_3 == 2){D3 = 37; }  
if(num_3 == 3){D3 = 13; }  
if(num_3 == 4){D3 = 153; }  
if(num_3 == 5){D3 = 73; }  
if(num_3 == 6){D3 = 65;}  
if(num_3 == 7){D3 = 31; }  
if(num_3 == 8){D3 = 1; }  
if(num_3 == 9){D3 = 25; }  

if(num_4 == 0){D4 = 2; }  
if(num_4 == 1){D4 = 159;}  
if(num_4 == 2){D4 = 37;}  
if(num_4 == 3){D4 = 13;}  
if(num_4 == 4){D4 = 153;}  
if(num_4 == 5){D4 = 73;}  
if(num_4 == 6){D4 = 65;}  
if(num_4 == 7){D4 = 31;}  
if(num_4 == 8){D4 = 1; }  
if(num_4 == 9){D4 = 25;}  
  
  
  
   digitalWrite (latch_pin,LOW);
   shiftOut(data_pin,clock_pin,LSBFIRST,D1);    //chip4       
   shiftOut(data_pin,clock_pin,LSBFIRST,D2);   // chip 3  
   shiftOut(data_pin,clock_pin,LSBFIRST,D3);  // chip 2        
   shiftOut(data_pin,clock_pin,LSBFIRST,D4); // chip 1  
   digitalWrite (latch_pin,HIGH);
  
  
  }
      }
      break;

      
    case -1:
    
     break;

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






//----------------------------------------------------------------------------------------->  funzioni




void printTempo(int tempo){
int num_1 = tempo/1000;
int num_2 = tempo/100-(tempo/1000)*10;
int num_3 = tempo/10-(tempo/100)*10;
int num_4 = tempo/1-(tempo/10)*10;
  
        
Serial.print("numero 1 = ");Serial.println(D1);
Serial.print("numero 2 = ");Serial.println(D2);
Serial.print("numero 3 = ");Serial.println(D3);
Serial.print("numero 4 = ");Serial.println(D4);
Serial.println(); 


  
  
if(num_1 == 0){D1 = 2; }  
if(num_1 == 1){D1 = 159; }  
if(num_1 == 2){D1 = 37; }  
if(num_1 == 3){D1 = 13; }  
if(num_1 == 4){D1 = 153; }  
if(num_1 == 5){D1 = 73; }  
if(num_1 == 6){D1 = 65; }  
if(num_1 == 7){D1 = 31; }  
if(num_1 == 8){D1 = 1; }  
if(num_1 == 9){D1 = 25; }  

if(num_2 == 0){D2 = 2; }  
if(num_2 == 1){D2= 159; }  
if(num_2 == 2){D2 = 37; }  
if(num_2 == 3){D2 = 13; }  
if(num_2 == 4){D2 = 153; }  
if(num_2 == 5){D2 = 73; }  
if(num_2 == 6){D2 = 65; }  
if(num_2 == 7){D2 = 31; }  
if(num_2 == 8){D2 = 1; }  
if(num_2 == 9){D2 = 25; }  

if(num_3 == 0){D3 = 2; }  
if(num_3 == 1){D3 = 159; }  
if(num_3 == 2){D3 = 37; }  
if(num_3 == 3){D3 = 13; }  
if(num_3 == 4){D3 = 153; }  
if(num_3 == 5){D3 = 73; }  
if(num_3 == 6){D3 = 65;}  
if(num_3 == 7){D3 = 31; }  
if(num_3 == 8){D3 = 1; }  
if(num_3 == 9){D3 = 25; }  

if(num_4 == 0){D4 = 2; }  
if(num_4 == 1){D4 = 159;}  
if(num_4 == 2){D4 = 37;}  
if(num_4 == 3){D4 = 13;}  
if(num_4 == 4){D4 = 153;}  
if(num_4 == 5){D4 = 73;}  
if(num_4 == 6){D4 = 65;}  
if(num_4 == 7){D4 = 31;}  
if(num_4 == 8){D4 = 1; }  
if(num_4 == 9){D4 = 25;}  
  
  
  
   digitalWrite (latch_pin,LOW);
   shiftOut(data_pin,clock_pin,LSBFIRST,D1);    //chip4       
   shiftOut(data_pin,clock_pin,LSBFIRST,D2);   // chip 3  
   shiftOut(data_pin,clock_pin,LSBFIRST,D3);  // chip 2        
   shiftOut(data_pin,clock_pin,LSBFIRST,D4); // chip 1  
   digitalWrite (latch_pin,HIGH);
  
  
  }
























  
}
