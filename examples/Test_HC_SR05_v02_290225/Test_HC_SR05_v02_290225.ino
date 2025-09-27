//=================================================================================================
//
//                        Тест ультразвукового  дальномера типа HC-SR04,HC-SR05
//                                          (по прерыванию)
//
//================================================================================================= 
  #define  RT_HW_TEST_PERMIT_LCD1
//=================================================================================================  
  #include "RT_HW_BASE.h"   
  #include "RT_HW_CONSOLE.h" 
  #include "RT_HW_SR05.h"

//=================================================================================================
  RT_HW_PIN_DIR_ID      idPinLed (RT_HW_Base.getPinLed(), 0,'N');      //--Пин LED  на плате; 
  RT_HW_PIN_DIR_ID      idPinTest(RT_HW_Base.getPinTest(),0,'N');      //--Пин Test на плате; 
  bool blinkSR05; bool SR05_ok=0; int16_t SR05_LenMcs=0; int16_t SR05_LenCm=0;
  uint32_t vSpeedMCUF0;  uint16_t vspeedMCUF0; RT_HW_FILTER_RING_AVERAGE<uint32_t,5> filterSpeed0;    //--Быстродействие, быстродействие/1000, фильтр CORE 0;
//=================================================================================================
//                              Сенсор HC-SR04,HC-SR05 и др.
//==================================================================================================
  RT_HW_SR05            devSR05(RT_HW_Base.getPinSR05());
  RT_HW_DIRECT_TASK_P   dirSR05(5);
  #include "Lcd1.hpp"                   //--Lcd1 16x2,i2c,0x27; 
//-------------------------------------------------------------------------------------------------

  
//------------------------------------------------------------------------------------------------- 
//                      Обработчик прерываний
//-------------------------------------------------------------------------------------------------
  void RT_HW_IRAM_ATTR RT_HW_IRQ_handler_devSR05(){          
    if(devSR05.state==2){if( RT_HW_Base.pinDigitalRead(devSR05.idPin)){devSR05.timeBegin=micros(); devSR05.state=3;}}
    if(devSR05.state==3){if(!RT_HW_Base.pinDigitalRead(devSR05.idPin)){devSR05.timeEnd  =micros(); devSR05.state=4;}}       
  };
//=================================================================================================
void setup() {
  attachInterrupt(devSR05.numIRQ, RT_HW_IRQ_handler_devSR05,CHANGE);
  detachInterrupt(devSR05.numIRQ);
}
//=================================================================================================
void loop() {
  RT_HW_Base.sheduler();
//================================================================================================= 
//                                    1.6. Обработка секундных событий
//=================================================================================================
  if(RT_HW_Base.shed.eventSec){                                 
     vSpeedMCUF0=filterSpeed0.filtered(RT_HW_Base.shed.cycle);  //  кол-во циклов в сек      с фильтром CORE0;  
     vspeedMCUF0=round(((float)vSpeedMCUF0)/1000);              //  кол-во циклов в сек/1000 с фильтром CORE0;
  }
//-------------------------------------------------------------------------------------------------
  if(RT_HW_Base.shed.quick.num==1){
     RT_HW_console.begin();
     RT_HW_Base.pinDigitalWrite(idPinLed,RT_HW_Base.shed.blink500);     //--Вывод  на пин LED;   
  }
//-------------------------------------------------------------------------------------------------
  if(RT_HW_Base.shed.slow.num==1){
     RT_HW_console.outTest(String(F("Speed MCU")), RT_HW_Base.getShedSpeed(),';');  //--Вывод быстродействия;  
     RT_HW_console.outTest(String(F(" err")), devSR05.codeErr,';','U');             //--Вывод кода ошибки;
     RT_HW_console.outTest(String(F(" pins->echo")),devSR05.pinEcho,',','A');       //--Вывод пина Echo;
     RT_HW_console.outTest(String(F("trig")),       devSR05.pinTrig,',','A');        //--Вывод пина Trig; 
     RT_HW_console.outTest(String(F("test")), RT_HW_Base.getPinTest(),';','A');     //--Вывод пина Trig; 
     RT_HW_console.outTest(String(F(" Len->mcs")),  devSR05.getLenMcs(),',','U');  //--Вывод длины(mcs);
     RT_HW_console.outTest(String(F("cm")),         devSR05.getLenCm(),',','U'); //--Вывод длины(см);      
     RT_HW_console.outTest(String(F(" cntOk")),     devSR05.cntOk,';','U');         //--Вывод пина Trig; 
     RT_HW_console.outTest(String(F(" cntErr")),    devSR05.cntErr,';','U');        //--Вывод длительности;                  
     RT_HW_console.outCR();          
  }
//-------------------------------------------------------------------------------------------------
  if(RT_HW_Base.shed.frdm.num==10){
     devSR05.setTempAir((int16_t)21);   //--Корректировка температуры воздуха (по умолчанию +23гр.С);
     dirSR05.direct(100,1);             //--Формирование команды периодического запуска;
     devSR05.direct(dirSR05.run);     //--Измерение по команде запуска;
     if(devSR05.state==1){
        attachInterrupt(devSR05.numIRQ, RT_HW_IRQ_handler_devSR05,CHANGE); devSR05.state=2; //--Запуск прерываний от SR05;
     }
     if(devSR05.getFresh()){
      SR05_ok=devSR05.getOk();
      SR05_LenMcs=devSR05.getLenMcs();
      SR05_LenCm=devSR05.getLenCm();
      blinkSR05=!blinkSR05; RT_HW_Base.pinDigitalWrite(idPinTest,blinkSR05);   //--Мерцание после измерения;
     }           
  }
//-------------------------------------------------------------------------------------------------
  if(RT_HW_Base.shed.frdm.num==20){
    Lcd1();
  }
  
//-------------------------------------------------------------------------------------------------
}
