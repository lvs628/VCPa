#ifndef FTRAFFICLIGHT_H
#define FTRAFFICLIGHT_H


#include "lfsaappl.h"

extern LArc TBL_TrafficLight[];
class FTrafficLight :
    public LFsaAppl
{
private:
    int pinRed;
    int pinYellow;
    int pinGreen;
    bool isPedestrian;
    
    bool redState;
    bool yellowState;
    bool greenState;
    
    // Указатели на переменные для веб-интерфейса
    bool* webRedState;
    bool* webYellowState;
    bool* webGreenState;
    bool* webBlinkingState;
    
public:
    LFsaAppl* Create(CVarFSA *pCVF) { return new FTrafficLight(nameFsa); }
    bool FCreationOfLinksForVariables();
    FTrafficLight(string strNam, LArc *pTBL=TBL_TrafficLight);
    virtual ~FTrafficLight(void);
    CVar    *pVarRed;
    CVar    *pVarYellow;
    CVar    *pVarGreen;
    CVar    *pVarStrInitColor;
    // Обновление физических пинов в соответствии с текущими состояниями
    void updatePins() {
        if (pinRed != -1) digitalWrite(pinRed, redState ? HIGH : LOW);
        if (pinYellow != -1) digitalWrite(pinYellow, yellowState ? HIGH : LOW);
        if (pinGreen != -1) digitalWrite(pinGreen, greenState ? HIGH : LOW);
    }
    // Установка/сброс отдельных цветов
    void setRed(bool on) {
        redState = on;
        updatePins();
    }
    
    void setYellow(bool on) {
        if (isPedestrian) return;
        yellowState = on;
        updatePins();
    }
    
    void setGreen(bool on) {
        greenState = on;
        updatePins();
    }
    
    // Установка предопределенных комбинаций
    void setRedOnly() {
        redState = true;
        yellowState = false;
        greenState = false;
        updatePins();
    }
    
    void setYellowOnly() {
        if (isPedestrian) return;
        redState = false;
        yellowState = true;
        greenState = false;
        updatePins();
    }
    
    void setGreenOnly() {
        redState = false;
        yellowState = false;
        greenState = true;
        updatePins();
    }
    
    void setRedYellow() {
        if (isPedestrian) return;
        redState = true;
        yellowState = true;
        greenState = false;
        updatePins();
    }
    
    void setAllOff() {
        redState = false;
        yellowState = false;
        greenState = false;
        updatePins();
    }
    
    void setAllOn() {
        redState = true;
        yellowState = true;
        greenState = true;
        updatePins();
    }
    
    // Получение текущих состояний
    bool isRedOn() { return redState; }
    bool isYellowOn() { return yellowState; }
    bool isGreenOn() { return greenState; }
    
    // Специальные методы для пешеходного
    void setPedestrianRed() {
        redState = true;
        greenState = false;
        updatePins();
    }
    
    void setPedestrianGreen() {
        redState = false;
        greenState = true;
        updatePins();
    }
    
    void setPedestrianBlinking(bool state) {
        greenState = state;
        redState = false;
        if (webBlinkingState) *webBlinkingState = true;
        updatePins();
        if (webBlinkingState && !state) *webBlinkingState = false;
    }
    void manualSetCarColor(const String& color, bool state);
protected:
    int x1(); int x2(); int x3(); int x12();
    void y1(); void y2(); void y3(); void y4(); void y5(); void y6();
    void y7(); void y8(); void y9(); void y10();
    void y15(); void y16();
    void y12();
private:
    bool autoMode{false};

};

#endif // FTRAFFICLIGHT_H
