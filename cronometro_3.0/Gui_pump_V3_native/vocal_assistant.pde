void speak(){
if (Speak_Turn == true){
 switch(giri){
  case 5:
    player = minim.loadFile("/home/pumptrack/Scrivania/Gui_pump/Gui_pump_V3_native/source_wav/5giro.wav"); player.play(); Speak_Turn = false;
    break;

  case 10:
    player = minim.loadFile("/home/pumptrack/Scrivania/Gui_pump/Gui_pump_V3_native/source_wav/10giro.wav"); player.play();Speak_Turn = false;
    break;
    
  case 15:
    player = minim.loadFile("/home/pumptrack/Scrivania/Gui_pump/Gui_pump_V3_native/source_wav/15giro.wav"); player.play();Speak_Turn = false;
    break;
    
  case 20:
    player = minim.loadFile("/home/pumptrack/Scrivania/Gui_pump/Gui_pump_V3_native/source_wav/20giro.wav"); player.play();Speak_Turn = false;
    break;
    
  case 25:
    player = minim.loadFile("/home/pumptrack/Scrivania/Gui_pump/Gui_pump_V3_native/source_wav/25giro.wav"); player.play();Speak_Turn = false;
    break;
 
 case 30:
    player = minim.loadFile("/home/pumptrack/Scrivania/Gui_pump/Gui_pump_V3_native/source_wav/30giro.wav"); player.play();Speak_Turn = false;
    break;

  case 35:
    player = minim.loadFile("/home/pumptrack/Scrivania/Gui_pump/Gui_pump_V3_native/source_wav/35g.wav"); player.play();Speak_Turn = false;
    break;
    
  case 40:
    player = minim.loadFile("/home/pumptrack/Scrivania/Gui_pump/Gui_pump_V3_native/source_wav/40g.wav"); player.play();Speak_Turn = false;
    break;
    
  case 45:
    player = minim.loadFile("/home/pumptrack/Scrivania/Gui_pump/Gui_pump_V3_native/source_wav/45g.wav"); player.play();Speak_Turn = false;
    break;
    
  case 50:
    player = minim.loadFile("/home/pumptrack/Scrivania/Gui_pump/Gui_pump_V3_native/source_wav/50g.wav"); player.play();Speak_Turn = false;
    break;
    
    default: 
      Speak_Turn = false;
      break;
 
 }
}

}
