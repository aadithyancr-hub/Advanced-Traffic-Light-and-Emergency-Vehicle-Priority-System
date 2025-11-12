#include <NewPing.h>
// Define traffic light pins
const int way1_yellow = 22, way1_green = 24, way1_red = 26;
const int way2_yellow = 23, way2_green = 25, way2_red = 27;
const int way3_yellow = 28, way3_green = 30, way3_red = 32;
const int way4_yellow = 29, way4_green = 31, way4_red = 33;
#define trafic_duration 30;
#define car_detection_distance 5 
#define way1e 44  // Arduino pin tied to trigger pin on the ultrasonic sensor.
#define way1t 45  // Arduino pin tied to echo pin on the ultrasonic sensor.

#define way2e 46  // Arduino pin tied to trigger pin on the ultrasonic sensor.
#define way2t 47  // Arduino pin tied to echo pin on the ultrasonic sensor.

#define way3e 48  // Arduino pin tied to trigger pin on the ultrasonic sensor.
#define way3t 49  // Arduino pin tied to echo pin on the ultrasonic sensor.

#define way4e 50  // Arduino pin tied to trigger pin on the ultrasonic sensor.
#define way4t 51  // Arduino pin tied to echo pin on the ultrasonic sensor.

#define MAX_DISTANCE 200 // Maximum distance we want to ping for (in centimeters). Maximum sensor distance is rated at 400-500cm.

NewPing way1u(way1t, way1e, MAX_DISTANCE); // NewPing setup of pins and maximum distance.
NewPing way2u(way2t, way2e, MAX_DISTANCE); // NewPing setup of pins and maximum distance.
NewPing way3u(way3t, way3e, MAX_DISTANCE); // NewPing setup of pins and maximum distance.
NewPing way4u(way4t, way4e, MAX_DISTANCE); // NewPing setup of pins and maximum distance.

int emergency_timeout = 40, block_timeout=10;
String rfid_way1 = "4C003B58DAF5";
String rfid_way2 = "4C003B683C23";
String rfid_way3 = "4C003B58FFD0";
String rfid_way4 = "4C003B58DBF4";
int way1ud = 0,way2ud = 0,way3ud = 0,way4ud = 0;
int block_sence = 0;
int trafic_timing = trafic_duration;
String rfid_data="";
int way = 1;
unsigned long cu=0,pr=0;
unsigned long epr=0;
unsigned long tpr=0;


////////////////////////////// function to set ligts active and unactive//////////////////////// 
void set_light(bool way1_r, bool way1_y, bool way1_g, bool way2_r, bool way2_y, bool way2_g, bool way3_r, bool way3_y, bool way3_g, bool way4_r, bool way4_y, bool way4_g) 
{
  digitalWrite(way1_red, way1_r);
  digitalWrite(way1_yellow, way1_y);
  digitalWrite(way1_green, way1_g);

  digitalWrite(way2_red, way2_r);
  digitalWrite(way2_yellow, way2_y);
  digitalWrite(way2_green, way2_g);

  digitalWrite(way3_red, way3_r);
  digitalWrite(way3_yellow, way3_y);
  digitalWrite(way3_green, way3_g);

  digitalWrite(way4_red, way4_r);
  digitalWrite(way4_yellow, way4_y);
  digitalWrite(way4_green, way4_g);

}

void clear_all_lights()
{
  for (int lightpin = 22 ; lightpin<=33; lightpin++)
      {
        digitalWrite(lightpin,LOW);
      }
}


