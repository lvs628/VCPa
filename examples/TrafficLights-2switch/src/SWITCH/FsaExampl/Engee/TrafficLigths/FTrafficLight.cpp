#include "Config.h"
#include "FTrafficLight.h"

FTrafficLight::FTrafficLight(String strNam):
    LFsaAppl(strNam)
{
}

FTrafficLight::~FTrafficLight(void)
{
}

void manualSetPreset(const String& light, const String& preset);
void manualSetCar1Color(const String& color, bool state);
void manualSetCar2Color(const String& color, bool state);
void FTrafficLight::y1() { 
    String str = StrName;
    if (str == "LightEasy_1") manualSetCar1Color("red", false);
    else manualSetCar2Color("red", false);
    pVarRed = false; 
}
void FTrafficLight::y2() { 
    String str = StrName;
    if (str == "LightEasy_1") manualSetCar1Color("red", true);
    else manualSetCar2Color("red", true);
    pVarRed = true; 
}
void FTrafficLight::y3() { 
    String str = StrName;
    if (str == "LightEasy_1") manualSetCar1Color("yellow", false);
    else manualSetCar2Color("yellow", false);
    pVarYellow = false; 
}
void FTrafficLight::y4() { 
    String str = StrName;
    if (str == "LightEasy_1") manualSetCar1Color("yellow", true);
    else manualSetCar2Color("yellow", true);
    pVarYellow= true; 
}
void FTrafficLight::y5() { 
    String str = StrName;
    if (str == "LightEasy_1") manualSetCar1Color("green", false);
    else manualSetCar2Color("green", false);
    pVarGreen = false; 
}
void FTrafficLight::y6() { 
    String str = StrName;
    if (str == "LightEasy_1") manualSetCar1Color("green", true);
    else manualSetCar2Color("green", true);
    pVarGreen = true; 
}

void FTrafficLight::y7() { delay(30000); }   // 30 sec
void FTrafficLight::y8() { delay(5000); }    // 5 sec
void FTrafficLight::y9() { delay(10000); }   // 10 sec
void FTrafficLight::y10() { delay(1000); }   // 1 sec
void FTrafficLight::y15() { }
void FTrafficLight::y16() { }
