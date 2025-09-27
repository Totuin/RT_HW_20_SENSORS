#include "RT_HW_BASE.h"
#include "RT_HW_CONSOLE.h"
#include "RT_HW_AHTxx.h"
//=================================================================================================
  RT_HW_AHTxx           devAHTxx(56,0,0);
  RT_HW_DIRECT_TASK_P   dirAHTxxP(5);
  RT_HW_PIN_DIR_ID      idPinLed(RT_HW_Base.getPinLed(),0,'N');         //--Пин LED на плате; 
//=================================================================================================
void setup() {}
//=================================================================================================
void loop() {
  RT_HW_Base.sheduler();
  //RT_HW_console.begin();
//-------------------------------------------------------------------------------------------------
  if(RT_HW_Base.shed.quick.num==1){
     RT_HW_console.begin();
     RT_HW_Base.pinDigitalWrite(idPinLed,RT_HW_Base.shed.blink500);     //--Вывод  на пин LED;   
  }
//-------------------------------------------------------------------------------------------------
  if(RT_HW_Base.shed.slow.num==1){
     RT_HW_console.outTest(String(F("Speed")),RT_HW_Base.getShedSpeed());     //--Вывод  на быстродействия;   
  }
//-------------------------------------------------------------------------------------------------
  if(RT_HW_Base.shed.quick.num==2){
     dirAHTxxP.direct(500,1);
     devAHTxx.direct(dirAHTxxP.run);
     //if(RT_HW_console.outDebug(devAHTxx.dir,devAHTxx.step)){RT_HW_console.outCR();};    
     if(devAHTxx.fresh){
        RT_HW_console.outTest(String(F("AHT ok")),devAHTxx.ok,';');
        RT_HW_console.outTest(String(F(" T")),    devAHTxx.vTemp,';');
        RT_HW_console.outTest(String(F(" H")),    devAHTxx.vHum);
      }
  }
//-------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
};
//=================================================================================================
