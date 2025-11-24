
void drawGraph(){
  imageMode(CORNER);
graph_paper.resize(width,(height/2)+10);
image(graph_paper,0,(height/2)-10);

fill(255);
textSize(14);
text("graph units: tempo vs giri",400,310);

}


 void draw_ticks(float origin_graph_x, float origin_graph_y, int first_label, int numbers_of_ticks_x, int numbers_of_ticks_y, float width_field, float height_field){
   rectMode(CENTER);
   imageMode(CORNER);
  textAlign(CENTER);
  textSize(20);
  int [] y_values = new int[6]; y_values[5] = 0; y_values[4] = 5; y_values[3] = 10; y_values[2] = 15; y_values[1] = 20; 
  float reset_origin_graph_y = origin_graph_y;
  

   
for(float a = numbers_of_ticks_y; a > 0 ;a--){
 fill(0,255,0);noStroke();
 rect(origin_graph_x, origin_graph_y, 30,5);  
 fill(0);stroke(10);
 text(y_values[int(a)], origin_graph_x + 10, origin_graph_y +20);
 origin_graph_y = origin_graph_y - (height_field/numbers_of_ticks_y);
}
  origin_graph_y = reset_origin_graph_y; 
  
for(float b = numbers_of_ticks_x; b > 0 ;b--){
 fill(0,255,0);noStroke();
 rect(origin_graph_x, origin_graph_y, 5,30); 
 fill(0);stroke(10);
 text(first_label, origin_graph_x+20 ,origin_graph_y-1); first_label++;
 origin_graph_x = origin_graph_x + (width_field/numbers_of_ticks_x);
 println();
// print("x pos = ");println(origin_graph_x);
 
}
  
 }
 
 
 
 void update_graph (float origin_graph_x, float origin_graph_y, int ticks_x, float width_field, float height_field, int giri){
 ellipseMode(CENTER);
 
int shift = 0;
int k = 1;
String[] message = {"","","A","L","E","X","","","A","R","T","E","","","B","I","C","I","",";)"};
textSize(12);textMode(CENTER);textAlign(CENTER);

if(tempo_medio > 0 && tempo_medio <= 20){
float media_line_Y = map(tempo_medio, 0,20,550,(height/2)-10);
strokeWeight(2);stroke (241,10,249);
line(0, media_line_Y, width, media_line_Y);
}

for (int a = 0; a<= 19; a++){
stroke(0);strokeWeight(2);

if (time_list[a+addindex] <= tempo_medio ){fill (0,255,0);} else {fill(255,0,0);}
if(time_list[a+addindex] == tempo_migliore){ fill(40,40,255);}
if(a == 1 && change == 1){ fill (255);} 

 noStroke();
if(time_list[a+addindex] <= 20){
 ellipse(origin_graph_x + 53.7*a, map(time_list[a+addindex], 0,20,550,(height/2)-10), ball_radious, ball_radious);
 fill(0);
 text(message[a],origin_graph_x + 53.7*a, map(time_list[a+addindex], 0,20,550,(height/2)-10)+4);
 
  }
 }
}
 

