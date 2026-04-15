#include <LiquidCrystal.h>
#include <TimerOne.h>
#include <SoftwareSerial.h>

#include "SoftwareSerial.h"
SoftwareSerial mySerial(10, 11);//rx, tx


int WEIGHT_HI_CNT=0,WEIGHT_LOW_CNT=0; //  
bool WEIGHT_FLAG=0,WEIGHT_FLAG2=0; 
int WEIGHT=0; 

// initialize the library with the numbers of the interface pins
LiquidCrystal lcd(9, 8, 7, 6, 5, 4);//rs en d4 d5 d6 d7

const int TEMP_SNS_PIN =  A0;
const int PRS_SNS_PIN = A1;

const int AGE_SW_SNS_PIN = A3;
const int WEIGHT_SW_SNS_PIN=A4;
const int SEL_SW_SNS_PIN = A5;

const int HB_PIN = 2;
const int BUZZ_PIN = 3;
int SW_PIN_STATE=0;

boolean START_FLG=0,STOP_FLAG=0;
boolean S_flag=0,L_flag=0,F_flag=0,R_flag=0;


boolean TEMP_Tenmec_Flg=0,SPEED_SNS_FLG;
int TEMP_AVG=0,Temp_ADC=0,Temp_ADC_VAL=0;

boolean T_FLG=0,TEMP_HIGH_BUZZ_FLG=0;
boolean FIVE_SEC_REF_FLAG=0,UPDATE_DATA_WIFI=0;

int SW_SEC=0,SPEED;
bool WEIGHT_SELECT_FLG=0;
boolean SW_FLAG=0;
int SW_HI_CNT=0,TEMP_SPEED_CNT=0;
bool GLUCOSE_LEVEL_FLG=0;

int TEMP_ADC_VAL = 0;  // variable to store the value coming from the sensor
boolean Tenmec_Flg=0; 
int TEMP=25,Temp_Cnt;
int  msec_cnt;
int  TEN_MCNT=0,WIFI_CNT=0;

String s;
boolean TOGGLE_FLG;
boolean LCD_CLR_FLG; 
int YOGA_SEC=0;

unsigned char Heart_HI_Cnt , Heart_LOW_Cnt;
boolean Heart_FLAG;
int HEART_BEAT_CNT=0;
int HEART_BEAT_RATE=0,HB_SEC=0;

boolean PRS_Tenmec_Flg=0;
int  PRS_ADC,PRS_ADC_VAL,PRS_Cnt,PRS_AVG=0;
boolean PRS_ACTIVE_FLG=0;

boolean FLUX1_Tenmec_Flg=0;
int  FLUX1_ADC,FLUX1_ADC_VAL,FLUX1_Cnt,FLUX1_AVG=0;


boolean FLUX2_Tenmec_Flg=0;
int  FLUX2_ADC,FLUX2_ADC_VAL,FLUX2_Cnt,FLUX2_AVG=0;
bool FLUX1_FLG=0,FLUX2_FLG=0;

int i;
boolean gps_status=0;
int LOW_CNT=0; 
int AGE=25;
int AUDIO_POS=0;
boolean AGE_SELECT_FLG=0;
bool SW_FLAG2=0;
bool BUZZ_ON_FLG=0;
bool SEL_FLAG=0,SELECT_ALL_FLG=0;
int SEL_LOW_Cnt=0,SEL_HI_Cnt=0;
bool AI_FLG=0; int S_TEMP=0,S_HEART_BEAT_RATE=0, S_WEIGHT=0,S_AGE=0;
int YOGA_STOP_SEC=0;    bool PRS_NOT_ACTIVE_FLG=0; bool PREDICT_HEALTH_FLG=0;
bool BEEP_FLG=0;

void setup() 
{ 
  lcd.begin(16, 2);
  Serial.begin(115200);
 
  Timer1.initialize(1000); // set a timer of length 100000 microseconds (or 0.1 sec - or 10Hz => the led will blink 5 times, 5 cycles of on-and-off, per second)
  Timer1.attachInterrupt(timerIsr); // attach the service routine here


  pinMode(AGE_SW_SNS_PIN,INPUT);
  pinMode(HB_PIN,INPUT);  
  pinMode(WEIGHT_SW_SNS_PIN,INPUT);  
  pinMode(SEL_SW_SNS_PIN,INPUT);  

  pinMode(BUZZ_PIN,OUTPUT);
  lcd.setCursor(0,0);
  lcd.print(" SMART FITMAT   ");
  lcd.setCursor(0,1);
  lcd.print("   USING AI      "); 
  Serial.println("AT");
  delay(300);
  mySerial.begin(9600);  
  //INIT_WIFI();
    WEIGHT=40; 
}

