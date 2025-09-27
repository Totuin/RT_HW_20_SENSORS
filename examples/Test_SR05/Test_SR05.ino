//=================================================================================================
//
//                        Тест ультразвукового  дальномера типа HC-SR04,HC-SR05
//                                          (по прерыванию)
//
//=================================================================================================
  
  #include "RT_HW_BASE.h"  
  #include "RT_HW_CONSOLE.h"
  #include "RT_HW_SR05.h"
//=================================================================================================
  RT_HW_PIN_DIR_ID      idPinLed (RT_HW_Base.getPinLed(), 0,'N');      //--Пин LED  на плате; 
  RT_HW_PIN_DIR_ID      idPinTest(RT_HW_Base.getPinTest(),0,'N');      //--Пин Test на плате; 
  bool blinkSR05;
//=================================================================================================
//                              Сенсор HC-SR04,HC-SR05 и др.
//==================================================================================================
  RT_HW_SR05            devSR05(RT_HW_Base.getPinSR05());
  RT_HW_DIRECT_TASK_P   dirSR05_P(5);
//------------------------------------------------------------------------------------------------- 
//                      Обработчик прерываний
//-------------------------------------------------------------------------------------------------
  void RT_HW_IRAM_ATTR RT_HW_IRQ_SR05_handler(){          
    if(devSR05.state==2){if( RT_HW_Base.pinDigitalRead(devSR05.idPin)){devSR05.timeBegin=micros(); devSR05.state=3;}}
    if(devSR05.state==3){if(!RT_HW_Base.pinDigitalRead(devSR05.idPin)){devSR05.timeEnd  =micros(); devSR05.state=4;}}       
  };
//=================================================================================================
void setup() {
  attachInterrupt(devSR05.numIRQ, RT_HW_IRQ_SR05_handler,CHANGE);
  detachInterrupt(devSR05.numIRQ);
}
//=================================================================================================
void loop() {
//  devSR05.direct(run);
  RT_HW_Base.sheduler();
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
     RT_HW_console.outTest(String(F("trig")),      devSR05.pinTrig,',','A');        //--Вывод пина Trig; 
     RT_HW_console.outTest(String(F("test")), RT_HW_Base.getPinTest(),';','A');     //--Вывод пина Trig; 
     RT_HW_console.outTest(String(F(" Len->mcs")),  devSR05.echoMcs,',','U');                    //--Вывод длины(mcs);
     RT_HW_console.outTest(String(F("cm")),         devSR05.echoMcs/RT_HW_SR05_CmToMcs,',','U'); //--Вывод длины(см);      
     RT_HW_console.outTest(String(F(" cntOk")),     devSR05.cntOk,';','U');         //--Вывод пина Trig; 
     RT_HW_console.outTest(String(F(" cntErr")),    devSR05.cntErr,';','U');        //--Вывод длительности;                  
     RT_HW_console.outCR();          
  }
//-------------------------------------------------------------------------------------------------
  if(RT_HW_Base.shed.frdm.num==10){
     devSR05.setTempAir(21);        //--Корректировка температуры воздуха (по умолчанию +23гр.С);
     dirSR05_P.direct(100,1);       //--Формирование команды периодического запуска;
     devSR05.direct(dirSR05_P.run); //--Измерение по команде запуска;
     if(devSR05.state==1){
      attachInterrupt(devSR05.numIRQ, RT_HW_IRQ_SR05_handler,CHANGE); devSR05.state=2; //--Запуск прерываний от SR05;
     }
     if(devSR05.fresh){
      blinkSR05=!blinkSR05; RT_HW_Base.pinDigitalWrite(idPinTest,blinkSR05);   //--Мерцание после измерения;
     }           
  }
//-------------------------------------------------------------------------------------------------
}
