void gira_ruota(int x, int y, int giri){
   float rotoation_angle = 0;
   rotoation_angle = giri*0.7;
   
   imageMode(CENTER);
   ruota.resize(290,290);
   
    fill(255);
   rectMode(CORNER);
rect(x-5,y-5, 300,300 );
   
    pushMatrix();
    translate((290+x)/2,(290+y)/2);
   rotate(rotoation_angle);
   image(ruota,0+x,0+y);
   popMatrix();
  
  if(current_lap == giri){

   current_lap++;
   }


fill(23,78,90);
noStroke();
rectMode(CORNER);
rect(x+295,y, 55, 350 );
imageMode(CORNER);

fill(0);
textSize(22);
text("giro:",30,25);
text(giri+"°",260,25);



} 