void loop()
{
    TEMP_SENSOR(); 
    HB_MONITORING_SENSOR();
    READ_PRESSURE_SENSOR(); 
   //Serial.println(PRS_AVG); 
    if(LCD_CLR_FLG){   lcd.clear();   LCD_CLR_FLG=0;     }
    LCD_INDICATIONS();
 //  if((UPDATE_DATA_WIFI)&&(PREDICT_HEALTH_FLG)){   lcd.setCursor(0,0); lcd.print("SENDING DATA TO AI   ");esp_8266(); UPDATE_DATA_WIFI=0; PREDICT_HEALTH_FLG=0;} 

}





void LCD_INDICATIONS(void){
  if(SELECT_ALL_FLG){
       delay(10); S_TEMP=TEMP; S_HEART_BEAT_RATE=HEART_BEAT_RATE; S_WEIGHT=WEIGHT; S_AGE=AGE; SELECT_ALL_FLG=0; AI_FLG=1;   BEEP_FLG=1; PREDICT_HEALTH_FLG=1;
  }

if(AI_FLG){
       lcd.setCursor(0,0); lcd.print(S_TEMP); lcd.print("\xDF\C ");lcd.print("HB:");  lcd.print(S_HEART_BEAT_RATE);   lcd.print(" W:"); lcd.print(S_WEIGHT); 
    if(PRS_ACTIVE_FLG){ 
          lcd.setCursor(0,1); lcd.print("AGE:");  lcd.print(S_AGE); 
          if(TOGGLE_FLG){
               lcd.print(" T:"); lcd.print(YOGA_SEC);    lcd.print(" OT:"); lcd.print(YOGA_STOP_SEC); 
          }else{
               lcd.print("P:ACTIVE"); //
             // lcd.print(PRS_AVG); 
          }
     }else{
              lcd.setCursor(0,1); lcd.print("A:"); lcd.print(S_AGE); 
            //  if(AGE_SELECT_FLG){     lcd.print("I"); }else{  lcd.print("D");       }  
              lcd.print(" TIME:"); lcd.print(YOGA_SEC); 
        }

}else{
    lcd.setCursor(0,0); lcd.print(TEMP); lcd.print("\xDF\C ");lcd.print("HB:");  lcd.print(HEART_BEAT_RATE);   lcd.print(" W:"); lcd.print(WEIGHT);  if(WEIGHT_SELECT_FLG){  lcd.print("I"); }else{  lcd.print("D");       }
    
    if(PRS_ACTIVE_FLG){ 
     lcd.setCursor(0,1); lcd.print("AGE:");  lcd.print(AGE); 
       if(AGE_SELECT_FLG){
         // lcd.setCursor(15,1); 
          lcd.print("I");
     }else{
          //lcd.setCursor(15,1); 
          lcd.print("D");      
     }

      
       if(TOGGLE_FLG){
             lcd.print(" TIME:"); lcd.print(YOGA_SEC); 
       }else{
            lcd.print("P:ACTIVE"); //
           // lcd.print(PRS_AVG); 
       }
     }else{
              lcd.setCursor(0,1); lcd.print("A:"); lcd.print(AGE); 
              if(AGE_SELECT_FLG){     lcd.print("I"); }else{  lcd.print("D");       }  

              lcd.print(" TIME:"); lcd.print(YOGA_SEC); 
        }

}
   
    

    // lcd.setCursor(6,1); lcd.print("P:");  lcd.print(PRS_AVG); 
 }


void TEMP_SENSOR(void){ 
 
if(TEMP_Tenmec_Flg){
   delay(2);
    Temp_ADC = analogRead(TEMP_SNS_PIN); 
   delay(2);
   Temp_ADC_VAL=Temp_ADC_VAL+Temp_ADC;
   Temp_Cnt++;
   TEMP_Tenmec_Flg=0;
}
   
if(Temp_Cnt>=8){
   TEMP_AVG=Temp_ADC_VAL>>3;
   Temp_ADC_VAL=0;
  if(TEMP_AVG>610){
         TEMP=25+((TEMP_AVG-610)/2);
  }else{ 
         TEMP=25-((610-TEMP_AVG)/2); 
  }

  Temp_Cnt=0;

}
}