void run_traffic_light_normal()
{
  cu=millis();
  if(cu - pr >= 1000 )
  {
    pr = cu;
    trafic_timing--; 
    
    if(trafic_timing<0)
    {
     trafic_timing = trafic_duration;
    }

    if(trafic_timing == 0)
    {
      way++;
    }
    if(way >4)
    {
      way =1;
    } 

    switch(way)
    {
      case 1:
      if(trafic_timing>=5 || trafic_timing==0)
      {
        set_light(0,0,1,   1,0,0,   1,0,0,   1,0,0);
      }
      else
      {
        set_light(0,1,0,   0,1,0,   1,0,0,   1,0,0);
      }
      break;

      case 2:
      if(trafic_timing>=5 || trafic_timing==0)
      {
        set_light(1,0,0,   0,0,1,   1,0,0,   1,0,0);
      }
      else
      {
        set_light(1,0,0,   0,1,0,   0,1,0,   1,0,0);
      }
      break;

      case 3:
      if(trafic_timing>=5 || trafic_timing==0)
      {
        set_light(1,0,0,   1,0,0,   0,0,1,   1,0,0);
      }
      else
      {
        set_light(1,0,0,   1,0,0,   0,1,0,   0,1,0);
      }
      break;

      case 4:
      if(trafic_timing>=5 || trafic_timing==0)
      {
        set_light(1,0,0,   1,0,0,   1,0,0,   0,0,1);
      }
      else
      {
        set_light(0,1,0,   1,0,0,   1,0,0,   0,1,0);
      }
      break;
      

    }
      
    delay(1);        // delay to avoid contineous execuition of the statement "trafic_timing--" 

    
  }
}


  void run_emergency_timeout()
  {
    if(millis() - epr >= 1000 )
    {
      epr = millis();
      if(emergency_timeout>0)
      {
        emergency_timeout--;
        delay(1);
      }
    }

  } 


  void run_emergency_traffic_lighting()
  {
    if(rfid_data == rfid_way1)
    {
      set_light(0,0,1,   1,0,0,   1,0,0,   1,0,0);
    }

    if(rfid_data == rfid_way2)
    {
      set_light(1,0,0,   0,0,1,   1,0,0,   1,0,0);
    }

    if(rfid_data == rfid_way3)

    {
      set_light(1,0,0,   1,0,0,   0,0,1,   1,0,0);
    }

    if(rfid_data == rfid_way4)
    {
      set_light(1,0,0,   1,0,0,   1,0,0,   0,0,1);
    }

  } 

 
void run_block_sence()
{
  read_distance();
  if(way1ud > 0 && way1ud < car_detection_distance)
  {
    block_sence = 1;
    way=1;
    trafic_timing = block_timeout;
  }
  else if(way2ud > 0 && way2ud < car_detection_distance)
  {
    block_sence = 2;
    way=2;
    trafic_timing = block_timeout;
  }
  else if(way3ud > 0 && way3ud < car_detection_distance)
  {
    block_sence = 3;
    way=3;
    trafic_timing = block_timeout;
  }
  else if(way4ud > 0 && way4ud < car_detection_distance)
  {
    block_sence = 4;
    way=4;
    trafic_timing = block_timeout;
  }

  else
  {
    block_sence = 0;
  }

}

void read_distance()
{
  way1ud = way1u.ping_cm();
  way2ud = way2u.ping_cm();
  way3ud = way3u.ping_cm();
  way4ud = way4u.ping_cm();
}


void setup() 
{
  Serial.begin(9600);
  Serial1.begin(9600);
   for (int lightpin = 22 ; lightpin<=33; lightpin++)
  {
    pinMode(lightpin,OUTPUT);
  }
  clear_all_lights();
}



void loop() 
{
///////////////////////////////////read rf id to rfid_data/////////////////////////////////////  
run_block_sence();
if(Serial1.available())
  {
    rfid_data=Serial1.readString();
    if(rfid_data == rfid_way1 || rfid_data == rfid_way2 || rfid_data == rfid_way3 || rfid_data == rfid_way4)
      {
        emergency_timeout = 40;
      }

  }

if(rfid_data == rfid_way1 || rfid_data == rfid_way2 || rfid_data == rfid_way3 || rfid_data == rfid_way4)
{
  run_emergency_timeout();
  run_emergency_traffic_lighting();
  if(emergency_timeout==0)
  {
    rfid_data="";
    epr=0;
    emergency_timeout = 40;
  }
}
else
{
  run_traffic_light_normal();
}
Serial.print("Trafic Timing: ");
Serial.print(trafic_timing);
Serial.print("\t");
Serial.print("Way Active: ");
Serial.print(way);
Serial.print("\t");
Serial.print("RFid: ");
Serial.print(rfid_data);
Serial.print("\t");
Serial.print("emgc_timeout: ");
Serial.print(emergency_timeout);
Serial.print("\t");
Serial.print("way1ud: ");
Serial.print(way1ud);
Serial.print("\t");
Serial.print("way2ud: ");
Serial.print(way2ud);
Serial.print("\t");
Serial.print("way3ud: ");
Serial.print(way3ud);
Serial.print("\t");
Serial.print("way4ud: ");
Serial.print(way4ud);
Serial.print("\t");
Serial.print("block: ");
Serial.println(block_sence);
}