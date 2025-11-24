#define clock_pin 7 // pin 11 su chip [_SRCLK_] [SH_CP]
#define latch_pin 6 // pin 12 su chip [RCLK] [ST_CP]
#define data_pin  5 // pin 14 su chip [_SER_] [DS]
// da ricordare che questi pin sono universali.

#define verde A5
#define blu  A4
#define rosso A3 

int tempo = 7419;

int D1;
int D2;
int D3;
int D4;


//int tempo;


void setup() {
  Serial.begin(9600);
pinMode (clock_pin,OUTPUT);
pinMode (latch_pin,OUTPUT);
pinMode (data_pin,OUTPUT);
pinMode (A5,OUTPUT);
pinMode (A4,OUTPUT);
pinMode (A3,OUTPUT);
digitalWrite(A5,LOW);
digitalWrite(A4,LOW);
digitalWrite(A3,LOW);
delay(1000);
digitalWrite(blu ,HIGH);
digitalWrite(rosso ,HIGH);
digitalWrite(verde ,HIGH);
  


}

void loop(){
  printTempo(tempo);
  delay(1000);


  
   
  
}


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
