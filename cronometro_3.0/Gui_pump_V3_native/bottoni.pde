 void submit() {
  
   textValue = cp5.get(Textfield.class,"rider name").getText();
   
  print("rider's name input: "+ textValue );
   //New_best_man.print("anonimus"); New_best_man.flush();New_best_man.close(); }
   cp5.get(Textfield.class,"rider name").clear();
  
   result_file = createWriter("/home/pumptrack/Scrivania/"+ textValue +".txt");
   
   delay(1000);
   
    cp5.addTextfield("rider name").hide();
    cp5.addBang("submit").hide();
    flag = 1;
}

void check_buttons(){
  rectMode(CORNER); textSize(14);  fill (255,4,56); noStroke();
float Y_guideline =  (height/2)-65;

//save & exit

fill (47,139,243);
if (mouseX > 943 && mouseX < 943+80 && mouseY > Y_guideline && mouseY < Y_guideline+55 ){fill (36,139,0);
if(mousePressed){
result_file.println("save and exit premuto");
result_file.flush();
result_file.close();
exit();
}}
rect(943,Y_guideline,80,55);
fill(255);
text("save & exit", 943+80/2, Y_guideline+28.5);





// save & cahnge user
fill (47,139,243);
if (mouseX > 640 && mouseX < 740 && mouseY > Y_guideline && mouseY < Y_guideline+55 ){fill (36,139,0);
if(mousePressed){
result_file.println("save and change user premuto");
result_file.flush();
result_file.close();
loopSetup();
flag = 0;

}}
rect(640,Y_guideline,100,55);
fill(255);
text("switch user", 640+100/2, Y_guideline+28.5);

int x_trinagle = 830;
// vocal assistant
fill(47,139,243);
if (mouseX > x_trinagle-30 && mouseX < x_trinagle+30 && mouseY > Y_guideline && mouseY < Y_guideline+55 ){
  fill (36,139,0); 
  if (mousePressed){Sound = !Sound;} 
}
if(Sound){fill (250,139,10);}
triangle(x_trinagle,Y_guideline, x_trinagle-(30), Y_guideline+55, x_trinagle+(30), Y_guideline+55);
fill(255);
text("sound",x_trinagle, Y_guideline+49 );
}



void info_button(){
 
  
   textSize(26); fill (23,45,255); 
   if(mouseX > 890 && mouseX < 960 && mouseY > 17 && mouseY < 50 && unpressed == true){
     fill (213,45,255); 
     if(mousePressed){
     player = minim.loadFile("/home/pumptrack/Scrivania/Gui_pump/Gui_pump_V3_native/source_wav/Info_GUI.wav"); player.play();Speak_Turn = false;
    unpressed = false;
   }
  }
  text("info", 900, 42);
  println("position");println((player.position()));println();
  println("duration");println((player.length()));println();
  
  if(player.position() == player.length()){unpressed = true;}
  
}


/*
void triangolo(){
int x_trinagle = 830;
// vocal assistant
fill(47,139,243);
if (mouseX > x_trinagle-30 && mouseX < x_trinagle+30 && mouseY > (height/2)-65 && mouseY < (height/2)-65+55 ){
  fill (36,139,0); 
  if (mousePressed){Sound = !Sound;} 
}
}*/
