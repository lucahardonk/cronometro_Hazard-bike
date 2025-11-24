void loopSetup(){
String textValue = "";
//-------------------------------->
String tempo = null;
//---------------------------->

 flag = 0;
 Var_Tempo = 0;
 giri = 0;
 K_giri = 1;
 giro_migiolre = 0;
 current_lap = 0;
 current_lap2 = 0;
 tempo_totale = 0;
 tempo_migliore = 100000;
 tempo_medio = 0;
 track = 33; //misurare traiettoria
 distanza_percorsa = 0;
 velocita_media = 0;
 velocita_giro = 0;

 Update = false;
 Sound = false;
 unpressed = true;
 play_later = false;
 Speak_Turn = true;
 change = 1;
 first_lable = 0;
 addindex = 0;
 ball_radious = 16;

for(int t = 0; t<=998; t++){
time_list[t] = 10000;
}

// new cp5
PFont font = createFont("arial",24);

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