void READ_AGE_SW(void){ 
    if(!digitalRead(AGE_SW_SNS_PIN)){
           if(SW_FLAG==0){
                 SW_HI_CNT++;if(SW_HI_CNT>10){
                     SW_FLAG=1; SW_FLAG2=1;  SW_HI_CNT=0;
                    if(AGE_SELECT_FLG){
                           AGE++;
                      }else{  
                          if(AGE>0){  AGE--;  } 
                      }
                  } 
            }
          if(SW_FLAG2==1){
               SW_HI_CNT++;if(SW_HI_CNT>=250){
                     SW_HI_CNT=0;  AGE_SELECT_FLG=!AGE_SELECT_FLG;  SW_FLAG2=0;
                }
            }   
     }else{  LOW_CNT++;  if(LOW_CNT>=1){LOW_CNT=0; }
             SW_FLAG=0; SW_HI_CNT=0; SW_FLAG2=0;
          }  
}


void READ_WEIGHT_SW(void){ 
    if(!digitalRead(WEIGHT_SW_SNS_PIN)){
        if(WEIGHT_FLAG==0){
                 WEIGHT_HI_CNT++;if(WEIGHT_HI_CNT>10){             
                      WEIGHT_FLAG=1;  WEIGHT_FLAG2=1;  WEIGHT_HI_CNT=0;
                       if(WEIGHT_SELECT_FLG){
                                WEIGHT++;
                       }else{  
                               if(WEIGHT>0){  WEIGHT--;  } 
                       }
                  } 
          } 
      
       if(WEIGHT_FLAG2==1){
                  WEIGHT_HI_CNT++;if(WEIGHT_HI_CNT>=250){
                        WEIGHT_HI_CNT=0;  WEIGHT_SELECT_FLG=!WEIGHT_SELECT_FLG;  WEIGHT_FLAG2=0;
                  }
         } 
     }else{  WEIGHT_LOW_CNT++;  if(WEIGHT_LOW_CNT>=1){ WEIGHT_LOW_CNT=0; }
             WEIGHT_FLAG=0; WEIGHT_HI_CNT=0; WEIGHT_FLAG2=0;
          }  
}


bool ONCE_FLG=0;
int O_SEC=0; 
int AD_SEC1=0,AD_SEC2=0; 
int MS_CNT1=0;
int B_CNT=0;
void timerIsr()
{  
    msec_cnt++;if(msec_cnt>=500){     
           TOGGLE_FLG=!TOGGLE_FLG;    LCD_CLR_FLG=1;
           //digitalWrite( 13, digitalRead( 13 ) ^ 1 );    
            if(UPDATE_DATA_WIFI==0){
                   WIFI_CNT++;if(WIFI_CNT>=20){ UPDATE_DATA_WIFI=1; WIFI_CNT=0;   }  
             }
              
            if(FIVE_SEC_REF_FLAG==0){ 
                   HB_SEC++;if(HB_SEC>=10){ FIVE_SEC_REF_FLAG=1; HB_SEC=0;  }
             }
        msec_cnt=0;
   } 

    MS_CNT1++;if(MS_CNT1>=1000){ 

                 if(PRS_ACTIVE_FLG){
                         YOGA_SEC++;  
                 }else{         } 

              if(PRS_NOT_ACTIVE_FLG){
                        YOGA_STOP_SEC++; if(YOGA_STOP_SEC>=10){ 
                                      if(YOGA_SEC>10){ YOGA_SEC=YOGA_SEC-10;}  PRS_ACTIVE_FLG=0; PREDICT_HEALTH_FLG=1; PRS_NOT_ACTIVE_FLG=0;
                         }
                }else{ YOGA_STOP_SEC=0; }

                    MS_CNT1=0; 
          }
          if(BEEP_FLG){
                 digitalWrite(BUZZ_PIN, HIGH );
          }else if(BUZZ_ON_FLG){
                  digitalWrite(BUZZ_PIN, TOGGLE_FLG);
          }else{  digitalWrite(BUZZ_PIN, LOW ); }
      
    
      TEN_MCNT++;if(TEN_MCNT>=10){       
                 TEMP_Tenmec_Flg=1; PRS_Tenmec_Flg=1; 
                Hear_Beat_Sensor();  READ_AGE_SW();  READ_WEIGHT_SW(); SELECT_ALL_SENSOR_DATA();
                                 TEN_MCNT=0; 
                            if(BEEP_FLG){B_CNT++; if(B_CNT>=100){ BEEP_FLG=0; B_CNT=0; }}
       }                        
}



void HB_MONITORING_SENSOR(void){    
     if(FIVE_SEC_REF_FLAG==1){        
          HEART_BEAT_RATE=HEART_BEAT_CNT * 12;
          HEART_BEAT_CNT=0;       
          FIVE_SEC_REF_FLAG=0;         
      }     

      if((HEART_BEAT_RATE>10)&&(HEART_BEAT_RATE<60)){ BUZZ_ON_FLG=1;} else{BUZZ_ON_FLG=0;}               
}

