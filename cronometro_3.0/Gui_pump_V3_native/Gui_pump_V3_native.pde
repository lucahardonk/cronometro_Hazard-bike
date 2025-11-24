import processing.serial.*;
import controlP5.*;
import meter.*;
import ddf.minim.*;

Minim minim;
AudioPlayer player;
boolean Speak_Turn = true; 

ControlP5 cp5;
Serial arduino;

String textValue = "anonimus";
String[] best_man = loadStrings("/home/pumptrack/Scrivania/Gui_pump/Gui_pump_V3_native/King_Man");
String[] best_time = loadStrings("/home/pumptrack/Scrivania/Gui_pump/Gui_pump_V3_native/King_time");

//-------------------------------->
String tempo = null;
//---------------------------->
PrintWriter result_file;
PrintWriter New_best_man;
PrintWriter New_best_time;

//------------------------------->
PImage photo;
PImage graph_paper;
PImage ruota;
//------------------------------> variabili di calcolo
int flag = 0;
float Var_Tempo = 0;
int giri = 0;
int K_giri = 1;
int giro_migiolre = 0;
int current_lap = 0;
int current_lap2 = 0;
float tempo_totale = 0;
float tempo_migliore = 100000;
float tempo_medio = 0;
int track = 33; //misurare traiettoria
int distanza_percorsa = 0;
float velocita_media = 0;
float velocita_giro = 0.0000000;

float[] time_list = new float[999];

//-------------------------------> graph global varialbes
boolean Update = false;
boolean Sound = false;
boolean unpressed = true;
boolean play_later = false;
int change = 1;
int first_lable = 0;
int addindex = 0;
int ball_radious = 16;
//-------------------------> chech if nned loopsutp
Meter av, aa;
int iMax = 500;
PVector[] pts = new PVector[iMax];
int[] times = new int[iMax];
float[] tdiff = new float[iMax];
float[] dist = new float[iMax];
int[] avgVelocity = new int[iMax];
float dotsPerCM = 255;
int bx, by, bw, bh;
boolean reset = false;
int larghezza_finestre = 390;
PFont resetFont;

void setup(){
 size(displayWidth, displayHeight);
  textSize(40);
  printArray(Serial.list());
arduino = new Serial(this, Serial.list()[32], 9600);
arduino.bufferUntil('\n');

minim = new Minim(this);// audio library


println("width:" + width);
println("heifht:"+height);

//------> graph conditiom
for(int t = 0; t<=998; t++){
time_list[t] = 10000;
}

//-------------------->meter lib
av = new Meter(this, width-larghezza_finestre ,0);
  av.setMeterWidth(larghezza_finestre);
  av.setMaxInputSignal(50);
  av.setMinInputSignal(0);
  av.setShortTicsBetweenLongTics(0);
  av.setTitleFontSize(20);
  av.setTitle("velocità del giro  (km/h)");
  String[] scaleLabelsAV = {"0", "10", "20", "30", "40", "50"};
  av.setScaleLabels(scaleLabelsAV);
  av.setMaxScaleValue(50.0);
  av.setMinScaleValue(0.0);
  av.setDisplayMaximumValue(true);
  av.setDisplayMaximumNeedle(true);
 


//------------------------->
photo = loadImage("/home/pumptrack/Scrivania/Gui_pump/Gui_pump_V3_native/welcome_page.JPG");
graph_paper = loadImage("/home/pumptrack/Scrivania/Gui_pump/Gui_pump_V3_native/sfondo_graph3.jpg");
ruota = loadImage("/home/pumptrack/Scrivania/Gui_pump/Gui_pump_V3_native/wheel_giri.jpg");
  
//------------------------>

PFont font = createFont("arial",24);

  cp5 = new ControlP5(this);
  
  cp5.addTextfield("rider name")
     .setPosition(280,10)
     .setSize(200,40)
     .setFont(font)
     .setFocus(true)
     .setColor(color(255,255,255))
     ;
     
   cp5.addBang("submit")
    .setPosition(500,10)
    .setSize(80,40)
    .getCaptionLabel().align(ControlP5.CENTER, ControlP5.CENTER)
    ;    


}



void draw (){
background(23,78,90);
 loop();
check_buttons();

 if(arduino.available()>0){
tempo = arduino.readString();
Var_Tempo = float(tempo);
Var_Tempo = Var_Tempo/1000; // seconds
giri++;

print ("giro n: " + giri+" "); println( "tempo = "+ Var_Tempo);

// calcoli relativi ai dati ricevuti 


tempo_totale = tempo_totale + Var_Tempo;
tempo_medio = tempo_totale/giri;
velocita_giro = (track/Var_Tempo)*3.6; velocita_giro = (velocita_giro*100f)/100 ;
velocita_media = (track/tempo_medio)*3.6;
distanza_percorsa = track*giri;

time_list[giri] = Var_Tempo;

result_file.println(tempo);
result_file.flush();

if(Var_Tempo <= tempo_migliore){ tempo_migliore = Var_Tempo; giro_migiolre = giri;
 if(Speak_Turn == false){ player = minim.loadFile("/home/pumptrack/Scrivania/Gui_pump/Gui_pump_V3_native/source_wav/Tempo_migliore.wav"); player.play();}
 if(Speak_Turn == true){play_later = true;}
}
if(tempo_migliore <= float(best_time[0])){
New_best_man = createWriter("/home/pumptrack/Scrivania/Gui_pump/Gui_pump_V3_native/King_Man");
New_best_time = createWriter("/home/pumptrack/Scrivania/Gui_pump/Gui_pump_V3_native/King_time");

New_best_man.print(textValue); New_best_man.flush();New_best_man.close();
New_best_time.print(str(tempo_migliore)); New_best_time.flush();New_best_time.close();

best_man = loadStrings("/home/pumptrack/Scrivania/Gui_pump/Gui_pump_V3_native/King_Man");
best_time = loadStrings("/home/pumptrack/Scrivania/Gui_pump/Gui_pump_V3_native/King_time");
print("best man = ");println(best_man);


}



}
//----------------> try meter

av.updateMeter(int(velocita_giro));
 
 
 
if (flag == 0){
imageMode(CORNER);
photo.resize(width,height);
image(photo, 0,0);
if(Speak_Turn == true){
player = minim.loadFile("/home/pumptrack/Scrivania/Gui_pump/Gui_pump_V3_native/source_wav/Buongiorno_da_Stefy.wav"); player.play();Speak_Turn = false;}
info_button();
}

 
if (flag == 1){ 


//-----------------------------> conta giri
//----------------------> buttons 



//--------------------------------> graph
gira_ruota(0,0,giri);
drawGraph();
if (giri >= 19*change){  first_lable = 19*change; addindex = 19*change; change ++; Update = true; }else{Update = false;}

draw_ticks(0,550,first_lable,20,5,width+50,(height/2)+20);
update_graph(0,550,18,width+50,(height/2)+20,giri);

//------------------------------> update info
display_info(giro_migiolre,tempo_migliore,Var_Tempo,velocita_media,velocita_giro,distanza_percorsa);
//speak informations
if(Speak_Turn == false && giri == 5*K_giri){K_giri++; Speak_Turn = true; print("K_giri = ");println(K_giri);}
  speak();
if(play_later == true){play_later = false; player = minim.loadFile("/home/pumptrack/Scrivania/Gui_pump/Gui_pump_V3_native/source_wav/Tempo_migliore.wav"); player.play(); Speak_Turn = false;}



}

}



