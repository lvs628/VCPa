#include "stdafx.h"
#include "FTrafficLight.h"

LArc TBL_TrafficLight[] = {
    LArc("st",		"R","x1",	"--"),
    LArc("st",		"Y","x2",	"--"),
    LArc("st",		"G","x3",	"--"),

    LArc("R",		"RY","--",	"y2y3y5y7"),	//R=1, 30sec
    LArc("RY",		"G","--",	"y4y8"),    	//G=1, Y=1, 5 sec
    LArc("G",		"G0","--",	"y1y3y6y9"),	//G=1, 10 sec
    LArc("G0",		"G1","--",	"y5y10"),		//G=0, 1 sec
    LArc("G1",		"G01","--",	"y6y10"),		//G=1, 1 sec
    LArc("G01",		"G10","--",	"y5y10"),		//G=0, 1 sec
    LArc("G10",		"G02","--",	"y6y10"),		//G=1, 1 sec
    LArc("G02",		"Y","--",	"y5y10"),		//G=0, 1 sec
    LArc("Y",		"R","--",	"y1y4y5y8"),	//Y=1, 5 sec

    LArc()
};

FTrafficLight::FTrafficLight(string strNam, LArc *pTBL):
    LFsaAppl(pTBL, strNam, nullptr)
{
}

FTrafficLight::~FTrafficLight(void)
{
}

bool FTrafficLight::FCreationOfLinksForVariables() {
    pVarRed = CreateLocVar("bRed", CLocVar::vtBool, "");
    pVarYellow = CreateLocVar("bYellow", CLocVar::vtBool, "");
    pVarGreen = CreateLocVar("bGreen", CLocVar::vtBool, "");
    pVarStrInitColor = CreateLocVar("nInitColor", CLocVar::vtString, "", true, "Red");
    return true;
}

int FTrafficLight::x1() { return pVarStrInitColor->strGetDataSrc() == "Red"; }
int FTrafficLight::x2() { return pVarStrInitColor->strGetDataSrc() == "Yellow"; }
int FTrafficLight::x3() { return pVarStrInitColor->strGetDataSrc() == "Green"; }
int FTrafficLight::x12() { return true; }
void manualSetPreset(const String& light, const String& preset);
void manualSetCar1Color(const String& color, bool state);
void manualSetCar2Color(const String& color, bool state);
void FTrafficLight::y1() { 
    String str = FGetNameVarFSA().c_str();
    if (str == "LightEasy_1")
        manualSetCar1Color("red", false);
    else
        manualSetCar2Color("red", false);
//    manualSetPreset("car1", "red_yellow");
    pVarRed->SetDataSrc(nullptr, 0.0); 
//    pVarRed->UpdateVariable();
//    Serial.printf("%s:Red(%n)", FGetNameProcess().c_str(), pVarRed->GetDataSrc());
//    Serial.printf("%s:y1;", FGetNameProcess().c_str());
}
void FTrafficLight::y2() { 
    String str = FGetNameVarFSA().c_str();
    if (str == "LightEasy_1")
        manualSetCar1Color("red", true);
    else
        manualSetCar2Color("red", true);
    pVarRed->SetDataSrc(nullptr, 1.0); 
//    Serial.printf("%s:%s\n", FGetNameVarFSA().c_str(),"🔴");
//    pVarRed->UpdateVariable();
//    Serial.printf("%s:Red(%n)", FGetNameProcess().c_str(), pVarRed->GetDataSrc());
//    Serial.printf("%s:y2;", FGetNameProcess().c_str());
}
void FTrafficLight::y3() { 
    String str = FGetNameVarFSA().c_str();
    if (str == "LightEasy_1")
        manualSetCar1Color("yellow", false);
    else
        manualSetCar2Color("yellow", false);
    pVarYellow->SetDataSrc(nullptr, 0.0); 
//    pVarRed->UpdateVariable();
//    Serial.printf("%s:Yellow(%n)", FGetNameProcess().c_str(), pVarYellow->GetDataSrc());
//    Serial.printf("%s:y3;", FGetNameProcess().c_str());
}
void FTrafficLight::y4() { 
    String str = FGetNameVarFSA().c_str();
    if (str == "LightEasy_1")
        manualSetCar1Color("yellow", true);
    else
        manualSetCar2Color("yellow", true);
//    manualSetPreset("car1", "yellow_only");
    pVarYellow->SetDataSrc(nullptr, 1.0); 
//    Serial.printf("%s:%s\n", FGetNameVarFSA().c_str(),"🟡");
//    pVarYellow->UpdateVariable();
//    Serial.printf("%s:Yellow(%n)", FGetNameProcess().c_str(), pVarYellow->GetDataSrc());
//    Serial.printf("%s:y4;", FGetNameProcess().c_str());
}
void FTrafficLight::y5() { 
    String str = FGetNameVarFSA().c_str();
    if (str == "LightEasy_1")
        manualSetCar1Color("green", false);
    else
        manualSetCar2Color("green", false);
    pVarGreen->SetDataSrc(nullptr, 0.0); 
//    pVarGreen->UpdateVariable();
//    Serial.printf("%s:Green(%n)", FGetNameProcess().c_str(), pVarGreen->GetDataSrc());
//    Serial.printf("%s:y5;", FGetNameProcess().c_str());
}
void FTrafficLight::y6() { 
    String str = FGetNameVarFSA().c_str();
    if (str == "LightEasy_1")
        manualSetCar1Color("green", true);
    else
        manualSetCar2Color("green", true);
    pVarGreen->SetDataSrc(nullptr, 1.0); 
//    Serial.printf("%s:%s\n", FGetNameVarFSA().c_str(),"🟢");
//    pVarGreen->UpdateVariable();
//    Serial.printf("%s:Green(%n)", FGetNameProcess().c_str(), pVarGreen->GetDataSrc());
//    Serial.printf("%s:y6;", FGetNameProcess().c_str());
}

void FTrafficLight::y7() { FCreateDelay(30000); }   // 30 sec
void FTrafficLight::y8() { FCreateDelay(5000); }    // 5 sec
void FTrafficLight::y9() { FCreateDelay(10000); }   // 10 sec
void FTrafficLight::y10() { FCreateDelay(1000); }   // 1 sec
void FTrafficLight::y12() { FInit(); }
void FTrafficLight::y15() { }
void FTrafficLight::y16() { }

void FTrafficLight::manualSetCarColor(const String& color, bool state) 
{
    autoMode = false;
    
    if (color == "red") {
        setRed(state);
//        Serial.print("C++ MANUAL: CAR1 RED -> ");
//        Serial.println(state ? "ON" : "OFF");
    } else if (color == "yellow") {
        setYellow(state);
//        Serial.print("C++ MANUAL: CAR1 YELLOW -> ");
//        Serial.println(state ? "ON" : "OFF");
    } else if (color == "green") {
        setGreen(state);
//        Serial.print("C++ MANUAL: CAR1 GREEN -> ");
//        Serial.println(state ? "ON" : "OFF");
    }
}
