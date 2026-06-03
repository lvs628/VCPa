#include "stdafx.h"
#include "FCrosswalk.h"
#include "WebLightState.h"

// Переменные для веб-интерфейса
extern WebLightsState webState;

LArc TBL_Crosswalk[] = {
    LArc("R",   "G","--",	"y2y3y5y8"),    // Red      - 20sec
    LArc("G",	"R1","--",	"y1y4y6"),      // Green    - 10 sec
    LArc("R1",	"R","--",	"y2y3y7"),		// Red      - 25 sec
    LArc()
};

FCrosswalk::FCrosswalk(string strNam, LArc *pTBL):
    LFsaAppl(pTBL, strNam, nullptr)
{
    TimeMs = 0;
}

FCrosswalk::~FCrosswalk(void) { }

bool FCrosswalk::FCreationOfLinksForVariables() {
    pVarRed = CreateLocVar("bRed", CLocVar::vtBool, "");
    pVarGreen = CreateLocVar("bGreen", CLocVar::vtBool, "");
    return true;
}

void FCrosswalk::y1() { 
    manualSetPedColor("red", false);
    pVarRed->SetDataSrc(nullptr, 0.0); 
}    // R-0
void FCrosswalk::y2() { 
    manualSetPedColor("red", true);
    pVarRed->SetDataSrc(nullptr, 1.0); 
//    Serial.printf("%s:%s\n", FGetNameVarFSA().c_str(),"🔴");
}    // R=1
void FCrosswalk::y3() { 
    manualSetPedColor("green", false);
    pVarGreen->SetDataSrc(nullptr, 0.0); }  // G=0
void FCrosswalk::y4() { 
    manualSetPedColor("green", true);
    pVarGreen->SetDataSrc(nullptr, 1.0); 
//    Serial.printf("%s:%s\n", FGetNameVarFSA().c_str(),"🟢");
}  // G=1
void FCrosswalk::y5() { FCreateDelay(20000); }  // 20 sec
void FCrosswalk::y6() { FCreateDelay(10000); }  // 10 sec
void FCrosswalk::y7() { FCreateDelay(25000); }  // 25 sec
void FCrosswalk::y8() { 
    if (TimeMs>0) {
    unsigned long ttt = millis();
    TimeMs = ttt - TimeMs;
    Serial.printf("Time(%s)=%d\n", FGetNameVarFSA().c_str(), TimeMs);
    TimeMs = millis();
    }
    else {
        TimeMs = millis();
    }
//    qDebug()<<"Time("<<FGetNameVarFSA().c_str()<<")="<<formatTime(TimeMs);
}
/*
String FCrosswalk::formatTime(qint64 milliseconds)
{
    qint64 totalSeconds = milliseconds / 1000;
    qint64 minutes = totalSeconds / 60;
    qint64 seconds = totalSeconds % 60;
    qint64 ms = milliseconds % 1000;

    QString qstr = QString("%1:%2.%3")
        .arg(minutes, 2, 10, QLatin1Char('0'))
        .arg(seconds, 2, 10, QLatin1Char('0'))
        .arg(ms, 3, 10, QLatin1Char('0'));

//    if (pCVarFSA->pVFsaDialog) {
//        static_cast<CDlgCrosswalk*>(pCVarFSA->pVFsaDialog)->ViewTime(qstr);
//    }
    return qstr;
}
*/
void FCrosswalk::manualSetPedColor(const String& color, bool state)
{
    autoMode = false;
    
    if (color == "red") {
        setRed(state);
        webState.ped_red = state;
//        Serial.print("C++ MANUAL: PED RED -> ");
//        Serial.println(state ? "ON" : "OFF");
    } else if (color == "green") {
        setGreen(state);
        webState.ped_green = state;
//        Serial.print("C++ MANUAL: PED GREEN -> ");
//        Serial.println(state ? "ON" : "OFF");
    }
    
    webState.ped_blinking = false;
}
