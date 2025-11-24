#define clock_pin 7 // pin 11 sul chip [_SRCLK_] [SH_CP]
#define latch_pin 6 // pin 12 sul chip [RCLK]    [ST_CP]
#define data_pin  5 // pin 14 sul chip [_SER_]   [DS]
#define power_Pin 12
#define rosso A5
#define verde A4
#define blu A3
#define dot_blu A2 //FATTO
#define dot_red A0
#define dot_green A1 


#define interrupt_pin 2
#define buzzer_pin 3
//----------------------------------------------------------------------------------------->  


int freq_bassa = 500;
int freq_media = 1314;
int freq_alta = 3200;

boolean first_lap;

long tempo_tot  = 0;
long time_shif = 0;
int giri = 0;
int giro_precedente = 0;
int track = 6 ;
long tempo_migliore = 9999;
long giro_migliore = 0;
long tempo_giro = 0;
long tempo_max  = 0;

int D1;
int D2;
int D3;
int D4;


void setup() {
Serial.begin(9600);
first_lap = true;

 tone(buzzer_pin,freq_alta,1000);
//  pinMode(button_pin,INPUT_PULLUP);
  pinMode(power_Pin,OUTPUT);
  pinMode(interrupt_pin,INPUT_PULLUP);
  pinMode (clock_pin,OUTPUT);
  pinMode (latch_pin,OUTPUT);
  pinMode (data_pin,OUTPUT);
  pinMode (buzzer_pin,OUTPUT);
  pinMode (blu,OUTPUT);
  pinMode (verde,OUTPUT);
  pinMode (rosso,OUTPUT);
  pinMode (dot_blu,OUTPUT);
  pinMode (dot_green,OUTPUT);
  pinMode (dot_red,OUTPUT);
  digitalWrite(interrupt_pin,HIGH);
  digitalWrite(rosso,HIGH);
  digitalWrite(verde,HIGH);
  digitalWrite(blu,HIGH);
  millis();
digitalWrite(dot_green, HIGH);
digitalWrite(dot_red, HIGH);
digitalWrite(dot_blu, HIGH);

}

void loop() {

  delay(200);
  attachInterrupt(digitalPinToInterrupt(interrupt_pin), tempoGiro, FALLING );
  
  if(tempo_max > (tempo_tot+3000)){tempo_giro = tempo_max-tempo_tot; tempo_tot = tempo_tot+tempo_giro; giri++; if(first_lap ==  false ) {tone(buzzer_pin,freq_media,1000 );} delay(100); }
//  Serial.print("tempo_max = ");Serial.print(tempo_max);Serial.print(" :: ");Serial.print("giri = ");Serial.print(giri);Serial.print(" :: "); Serial.print("tempo_giro = ");Serial.print(tempo_giro);Serial.print(" tempo_tot ="); Serial.print(tempo_tot); Serial.print(" :: ");Serial.print(" tempo migliore = "); Serial.print(tempo_migliore); Serial.print(" :: ");Serial.print(" giro migliore = "); Serial.print(giro_migliore); Serial.println(" :: ");
//  Serial.println("");
  tempo_max = 0;

if(first_lap ==  true && tempo_giro != 0 ){tempo_giro = 0; first_lap = false;  }


  if(tempo_giro >= 10000){time_shif = tempo_giro/10;printTempo(time_shif);} 
  else if(tempo_giro < 10000){time_shif = tempo_giro; printTempo(time_shif/10);}


  
 //  Serial.print("time_shift = ");

 if(tempo_giro == giro_precedente){giro_precedente = tempo_giro; }
  if(giro_precedente != tempo_giro && tempo_giro != 0 ){giro_precedente = tempo_giro;  Serial.println(tempo_giro);} 
 
 //  Serial.println();
 if (tempo_giro < tempo_migliore && time_shif != 0){tempo_migliore = time_shif; giro_migliore = giri--; giri++; digitalWrite(verde,HIGH);digitalWrite(rosso,LOW); digitalWrite(dot_green, HIGH); digitalWrite(dot_blu, LOW); digitalWrite(dot_red, LOW);}
  else if(tempo_giro > tempo_migliore){digitalWrite(verde,LOW);digitalWrite(rosso,HIGH); digitalWrite(dot_green, LOW); digitalWrite(dot_blu, LOW); digitalWrite(dot_red, HIGH);}




}


void tempoGiro(){tempo_max = abs( millis()); delay(200); }




void printTempo(int time_shif){
int num_1 = time_shif/1000;
int num_2 = time_shif/100-(time_shif/1000)*10;
int num_3 = time_shif/10-(time_shif/100)*10;
int num_4 = time_shif/1-(time_shif/10)*10;
  
/*        
Serial.print("numero 1 = ");Serial.println(D1);
Serial.print("numero 2 = ");Serial.println(D2);
Serial.print("numero 3 = ");Serial.println(D3);
Serial.print("numero 4 = ");Serial.println(D4);
Serial.println(); */


  
  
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
if(num_2 == 1){D2 = 159; }  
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