void Hear_Beat_Sensor(void){

  if(digitalRead(HB_PIN)) 
  {        
    if(Heart_FLAG==0)       
    {
       Heart_LOW_Cnt++;
      if(Heart_LOW_Cnt>=1)  //10msec
       { 
          Heart_LOW_Cnt=0;  HEART_BEAT_CNT++;
          Heart_FLAG=1;
       } 
    } 
  }else{  Heart_HI_Cnt++;
        if(Heart_HI_Cnt>=1)
           { 
             Heart_HI_Cnt=0; Heart_HI_Cnt=0;  Heart_FLAG=0;
           }  
      }    
}



void SELECT_ALL_SENSOR_DATA(void){

  if(!digitalRead(SEL_SW_SNS_PIN)) 
  {        
    if(SEL_FLAG==0)       
    {
       SEL_LOW_Cnt++;
      if(SEL_LOW_Cnt>=10)  //10msec
       { 
          SEL_LOW_Cnt=0;  SELECT_ALL_FLG=1; 
          SEL_FLAG=1;
       } 
    } 
  }else{  SEL_HI_Cnt++;
        if(SEL_HI_Cnt>=10)
           { 
             SEL_HI_Cnt=0; SEL_LOW_Cnt=0; SEL_FLAG=0;
           }  
      }    
}




		
//http://192.46.211.52:9020/data/view

//http://192.46.211.52:9020/data/send?age=25&weightKg=68.5&temperatureCelsius=36.8&heartbeat=175&yogaDurationMinutes=30
//                             /data/send?age=25&weight=40&temperatureCelsius=33  &heartbeat=120&yogaDurationMinutes=8

//AT+CIPSTART=4,"TCP","192.46.211.52",9020


//http://172.105.39.109:8080/data/send?age=25&weight=44&temperature=36.3&heartbeat=150&yogaDuration=10

void esp_8266(void)
{   
      String cmd = "AT+CIPSTART=4,\"TCP\",\"";   
      cmd += "172.105.39.109";   
      cmd += "\",8080";  
      
    Serial.println(cmd); 
    delay(500);
    if(Serial.find("Error"))
    {
       Serial.println("AT+CIPSTART error");
       return;
    }

   String getStr ="GET /data/send?"; 

  getStr +="age=";       
  getStr +=String(S_AGE); 
    getStr +="&weight=";                        
  getStr +=String(S_WEIGHT);
  getStr +="&temperature=";                        
  getStr +=String(S_TEMP);
  getStr +="&heartbeat=";                               
  getStr +=String(S_HEART_BEAT_RATE);
  getStr +="&yogaDuration=";                                 
  getStr +=String(YOGA_SEC);
  getStr += "\r\n\r\n";

  cmd = "AT+CIPSEND=4,";
  cmd += String(getStr.length());

  Serial.println(cmd);
  delay(500);
  Serial.println(getStr);
  
  delay(500);
  Serial.println("AT+CIPCLOSE=0");

} 


void READ_PRESSURE_SENSOR(void){ 
  
  if(PRS_Tenmec_Flg){
      delay(4); 
      PRS_ADC = analogRead(PRS_SNS_PIN); 
      PRS_ADC_VAL=PRS_ADC_VAL+PRS_ADC;
      PRS_Cnt++;
      PRS_Tenmec_Flg=0;
   }

   if(PRS_Cnt>=8){
       PRS_AVG=PRS_ADC_VAL>>3;
       PRS_Cnt=0; PRS_ADC_VAL=0; 
    if(AI_FLG){
          if(PRS_AVG<600){
                PRS_ACTIVE_FLG=1;   PRS_NOT_ACTIVE_FLG=0;   YOGA_STOP_SEC=0;
          }else if(PRS_AVG>610){
                PRS_NOT_ACTIVE_FLG=1;
          } 
    }

        //  Serial.print("MEMS_AVG:"); Serial.println(PRS_AVG);  
   }                        
}

void INIT_WIFI(void){

    Serial.println("AT+CWMODE=3");
  delay(1000);
  Serial.println("AT+CWQAP");
   delay(1000); 
   lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Init..Wi-Fi    ");  
  Serial.println("AT+CIPMUX=1");
  delay(1000);
  String cmd="AT+CWJAP=\"MitronF23@123\",\"Mitrontech@123\"";//
  Serial.println(cmd); 
  delay(6000);
  //Serial.println("AT+CIFSR");    
}