#include "Config.h"
#include "FCrosswalk.h"
#include "WebLightState.h"
// Переменные для веб-интерфейса
extern WebLightsState webState;

FCrosswalk::FCrosswalk(String strNam):
    LFsaAppl(strNam)
{
    TimeMs = 0;
}

FCrosswalk::~FCrosswalk(void) { }

void FCrosswalk::y1() { 
    manualSetPedColor("red", false);
    pVarRed = false; 
}    // R-0
void FCrosswalk::y2() { 
    manualSetPedColor("red", true);
    pVarRed = true; 
//    Serial.printf("%s:%s\n", StrName,"🔴");
}    // R=1
void FCrosswalk::y3() { 
    manualSetPedColor("green", false);
    pVarGreen = false; }  // G=0
void FCrosswalk::y4() { 
    manualSetPedColor("green", true);
    pVarGreen = true; 
//    Serial.printf("%s:%s\n", StrName,"🟢");
}  // G=1
void FCrosswalk::y5() { delay(20000); }  // 20 sec
void FCrosswalk::y6() { delay(10000); }  // 10 sec
void FCrosswalk::y7() { delay(25000); }  // 25 sec
void FCrosswalk::y8() { 
    if (TimeMs>0) {
        TimeMs = millis() - TimeMs;
        Serial.printf("Time(%s)=%d\n", StrName, TimeMs);
        TimeMs = millis();
    }
    else TimeMs = millis();
}

void FCrosswalk::manualSetPedColor(const String& color, bool state)
{
    autoMode = false;
    if (color == "red") {
        setRed(state);
        webState.ped_red = state;
    } else if (color == "green") {
        setGreen(state);
        webState.ped_green = state;
    }
    webState.ped_blinking = false;
}
