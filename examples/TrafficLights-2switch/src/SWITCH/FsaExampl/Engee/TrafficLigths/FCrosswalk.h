#ifndef FCROSSWALK_H
#define FCROSSWALK_H


#include <LFsaAppl.h>

class FCrosswalk : public LFsaAppl
{
private:
    int pinRed;
    int pinGreen;
    bool isPedestrian;
    
    bool redState;
    bool greenState;
    
    // Указатели на переменные для веб-интерфейса
    bool* webRedState;
    bool* webGreenState;
    bool* webBlinkingState;
    
public:
    FCrosswalk(String strNam);
    virtual ~FCrosswalk(void);
    bool pVarRed;
    bool pVarGreen;

    unsigned long TimeMs;
 // Обновление физических пинов в соответствии с текущими состояниями
    void updatePins() {
        if (pinRed != -1) digitalWrite(pinRed, redState ? HIGH : LOW);
        if (pinGreen != -1) digitalWrite(pinGreen, greenState ? HIGH : LOW);
    }
    // Установка/сброс отдельных цветов
    void setRed(bool on) {
        redState = on;
        updatePins();
    }
    
    void setGreen(bool on) {
        greenState = on;
        updatePins();
    }
    
    // Установка предопределенных комбинаций
    void setRedOnly() {
        redState = true;
        greenState = false;
        updatePins();
    }
    
    void setGreenOnly() {
        redState = false;
        greenState = true;
        updatePins();
    }
    
    void setRedYellow() {
        if (isPedestrian) return;
        redState = true;
        greenState = false;
        updatePins();
    }
    
    void setAllOff() {
        redState = false;
        greenState = false;
        updatePins();
    }
    
    void setAllOn() {
        redState = true;
        greenState = true;
        updatePins();
    }
    
    // Получение текущих состояний
    bool isRedOn() { return redState; }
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
    void manualSetPedColor(const String& color, bool state);

protected:
    void y1(); void y2(); void y3(); void y4(); void y5(); void y6(); void y7();
    void y8();
private:
    bool autoMode{false};
};

#endif // FCROSSWALK_H
