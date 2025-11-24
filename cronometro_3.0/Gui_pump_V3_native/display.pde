void display_info(int giro_migiolre, float tempo_migliore, float tempo_giro, float velocita_media, float velocita_giro, float distanza_percorsa){

  float x_pos = width/2-42; float y_pos = 40; float k = 36; 
 
  
fill(0);
textSize(22);
//textAllign(); if it moves from where it should bev  "tempo da battere " + best_time[0]
text("rider migliore: "+ best_man[0] ,x_pos,y_pos);  y_pos = y_pos+k;
text("giro migliore:   "+giro_migiolre+'°',x_pos,y_pos); y_pos = y_pos+k;
text("tempo migliore:  "+tempo_migliore+"sec.",x_pos,y_pos);  y_pos = y_pos+k;
text("tempo da battere " + best_time[0]+"sec.",x_pos,y_pos);  y_pos = y_pos+k;
text("tempo giro:  "+tempo_giro+"sec.",x_pos,y_pos);  y_pos = y_pos+k;
// string manipulation velocita_giro
String decimal_places = str(velocita_giro);
  decimal_places = decimal_places + "0000";
text("velocità giro:  "+ decimal_places.substring(0,4) +"km/h",x_pos,y_pos); y_pos = y_pos+k;
// string manipulation velocita_media
 decimal_places = str(velocita_media);
 decimal_places = decimal_places + "0000";
text("velocità media:  "+ decimal_places.substring(0,4)+"km/h",x_pos,y_pos);  y_pos = y_pos+k;
text("distanza percosa:  "+distanza_percorsa+"mt.",x_pos,y_pos-5);  





}

