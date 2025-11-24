/*sketch sviluppato da Luca Hardonk 
con la collaborazione di Federico Colnaghi
per Hazard_Bike*/

// in futuro integrare il cronometro con insegna led 7_SEG. e aggiungere buzzer per debug acustico.
//aggungere schermino e matrix 10 pulsanti 

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <NewPing.h>


#define BUTTON_PIN 8
#define TRIGGER_PIN  7  
#define ECHO_PIN     6  
#define MAX_DISTANCE 200 
#define clock_pin 4 // pin 11 sul chip [_SRCLK_] [SH_CP]
#define latch_pin 3 // pin 12 sul chip [RCLK]    [ST_CP]
#define data_pin  2 // pin 14 sul chip [_SER_]   [DS]

NewPing sonar(TRIGGER_PIN, ECHO_PIN, MAX_DISTANCE);

LiquidCrystal_I2C lcd(0x27 , 2, 1, 0, 4, 5, 6, 7, 3, POSITIVE);
//-----------------------------------------------------------> ogetti

int Status;
int True;
int tempo;
int k=1500;
int track=42;
float best;
float girotot;  
float giromin;
int numgiro;
float numero = 00.00;
int num_D1 = numero/10;
int num_D2 = numero - (num_D1*10);
int num_D3 = numero*10 - (num_D1*10 + num_D2 )*10;
int num_D4 = numero*100 - (num_D1*1000 + num_D2*100 + num_D3*10);
int D1;
int D2;
int D3;
int D4;
//------------------------------------------------------------> costanti 

float giro_a;
float giro_b;


//------------------------------------------------------------> giri

void setup() {
  Serial.begin(9600);
  lcd.begin(20, 4);
  lcd.clear(); 
  lcd.setCursor(0,0);
  lcd.print("CIAO SONO ARDUINO (;");
  lcd.setCursor(0,2);
  lcd.print("sono un cronmetro a:");
  lcd.setCursor(5,3);
  lcd.print("ULTRASUONI");
  Status=1;
  numgiro=0;
  giromin=100000;
  girotot=0;
  True=0;
  tempo=0;
  pinMode(BUTTON_PIN,INPUT);
  pinMode (clock_pin,OUTPUT);
  pinMode (latch_pin,OUTPUT);
  pinMode (data_pin,OUTPUT);
  pinMode (A3,OUTPUT);
  pinMode (A4,OUTPUT);
  pinMode (A5,OUTPUT);
  digitalWrite(A5,LOW);
  digitalWrite(A4,LOW);
  digitalWrite(A3,LOW);
  delay(100);
  digitalWrite(A5,HIGH);
  millis();       
/*

// poi nel loop  
 D1 = compilazione_D1 (num_D1);
 D2 = compilazione_D2 (num_D2);
 D3 = compilazione_D3 (num_D3);
 D4 = compilazione_D4 (num_D4);
 
 Serial.print("ascii D1: ");
 Serial.println(D1);
 Serial.print("ascii D2: ");
 Serial.println(D2);
 Serial.print("ascii D3: ");
 Serial.println(D3);
 Serial.print("ascii D4: ");
 Serial.println(D4);
 
 


      digitalWrite (latch_pin,LOW);
      shiftOut(data_pin,clock_pin,LSBFIRST,D4);    // chip 4              
      shiftOut(data_pin,clock_pin,LSBFIRST,D3);   // chip 3  
      shiftOut(data_pin,clock_pin,LSBFIRST,D2);  // chip 2        
      shiftOut(data_pin,clock_pin,LSBFIRST,D1); // chip 1  
      digitalWrite (latch_pin,HIGH);


*/





           
}


void loop() {
/*
delay (30);   
if(sonar.ping_cm()>5 && sonar.ping_cm()< 200 ){delay(k);True++;}       
                                                       
   
//-------------------------------------------------------------------------------------------> matematica di base
 if (True >= 1){
   if(Status==True){giro_a=max(4000,millis()-girotot+k);Serial.print(Status);Serial.print("° giro = ");Serial.print(giro_a/1000);Serial.println(" secondi");Status++;girotot=(girotot+giro_a);} // variabile girotot mglio somma o sottrazione ?
    if(giro_a<giromin){giromin=giro_a; numgiro=Status-1;}} //controllare se Status -1 da effettivamente numero di giro giusto

  

//------------------------------------------------------------->pulsante per dati
 
 if(digitalRead(BUTTON_PIN)==HIGH){Serial.println("elaboro...");delay(300);
                                                                  best=giromin/1000;
    
//-------------------------------------------------------------> best lap

  lcd.clear();
  lcd.setCursor(0,0);lcd.print("totale giri = "); lcd.setCursor(14,0);lcd.print(max(0,True));delay(40);
  lcd.setCursor(0,1);lcd.print("giro migliore = ");lcd.setCursor(16,1);lcd.print(numgiro);delay(30);
  lcd.setCursor(0,2);lcd.print("tempo migliore");lcd.setCursor(15,2);lcd.print(best);lcd.setCursor(19,2);lcd.print("s");
  lcd.setCursor(0,3);lcd.print("vel. media");lcd.setCursor(11,3);lcd.print((track/best)*3.6);lcd.setCursor(16,3);lcd.print("km/h");
  
//--------------------------------------------------------------> oppure su seriale per Federico

 
Serial.print("totale giri = ");Serial.println(max(0,True));delay(40);
 Serial.print("giro migliore = ");Serial.println(numgiro);
 Serial.print("tempo migliore "); Serial.print(best);Serial.println(" sec.");delay(40);
 Serial.print("vel.media = ");Serial.print(track/best);Serial.println(" m/s");
 Serial.print("oppure = ");Serial.print((track/best)*3.6);Serial.println("km/h");


//---------------------------------------------------------------> elaborazione bit shiefter

 */
numero = 00.00;
num_D1 = numero/10;
num_D2 = numero - (num_D1*10);
num_D3 = numero*10 - (num_D1*10 + num_D2 )*10;
num_D4 = numero*100 - (num_D1*1000 + num_D2*100 + num_D3*10);

 
 compilazione_D1 (num_D1);
 compilazione_D2 (num_D2);
  compilazione_D3 (num_D3);
 compilazione_D4 (num_D4);

 Serial.print("num_D1: ");
 Serial.println(num_D1);
 Serial.print("num_D2: ");
 Serial.println(num_D2);
 Serial.print("num_D3: ");
 Serial.println(num_D3);
 Serial.print("num_D4: ");
 Serial.println(num_D4);
 
 Serial.print("ascii D1: ");
 Serial.println(D1);
 Serial.print("ascii D2: ");
 Serial.println(D2);
 Serial.print("ascii D3: ");
 Serial.println(D3);
 Serial.print("ascii D4: ");
 Serial.println(D4);
 
 
      digitalWrite (latch_pin,LOW);
      shiftOut(data_pin,clock_pin,LSBFIRST,D4);    // chip 4              
      shiftOut(data_pin,clock_pin,LSBFIRST,D3);   // chip 3  
      shiftOut(data_pin,clock_pin,LSBFIRST,D2);  // chip 2        
      shiftOut(data_pin,clock_pin,LSBFIRST,D1); // chip 1  
      digitalWrite (latch_pin,HIGH);
  
 }   

  }


   


