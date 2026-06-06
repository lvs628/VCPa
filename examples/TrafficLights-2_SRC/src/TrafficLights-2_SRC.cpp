#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

// Настройки WiFi - ЗАМЕНИТЕ НА ВАШИ
const char* ssid = "Your_SSID";
const char* password = "Your_PASSWORD";

// Определение пинов для светофоров
#define CAR1_RED    2
#define CAR1_YELLOW 4
#define CAR1_GREEN  5

#define CAR2_RED    18
#define CAR2_YELLOW 19
#define CAR2_GREEN  21

#define PED_RED     22
#define PED_GREEN   23

// Состояния потоков для автоматического режима
enum FlowState {
    STATE_RED,
    STATE_RED_YELLOW,
    STATE_GREEN,
    STATE_BLINKING,
    STATE_YELLOW
};

// Класс для независимого управления светофором с синхронизацией для веб-интерфейса
class TrafficLight {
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
    TrafficLight(int red, int yellow, int green, bool pedestrian = false) 
        : pinRed(red), pinYellow(yellow), pinGreen(green), isPedestrian(pedestrian) {
        
        if (pinRed != -1) pinMode(pinRed, OUTPUT);
        if (pinYellow != -1) pinMode(pinYellow, OUTPUT);
        if (pinGreen != -1) pinMode(pinGreen, OUTPUT);
        
        redState = false;
        yellowState = false;
        greenState = false;
        
        // Инициализация указателей
        webRedState = nullptr;
        webYellowState = nullptr;
        webGreenState = nullptr;
        webBlinkingState = nullptr;
        
        updatePins();
    }
    
    // Регистрация переменных для веб-интерфейса
    void registerWebStates(bool* red, bool* yellow, bool* green, bool* blinking) {
        webRedState = red;
        webYellowState = yellow;
        webGreenState = green;
        webBlinkingState = blinking;
        updateWebStates();
    }
    
    // Обновление веб-переменных в соответствии с текущим состоянием
    void updateWebStates() {
        if (webRedState) *webRedState = redState;
        if (webYellowState) *webYellowState = yellowState;
        if (webGreenState) *webGreenState = greenState;
        if (webBlinkingState) *webBlinkingState = false; // Blinking обрабатывается отдельно
    }
    
    void updatePins() {
        if (pinRed != -1) digitalWrite(pinRed, redState ? HIGH : LOW);
        if (pinYellow != -1) digitalWrite(pinYellow, yellowState ? HIGH : LOW);
        if (pinGreen != -1) digitalWrite(pinGreen, greenState ? HIGH : LOW);
        updateWebStates();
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
};

// Глобальные объекты светофоров
TrafficLight car1(CAR1_RED, CAR1_YELLOW, CAR1_GREEN, false);
TrafficLight car2(CAR2_RED, CAR2_YELLOW, CAR2_GREEN, false);
TrafficLight pedestrian(PED_RED, PED_GREEN, -1, true);

// Переменные для веб-интерфейса
struct WebLightsState {
    bool car1_red = false;
    bool car1_yellow = false;
    bool car1_green = false;
    bool car1_blinking = false;
    
    bool car2_red = false;
    bool car2_yellow = false;
    bool car2_green = false;
    bool car2_blinking = false;
    
    bool ped_red = false;
    bool ped_green = false;
    bool ped_blinking = false;
} webState;

// Текущие состояния для автоматического режима
FlowState car1AutoState = STATE_RED;
FlowState car2AutoState = STATE_RED;
FlowState pedAutoState = STATE_RED;

unsigned long stateStartTime = 0;
unsigned long lastBlinkTime = 0;
bool blinkState = false;
bool autoMode = true;

WebServer server(80);

// Данные для веб-интерфейса
struct {
    long car1Remaining = 0;
    long car2Remaining = 0;
    long pedRemaining = 0;
} timers;

// ==================== ФУНКЦИИ УПРАВЛЕНИЯ ИЗ C++ (С СИНХРОНИЗАЦИЕЙ) ====================

void setCar1AutoState(FlowState state);
void setCar2AutoState(FlowState state);
// Функции для управления светофорами из кода C++ с обновлением веб-интерфейса
void manualSetCar1Color(const String& color, bool state) {
    autoMode = false;
    
    if (color == "red") {
        car1.setRed(state);
        webState.car1_red = state;
        Serial.print("C++ MANUAL: CAR1 RED -> ");
        Serial.println(state ? "ON" : "OFF");
    } else if (color == "yellow") {
        car1.setYellow(state);
        webState.car1_yellow = state;
        Serial.print("C++ MANUAL: CAR1 YELLOW -> ");
        Serial.println(state ? "ON" : "OFF");
    } else if (color == "green") {
        car1.setGreen(state);
        webState.car1_green = state;
        Serial.print("C++ MANUAL: CAR1 GREEN -> ");
        Serial.println(state ? "ON" : "OFF");
    }
    
    // Сброс blinking при ручном управлении
    webState.car1_blinking = false;
}

void manualSetCar2Color(const String& color, bool state) {
    autoMode = false;
    
    if (color == "red") {
        car2.setRed(state);
        webState.car2_red = state;
        Serial.print("C++ MANUAL: CAR2 RED -> ");
        Serial.println(state ? "ON" : "OFF");
    } else if (color == "yellow") {
        car2.setYellow(state);
        webState.car2_yellow = state;
        Serial.print("C++ MANUAL: CAR2 YELLOW -> ");
        Serial.println(state ? "ON" : "OFF");
    } else if (color == "green") {
        car2.setGreen(state);
        webState.car2_green = state;
        Serial.print("C++ MANUAL: CAR2 GREEN -> ");
        Serial.println(state ? "ON" : "OFF");
    }
    
    webState.car2_blinking = false;
}

void manualSetPedColor(const String& color, bool state) {
    autoMode = false;
    
    if (color == "red") {
        pedestrian.setRed(state);
        webState.ped_red = state;
        Serial.print("C++ MANUAL: PED RED -> ");
        Serial.println(state ? "ON" : "OFF");
    } else if (color == "green") {
        pedestrian.setGreen(state);
        webState.ped_green = state;
        Serial.print("C++ MANUAL: PED GREEN -> ");
        Serial.println(state ? "ON" : "OFF");
    }
    
    webState.ped_blinking = false;
}

// Функция для установки предустановленных комбинаций из C++
void manualSetPreset(const String& light, const String& preset) {
    autoMode = false;
    
    if (light == "car1") {
        if (preset == "off") {
            car1.setAllOff();
            webState.car1_red = webState.car1_yellow = webState.car1_green = false;
            Serial.println("C++ MANUAL: CAR1 ALL OFF");
        } else if (preset == "all_on") {
            car1.setAllOn();
            webState.car1_red = webState.car1_yellow = webState.car1_green = true;
            Serial.println("C++ MANUAL: CAR1 ALL ON");
        } else if (preset == "red_only") {
            car1.setRedOnly();
            webState.car1_red = true;
            webState.car1_yellow = webState.car1_green = false;
            Serial.println("C++ MANUAL: CAR1 ONLY RED");
        } else if (preset == "yellow_only") {
            car1.setYellowOnly();
            webState.car1_yellow = true;
            webState.car1_red = webState.car1_green = false;
            Serial.println("C++ MANUAL: CAR1 ONLY YELLOW");
        } else if (preset == "green_only") {
            car1.setGreenOnly();
            webState.car1_green = true;
            webState.car1_red = webState.car1_yellow = false;
            Serial.println("C++ MANUAL: CAR1 ONLY GREEN");
        } else if (preset == "red_yellow") {
            car1.setRedYellow();
            webState.car1_red = webState.car1_yellow = true;
            webState.car1_green = false;
            Serial.println("C++ MANUAL: CAR1 RED+YELLOW");
        }
        webState.car1_blinking = false;
    } 
    else if (light == "car2") {
        if (preset == "off") {
            car2.setAllOff();
            webState.car2_red = webState.car2_yellow = webState.car2_green = false;
            Serial.println("C++ MANUAL: CAR2 ALL OFF");
        } else if (preset == "all_on") {
            car2.setAllOn();
            webState.car2_red = webState.car2_yellow = webState.car2_green = true;
            Serial.println("C++ MANUAL: CAR2 ALL ON");
        } else if (preset == "red_only") {
            car2.setRedOnly();
            webState.car2_red = true;
            webState.car2_yellow = webState.car2_green = false;
            Serial.println("C++ MANUAL: CAR2 ONLY RED");
        } else if (preset == "yellow_only") {
            car2.setYellowOnly();
            webState.car2_yellow = true;
            webState.car2_red = webState.car2_green = false;
            Serial.println("C++ MANUAL: CAR2 ONLY YELLOW");
        } else if (preset == "green_only") {
            car2.setGreenOnly();
            webState.car2_green = true;
            webState.car2_red = webState.car2_yellow = false;
            Serial.println("C++ MANUAL: CAR2 ONLY GREEN");
        } else if (preset == "red_yellow") {
            car2.setRedYellow();
            webState.car2_red = webState.car2_yellow = true;
            webState.car2_green = false;
            Serial.println("C++ MANUAL: CAR2 RED+YELLOW");
        }
        webState.car2_blinking = false;
    }
    else if (light == "ped") {
        if (preset == "off") {
            pedestrian.setAllOff();
            webState.ped_red = webState.ped_green = false;
            Serial.println("C++ MANUAL: PED ALL OFF");
        } else if (preset == "red_only") {
            pedestrian.setPedestrianRed();
            webState.ped_red = true;
            webState.ped_green = false;
            Serial.println("C++ MANUAL: PED ONLY RED");
        } else if (preset == "green_only") {
            pedestrian.setPedestrianGreen();
            webState.ped_green = true;
            webState.ped_red = false;
            Serial.println("C++ MANUAL: PED ONLY GREEN");
        }
        webState.ped_blinking = false;
    }
}

// Функция для переключения цвета (toggle) из C++
void manualToggleColor(const String& light, const String& color) {
    autoMode = false;
    
    if (light == "car1") {
        if (color == "red") {
            bool newState = !car1.isRedOn();
            car1.setRed(newState);
            webState.car1_red = newState;
            Serial.print("C++ TOGGLE: CAR1 RED -> ");
            Serial.println(newState ? "ON" : "OFF");
        } else if (color == "yellow") {
            bool newState = !car1.isYellowOn();
            car1.setYellow(newState);
            webState.car1_yellow = newState;
            Serial.print("C++ TOGGLE: CAR1 YELLOW -> ");
            Serial.println(newState ? "ON" : "OFF");
        } else if (color == "green") {
            bool newState = !car1.isGreenOn();
            car1.setGreen(newState);
            webState.car1_green = newState;
            Serial.print("C++ TOGGLE: CAR1 GREEN -> ");
            Serial.println(newState ? "ON" : "OFF");
        }
        webState.car1_blinking = false;
    } 
    else if (light == "car2") {
        if (color == "red") {
            bool newState = !car2.isRedOn();
            car2.setRed(newState);
            webState.car2_red = newState;
            Serial.print("C++ TOGGLE: CAR2 RED -> ");
            Serial.println(newState ? "ON" : "OFF");
        } else if (color == "yellow") {
            bool newState = !car2.isYellowOn();
            car2.setYellow(newState);
            webState.car2_yellow = newState;
            Serial.print("C++ TOGGLE: CAR2 YELLOW -> ");
            Serial.println(newState ? "ON" : "OFF");
        } else if (color == "green") {
            bool newState = !car2.isGreenOn();
            car2.setGreen(newState);
            webState.car2_green = newState;
            Serial.print("C++ TOGGLE: CAR2 GREEN -> ");
            Serial.println(newState ? "ON" : "OFF");
        }
        webState.car2_blinking = false;
    } 
    else if (light == "ped") {
        if (color == "red") {
            bool newState = !pedestrian.isRedOn();
            pedestrian.setRed(newState);
            webState.ped_red = newState;
            Serial.print("C++ TOGGLE: PED RED -> ");
            Serial.println(newState ? "ON" : "OFF");
        } else if (color == "green") {
            bool newState = !pedestrian.isGreenOn();
            pedestrian.setGreen(newState);
            webState.ped_green = newState;
            Serial.print("C++ TOGGLE: PED GREEN -> ");
            Serial.println(newState ? "ON" : "OFF");
        }
        webState.ped_blinking = false;
    }
}

// Возврат в автоматический режим из C++
void returnToAutoMode() {
    autoMode = true;
    
    car1.setRedOnly();
    car2.setRedOnly();
    pedestrian.setPedestrianRed();
    
    // Обновляем веб-состояния
    webState.car1_red = true;
    webState.car1_yellow = false;
    webState.car1_green = false;
    webState.car1_blinking = false;
    
    webState.car2_red = true;
    webState.car2_yellow = false;
    webState.car2_green = false;
    webState.car2_blinking = false;
    
    webState.ped_red = true;
    webState.ped_green = false;
    webState.ped_blinking = false;
    
    car1AutoState = STATE_RED;
    car2AutoState = STATE_RED;
    pedAutoState = STATE_RED;
    
    delay(500);
    
    car1AutoState = STATE_RED_YELLOW;
    setCar1AutoState(car1AutoState);
    stateStartTime = millis();
    
    Serial.println("=== C++: SWITCHED TO AUTO MODE ===");
}

// ==================== АВТОМАТИЧЕСКИЙ РЕЖИМ ====================

void setCar1AutoState(FlowState state) {
    car1AutoState = state;
    switch(state) {
        case STATE_GREEN:
            car1.setGreenOnly();
            webState.car1_red = false;
            webState.car1_yellow = false;
            webState.car1_green = true;
            webState.car1_blinking = false;
            Serial.println("CAR1: 🟢 GREEN");
            break;
        case STATE_BLINKING:
            car1.setPedestrianBlinking(blinkState);
            webState.car1_red = false;
            webState.car1_yellow = false;
            webState.car1_green = blinkState;
            webState.car1_blinking = true;
            break;
        case STATE_YELLOW:
            car1.setYellowOnly();
            webState.car1_red = false;
            webState.car1_yellow = true;
            webState.car1_green = false;
            webState.car1_blinking = false;
            Serial.println("CAR1: 🟡 YELLOW");
            break;
        case STATE_RED_YELLOW:
            car1.setRedYellow();
            webState.car1_red = true;
            webState.car1_yellow = true;
            webState.car1_green = false;
            webState.car1_blinking = false;
            Serial.println("CAR1: 🔴🟡 RED+YELLOW");
            break;
        case STATE_RED:
            car1.setRedOnly();
            webState.car1_red = true;
            webState.car1_yellow = false;
            webState.car1_green = false;
            webState.car1_blinking = false;
            Serial.println("CAR1: 🔴 RED");
            break;
    }
}

void setCar2AutoState(FlowState state) {
    car2AutoState = state;
    switch(state) {
        case STATE_GREEN:
            car2.setGreenOnly();
            webState.car2_red = false;
            webState.car2_yellow = false;
            webState.car2_green = true;
            webState.car2_blinking = false;
            Serial.println("CAR2: 🟢 GREEN");
            break;
        case STATE_BLINKING:
            car2.setPedestrianBlinking(blinkState);
            webState.car2_red = false;
            webState.car2_yellow = false;
            webState.car2_green = blinkState;
            webState.car2_blinking = true;
            break;
        case STATE_YELLOW:
            car2.setYellowOnly();
            webState.car2_red = false;
            webState.car2_yellow = true;
            webState.car2_green = false;
            webState.car2_blinking = false;
            Serial.println("CAR2: 🟡 YELLOW");
            break;
        case STATE_RED_YELLOW:
            car2.setRedYellow();
            webState.car2_red = true;
            webState.car2_yellow = true;
            webState.car2_green = false;
            webState.car2_blinking = false;
            Serial.println("CAR2: 🔴🟡 RED+YELLOW");
            break;
        case STATE_RED:
            car2.setRedOnly();
            webState.car2_red = true;
            webState.car2_yellow = false;
            webState.car2_green = false;
            webState.car2_blinking = false;
            Serial.println("CAR2: 🔴 RED");
            break;
    }
}

void setPedAutoState(FlowState state) {
    pedAutoState = state;
    switch(state) {
        case STATE_GREEN:
            pedestrian.setPedestrianGreen();
            webState.ped_red = false;
            webState.ped_green = true;
            webState.ped_blinking = false;
            Serial.println("PED: 🟢 GREEN");
            break;
        case STATE_BLINKING:
            pedestrian.setPedestrianBlinking(blinkState);
            webState.ped_red = false;
            webState.ped_green = blinkState;
            webState.ped_blinking = true;
            break;
        case STATE_RED:
            pedestrian.setPedestrianRed();
            webState.ped_red = true;
            webState.ped_green = false;
            webState.ped_blinking = false;
            Serial.println("PED: 🔴 RED");
            break;
        default:
            pedestrian.setPedestrianRed();
            webState.ped_red = true;
            webState.ped_green = false;
            webState.ped_blinking = false;
            break;
    }
}

void updateTimers() {
    unsigned long now = millis();
    unsigned long elapsed = now - stateStartTime;
    
    if (elapsed > 20000) elapsed = 0;
    
    if (car1AutoState == STATE_GREEN) {
        timers.car1Remaining = (elapsed >= 10000) ? 0 : (10000 - elapsed);
    } else if (car1AutoState == STATE_BLINKING) {
        timers.car1Remaining = (elapsed >= 3000) ? 0 : (3000 - elapsed);
    } else if (car1AutoState == STATE_YELLOW) {
        timers.car1Remaining = (elapsed >= 5000) ? 0 : (5000 - elapsed);
    } else if (car1AutoState == STATE_RED_YELLOW) {
        timers.car1Remaining = (elapsed >= 5000) ? 0 : (5000 - elapsed);
    } else {
        timers.car1Remaining = 0;
    }
    
    if (car2AutoState == STATE_GREEN) {
        timers.car2Remaining = (elapsed >= 10000) ? 0 : (10000 - elapsed);
    } else if (car2AutoState == STATE_BLINKING) {
        timers.car2Remaining = (elapsed >= 3000) ? 0 : (3000 - elapsed);
    } else if (car2AutoState == STATE_YELLOW) {
        timers.car2Remaining = (elapsed >= 5000) ? 0 : (5000 - elapsed);
    } else if (car2AutoState == STATE_RED_YELLOW) {
        timers.car2Remaining = (elapsed >= 5000) ? 0 : (5000 - elapsed);
    } else {
        timers.car2Remaining = 0;
    }
    
    if (pedAutoState == STATE_GREEN) {
        timers.pedRemaining = (elapsed >= 10000) ? 0 : (10000 - elapsed);
    } else if (pedAutoState == STATE_BLINKING) {
        timers.pedRemaining = (elapsed >= 3000) ? 0 : (3000 - elapsed);
    } else {
        timers.pedRemaining = 0;
    }
}

float getProgress(FlowState state) {
    unsigned long elapsed = millis() - stateStartTime;
    if (elapsed > 20000) return 0;
    
    float maxTime = 0;
    switch(state) {
        case STATE_GREEN: maxTime = 10000.0; break;
        case STATE_BLINKING: maxTime = 3000.0; break;
        case STATE_YELLOW: maxTime = 5000.0; break;
        case STATE_RED_YELLOW: maxTime = 5000.0; break;
        default: return 0;
    }
    if (elapsed > maxTime) return 100;
    return (elapsed * 100.0) / maxTime;
}

float getPosition(FlowState state) {
    unsigned long elapsed = millis() - stateStartTime;
    if (elapsed > 20000) return 0;
    
    float maxTime = 0;
    float startPos = 0;
    
    switch(state) {
        case STATE_RED: return 0;
        case STATE_RED_YELLOW: startPos = 0; maxTime = 5000.0; break;
        case STATE_GREEN: startPos = 10; maxTime = 10000.0; break;
        case STATE_BLINKING: startPos = 50; maxTime = 3000.0; break;
        case STATE_YELLOW: startPos = 65; maxTime = 5000.0; break;
        default: return 0;
    }
    
    if (elapsed > maxTime) return startPos + (100 - startPos);
    return startPos + (elapsed * (100 - startPos)) / maxTime;
}

int getActiveFlow() {
    if (car1AutoState == STATE_GREEN || car1AutoState == STATE_BLINKING) return 0;
    if (car2AutoState == STATE_GREEN || car2AutoState == STATE_BLINKING) return 1;
    if (pedAutoState == STATE_GREEN || pedAutoState == STATE_BLINKING) return 2;
    return -1;
}

// ==================== ВЕБ-ИНТЕРФЕЙС ====================

void handleRoot() {
    String html = R"rawliteral(
<!DOCTYPE html>
<html lang="ru">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Управление светофорами</title>
    <style>
        * { margin: 0; padding: 0; box-sizing: border-box; }
        body {
            font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
            background: linear-gradient(135deg, #1e3c72 0%, #2a5298 100%);
            min-height: 100vh;
            padding: 20px;
        }
        .container {
            max-width: 1400px;
            margin: 0 auto;
            background: rgba(255,255,255,0.95);
            border-radius: 20px;
            padding: 30px;
            box-shadow: 0 20px 60px rgba(0,0,0,0.3);
        }
        h1 { text-align: center; color: #333; margin-bottom: 10px; }
        .subtitle { text-align: center; color: #666; margin-bottom: 30px; }
        .mode-indicator {
            text-align: center;
            margin-bottom: 20px;
            padding: 10px;
            border-radius: 10px;
            font-weight: bold;
            font-size: 1.2em;
        }
        .mode-auto { background: #2ecc71; color: white; }
        .mode-manual { background: #e74c3c; color: white; }
        .traffic-lights {
            display: flex;
            justify-content: center;
            gap: 40px;
            flex-wrap: wrap;
            margin-bottom: 40px;
        }
        .traffic-light {
            background: #2c3e50;
            border-radius: 30px;
            padding: 20px;
            box-shadow: 0 10px 30px rgba(0,0,0,0.3);
        }
        .light {
            width: 80px;
            height: 80px;
            border-radius: 50%;
            margin: 10px;
            background: #1a1a1a;
            transition: all 0.1s ease;
            cursor: pointer;
        }
        .light.red.active { background: #ff0000; box-shadow: 0 0 20px #ff0000; }
        .light.yellow.active { background: #ffff00; box-shadow: 0 0 20px #ffff00; }
        .light.green.active { background: #00ff00; box-shadow: 0 0 20px #00ff00; }
        .light.blinking { animation: blink 0.5s infinite; }
        @keyframes blink { 0%, 100% { opacity: 1; } 50% { opacity: 0.3; } }
        .flow-title { text-align: center; color: white; margin-bottom: 15px; font-size: 1.2em; font-weight: bold; }
        .timer { text-align: center; margin-top: 15px; font-size: 24px; font-weight: bold; color: #ecf0f1; }
        .progress-bar { margin-top: 10px; background: #34495e; border-radius: 10px; overflow: hidden; height: 25px; }
        .progress-fill { background: #3498db; height: 100%; transition: width 0.1s linear; display: flex; align-items: center; justify-content: center; color: white; font-size: 12px; font-weight: bold; }
        .diagrams { margin-top: 40px; }
        .diagram-title { font-size: 1.5em; color: #333; margin-bottom: 20px; text-align: center; }
        .signal-diagram { background: #f8f9fa; border-radius: 10px; padding: 20px; margin-bottom: 20px; border: 1px solid #dee2e6; }
        .signal-name { font-size: 1.2em; font-weight: bold; margin-bottom: 15px; color: #495057; }
        .timeline { position: relative; background: #e9ecef; height: 50px; border-radius: 5px; overflow: hidden; margin: 10px 0; }
        .segment { position: absolute; height: 100%; display: flex; align-items: center; justify-content: center; color: white; font-weight: bold; font-size: 11px; transition: all 0.3s ease; }
        .segment-red { background: #dc3545; }
        .segment-red-yellow { background: #dc3545; }
        .segment-green { background: #28a745; }
        .segment-blink { background: #ffc107; animation: blink-bg 0.5s infinite; }
        .segment-yellow { background: #ffc107; }
        @keyframes blink-bg { 0%, 100% { background: #ffc107; } 50% { background: #ffeb3b; } }
        .current-indicator { position: absolute; width: 3px; height: 100%; background: black; top: 0; transition: left 0.1s linear; z-index: 10; }
        .legend { display: flex; justify-content: center; gap: 20px; margin-top: 30px; flex-wrap: wrap; }
        .legend-item { display: flex; align-items: center; gap: 10px; }
        .legend-color { width: 30px; height: 30px; border-radius: 5px; }
        .stats { display: grid; grid-template-columns: repeat(auto-fit, minmax(200px, 1fr)); gap: 20px; margin-top: 30px; }
        .stat-card { text-align: center; padding: 15px; background: #f8f9fa; border-radius: 10px; }
        .stat-value { font-size: 1.5em; font-weight: bold; color: #2a5298; }
        .active-flow { background: #2ecc71; color: white; padding: 5px 15px; border-radius: 20px; display: inline-block; }
        .control-panel { margin-top: 30px; padding: 20px; background: #f8f9fa; border-radius: 10px; }
        .control-group { margin-bottom: 20px; padding: 15px; background: white; border-radius: 10px; }
        .control-title { font-size: 1.1em; font-weight: bold; margin-bottom: 10px; color: #2c3e50; }
        .color-buttons { display: flex; gap: 10px; flex-wrap: wrap; margin-bottom: 10px; }
        .preset-buttons { display: flex; gap: 10px; flex-wrap: wrap; }
        button { padding: 8px 16px; font-size: 14px; border: none; border-radius: 5px; cursor: pointer; transition: all 0.3s; font-weight: bold; }
        button:hover { transform: scale(1.05); }
        .btn-red { background: #ff0000; color: white; }
        .btn-yellow { background: #ffff00; color: black; }
        .btn-green { background: #00ff00; color: black; }
        .btn-red-yellow { background: linear-gradient(45deg, #ff0000, #ffff00); color: black; }
        .btn-off { background: #555; color: white; }
        .btn-all-on { background: #9b59b6; color: white; }
        .btn-auto { background: #3498db; color: white; font-size: 16px; padding: 10px 20px; }
        .toggle-btn { background: #ecf0f1; color: #2c3e50; border: 2px solid #bdc3c7; }
        .toggle-btn.active { background: #2ecc71; color: white; border-color: #27ae60; }
        @media (max-width: 768px) { .light { width: 60px; height: 60px; } .traffic-light { transform: scale(0.9); } }
    </style>
    <script>
        function fetchData() {
            fetch('/api/status')
                .then(response => response.json())
                .then(data => {
                    updateMode(data.mode);
                    updateLights(data);
                    updateDiagrams(data);
                    updateStats(data);
                    updateToggleButtons(data);
                })
                .catch(error => console.error('Error:', error));
        }
        
        function updateMode(mode) {
            const indicator = document.getElementById('mode-indicator');
            if (mode === 'auto') {
                indicator.className = 'mode-indicator mode-auto';
                indicator.innerHTML = '🤖 АВТОМАТИЧЕСКИЙ РЕЖИМ';
            } else {
                indicator.className = 'mode-indicator mode-manual';
                indicator.innerHTML = '👆 РУЧНОЙ РЕЖИМ - КНОПКИ АКТИВНЫ';
            }
        }
        
        function updateLights(data) {
            updateLight('car1-red', data.car1.red);
            updateLight('car1-yellow', data.car1.yellow);
            updateLight('car1-green', data.car1.green, data.car1.blinking);
            document.getElementById('car1-timer').textContent = Math.max(0, Math.floor(data.car1.remaining));
            document.getElementById('car1-progress').style.width = Math.min(100, Math.max(0, data.car1.progress)) + '%';
            document.getElementById('car1-progress').textContent = Math.floor(Math.min(100, Math.max(0, data.car1.progress))) + '%';
            
            updateLight('car2-red', data.car2.red);
            updateLight('car2-yellow', data.car2.yellow);
            updateLight('car2-green', data.car2.green, data.car2.blinking);
            document.getElementById('car2-timer').textContent = Math.max(0, Math.floor(data.car2.remaining));
            document.getElementById('car2-progress').style.width = Math.min(100, Math.max(0, data.car2.progress)) + '%';
            document.getElementById('car2-progress').textContent = Math.floor(Math.min(100, Math.max(0, data.car2.progress))) + '%';
            
            updateLight('ped-red', data.ped.red);
            updateLight('ped-green', data.ped.green, data.ped.blinking);
            document.getElementById('ped-timer').textContent = Math.max(0, Math.floor(data.ped.remaining));
            document.getElementById('ped-progress').style.width = Math.min(100, Math.max(0, data.ped.progress)) + '%';
            document.getElementById('ped-progress').textContent = Math.floor(Math.min(100, Math.max(0, data.ped.progress))) + '%';
        }
        
        function updateLight(id, active, blinking = false) {
            const element = document.getElementById(id);
            if (active) {
                element.classList.add('active');
                if (blinking) element.classList.add('blinking');
                else element.classList.remove('blinking');
            } else {
                element.classList.remove('active');
                element.classList.remove('blinking');
            }
        }
        
        function updateToggleButtons(data) {
            document.getElementById('car1-red-toggle').classList.toggle('active', data.car1.red);
            document.getElementById('car1-yellow-toggle').classList.toggle('active', data.car1.yellow);
            document.getElementById('car1-green-toggle').classList.toggle('active', data.car1.green);
            
            document.getElementById('car2-red-toggle').classList.toggle('active', data.car2.red);
            document.getElementById('car2-yellow-toggle').classList.toggle('active', data.car2.yellow);
            document.getElementById('car2-green-toggle').classList.toggle('active', data.car2.green);
            
            document.getElementById('ped-red-toggle').classList.toggle('active', data.ped.red);
            document.getElementById('ped-green-toggle').classList.toggle('active', data.ped.green);
        }
        
        function updateDiagrams(data) {
            updateDiagram('car1-diagram', data.car1.sequence, data.car1.position);
            updateDiagram('car2-diagram', data.car2.sequence, data.car2.position);
            updateDiagram('ped-diagram', data.ped.sequence, data.ped.position);
        }
        
        function updateDiagram(containerId, sequence, position) {
            const container = document.getElementById(containerId);
            if (!container || !sequence) return;
            container.innerHTML = '';
            let currentPos = 0;
            sequence.forEach(segment => {
                const segmentDiv = document.createElement('div');
                segmentDiv.className = `segment segment-${segment.type}`;
                segmentDiv.style.left = currentPos + '%';
                segmentDiv.style.width = segment.width + '%';
                segmentDiv.textContent = segment.label;
                container.appendChild(segmentDiv);
                currentPos += segment.width;
            });
            const indicator = document.createElement('div');
            indicator.className = 'current-indicator';
            indicator.style.left = Math.min(99, Math.max(0, position)) + '%';
            container.appendChild(indicator);
        }
        
        function updateStats(data) {
            document.getElementById('active-flow').innerHTML = '<span class="active-flow">' + data.activeFlow + '</span>';
            document.getElementById('cycle-count').textContent = data.cycleCount;
            document.getElementById('uptime').textContent = data.uptime;
        }
        
        function toggleColor(light, color) {
            fetch(`/api/toggle?light=${light}&color=${color}`)
                .then(response => response.json())
                .then(data => {
                    if (data.success) fetchData();
                })
                .catch(error => console.error('Error:', error));
        }
        
        function setPreset(light, preset) {
            fetch(`/api/preset?light=${light}&preset=${preset}`)
                .then(response => response.json())
                .then(data => {
                    if (data.success) fetchData();
                });
        }
        
        function setAutoMode() {
            fetch('/api/auto_mode')
                .then(response => response.json())
                .then(data => {
                    if (data.success) fetchData();
                });
        }
        
        setInterval(fetchData, 100);
        fetchData();
    </script>
</head>
<body>
    <div class="container">
        <h1>🚦 Управление перекрестком</h1>
        <div class="subtitle">Визуализация работы светофоров</div>
        <div class="mode-indicator" id="mode-indicator">🤖 АВТОМАТИЧЕСКИЙ РЕЖИМ</div>
        
        <div class="traffic-lights">
            <div class="traffic-light">
                <div class="flow-title">🚗 Автомобильный поток 1</div>
                <div class="light red" id="car1-red"></div>
                <div class="light yellow" id="car1-yellow"></div>
                <div class="light green" id="car1-green"></div>
                <div class="timer"><span id="car1-timer">0</span> сек</div>
                <div class="progress-bar"><div class="progress-fill" id="car1-progress">0%</div></div>
            </div>
            <div class="traffic-light">
                <div class="flow-title">🚙 Автомобильный поток 2</div>
                <div class="light red" id="car2-red"></div>
                <div class="light yellow" id="car2-yellow"></div>
                <div class="light green" id="car2-green"></div>
                <div class="timer"><span id="car2-timer">0</span> сек</div>
                <div class="progress-bar"><div class="progress-fill" id="car2-progress">0%</div></div>
            </div>
            <div class="traffic-light">
                <div class="flow-title">🚶 Пешеходный поток</div>
                <div class="light red" id="ped-red"></div>
                <div class="light green" id="ped-green"></div>
                <div class="timer"><span id="ped-timer">0</span> сек</div>
                <div class="progress-bar"><div class="progress-fill" id="ped-progress">0%</div></div>
            </div>
        </div>
        
        <div class="control-panel">
            <div class="flow-title">🎮 Ручное управление (любые комбинации цветов)</div>
            
            <div class="control-group">
                <div class="control-title">🚗 Автомобильный поток 1</div>
                <div class="color-buttons">
                    <button id="car1-red-toggle" class="toggle-btn" onclick="toggleColor('car1', 'red')">🔴 КРАСНЫЙ</button>
                    <button id="car1-yellow-toggle" class="toggle-btn" onclick="toggleColor('car1', 'yellow')">🟡 ЖЕЛТЫЙ</button>
                    <button id="car1-green-toggle" class="toggle-btn" onclick="toggleColor('car1', 'green')">🟢 ЗЕЛЕНЫЙ</button>
                </div>
                <div class="preset-buttons">
                    <button class="btn-off" onclick="setPreset('car1', 'off')">❌ ВСЕ ВЫКЛ</button>
                    <button class="btn-all-on" onclick="setPreset('car1', 'all_on')">🌈 ВСЕ ВКЛ</button>
                    <button class="btn-red" onclick="setPreset('car1', 'red_only')">🔴 ТОЛЬКО КРАСНЫЙ</button>
                    <button class="btn-yellow" onclick="setPreset('car1', 'yellow_only')">🟡 ТОЛЬКО ЖЕЛТЫЙ</button>
                    <button class="btn-green" onclick="setPreset('car1', 'green_only')">🟢 ТОЛЬКО ЗЕЛЕНЫЙ</button>
                    <button class="btn-red-yellow" onclick="setPreset('car1', 'red_yellow')">🔴🟡 КРАСНЫЙ+ЖЕЛТЫЙ</button>
                </div>
            </div>
            
            <div class="control-group">
                <div class="control-title">🚙 Автомобильный поток 2</div>
                <div class="color-buttons">
                    <button id="car2-red-toggle" class="toggle-btn" onclick="toggleColor('car2', 'red')">🔴 КРАСНЫЙ</button>
                    <button id="car2-yellow-toggle" class="toggle-btn" onclick="toggleColor('car2', 'yellow')">🟡 ЖЕЛТЫЙ</button>
                    <button id="car2-green-toggle" class="toggle-btn" onclick="toggleColor('car2', 'green')">🟢 ЗЕЛЕНЫЙ</button>
                </div>
                <div class="preset-buttons">
                    <button class="btn-off" onclick="setPreset('car2', 'off')">❌ ВСЕ ВЫКЛ</button>
                    <button class="btn-all-on" onclick="setPreset('car2', 'all_on')">🌈 ВСЕ ВКЛ</button>
                    <button class="btn-red" onclick="setPreset('car2', 'red_only')">🔴 ТОЛЬКО КРАСНЫЙ</button>
                    <button class="btn-yellow" onclick="setPreset('car2', 'yellow_only')">🟡 ТОЛЬКО ЖЕЛТЫЙ</button>
                    <button class="btn-green" onclick="setPreset('car2', 'green_only')">🟢 ТОЛЬКО ЗЕЛЕНЫЙ</button>
                    <button class="btn-red-yellow" onclick="setPreset('car2', 'red_yellow')">🔴🟡 КРАСНЫЙ+ЖЕЛТЫЙ</button>
                </div>
            </div>
            
            <div class="control-group">
                <div class="control-title">🚶 Пешеходный поток</div>
                <div class="color-buttons">
                    <button id="ped-red-toggle" class="toggle-btn" onclick="toggleColor('ped', 'red')">🔴 КРАСНЫЙ</button>
                    <button id="ped-green-toggle" class="toggle-btn" onclick="toggleColor('ped', 'green')">🟢 ЗЕЛЕНЫЙ</button>
                </div>
                <div class="preset-buttons">
                    <button class="btn-off" onclick="setPreset('ped', 'off')">❌ ВСЕ ВЫКЛ</button>
                    <button class="btn-red" onclick="setPreset('ped', 'red_only')">🔴 ТОЛЬКО КРАСНЫЙ</button>
                    <button class="btn-green" onclick="setPreset('ped', 'green_only')">🟢 ТОЛЬКО ЗЕЛЕНЫЙ</button>
                </div>
            </div>
            
            <div style="text-align: center; margin-top: 20px;">
                <button class="btn-auto" onclick="setAutoMode()">🔄 ВЕРНУТЬСЯ В АВТОМАТИЧЕСКИЙ РЕЖИМ</button>
            </div>
        </div>
        
        <div class="diagrams">
            <div class="diagram-title">📊 Временные диаграммы сигналов</div>
            <div class="signal-diagram">
                <div class="signal-name">🚗 Автомобильный поток 1</div>
                <div class="timeline" id="car1-diagram"></div>
            </div>
            <div class="signal-diagram">
                <div class="signal-name">🚙 Автомобильный поток 2</div>
                <div class="timeline" id="car2-diagram"></div>
            </div>
            <div class="signal-diagram">
                <div class="signal-name">🚶 Пешеходный поток</div>
                <div class="timeline" id="ped-diagram"></div>
            </div>
        </div>
        
        <div class="legend">
            <div class="legend-item"><div class="legend-color" style="background: #28a745;"></div><span>Зеленый (10 сек)</span></div>
            <div class="legend-item"><div class="legend-color" style="background: #ffc107;"></div><span>Мигающий зеленый (3 сек)</span></div>
            <div class="legend-item"><div class="legend-color" style="background: #ffc107;"></div><span>Желтый (5 сек)</span></div>
            <div class="legend-item"><div class="legend-color" style="background: #dc3545;"></div><span>Красный / Красно-желтый</span></div>
        </div>
        
        <div class="stats">
            <div class="stat-card"><div class="stat-value" id="active-flow">Авто 1</div><div>Активный поток</div></div>
            <div class="stat-card"><div class="stat-value" id="cycle-count">0</div><div>Циклов переключения</div></div>
            <div class="stat-card"><div class="stat-value" id="uptime">0</div><div>Время работы (сек)</div></div>
        </div>
    </div>
</body>
</html>
)rawliteral";
    server.send(200, "text/html", html);
}

// API: переключение отдельного цвета (toggle)
void handleToggle() {
    if (server.hasArg("light") && server.hasArg("color")) {
        String light = server.arg("light");
        String color = server.arg("color");
        
        autoMode = false;
        
        if (light == "car1") {
            if (color == "red") {
                bool newState = !car1.isRedOn();
                car1.setRed(newState);
                webState.car1_red = newState;
            } else if (color == "yellow") {
                bool newState = !car1.isYellowOn();
                car1.setYellow(newState);
                webState.car1_yellow = newState;
            } else if (color == "green") {
                bool newState = !car1.isGreenOn();
                car1.setGreen(newState);
                webState.car1_green = newState;
            }
            webState.car1_blinking = false;
        } 
        else if (light == "car2") {
            if (color == "red") {
                bool newState = !car2.isRedOn();
                car2.setRed(newState);
                webState.car2_red = newState;
            } else if (color == "yellow") {
                bool newState = !car2.isYellowOn();
                car2.setYellow(newState);
                webState.car2_yellow = newState;
            } else if (color == "green") {
                bool newState = !car2.isGreenOn();
                car2.setGreen(newState);
                webState.car2_green = newState;
            }
            webState.car2_blinking = false;
        } 
        else if (light == "ped") {
            if (color == "red") {
                bool newState = !pedestrian.isRedOn();
                pedestrian.setRed(newState);
                webState.ped_red = newState;
            } else if (color == "green") {
                bool newState = !pedestrian.isGreenOn();
                pedestrian.setGreen(newState);
                webState.ped_green = newState;
            }
            webState.ped_blinking = false;
        }
        
        server.send(200, "application/json", "{\"success\":true}");
    } else {
        server.send(400, "application/json", "{\"success\":false}");
    }
}

// API: установка предустановленных комбинаций
void handlePreset() {
    if (server.hasArg("light") && server.hasArg("preset")) {
        String light = server.arg("light");
        String preset = server.arg("preset");
        
        autoMode = false;
        
        if (light == "car1") {
            if (preset == "off") {
                car1.setAllOff();
                webState.car1_red = webState.car1_yellow = webState.car1_green = false;
            } else if (preset == "all_on") {
                car1.setAllOn();
                webState.car1_red = webState.car1_yellow = webState.car1_green = true;
            } else if (preset == "red_only") {
                car1.setRedOnly();
                webState.car1_red = true;
                webState.car1_yellow = webState.car1_green = false;
            } else if (preset == "yellow_only") {
                car1.setYellowOnly();
                webState.car1_yellow = true;
                webState.car1_red = webState.car1_green = false;
            } else if (preset == "green_only") {
                car1.setGreenOnly();
                webState.car1_green = true;
                webState.car1_red = webState.car1_yellow = false;
            } else if (preset == "red_yellow") {
                car1.setRedYellow();
                webState.car1_red = webState.car1_yellow = true;
                webState.car1_green = false;
            }
            webState.car1_blinking = false;
        } 
        else if (light == "car2") {
            if (preset == "off") {
                car2.setAllOff();
                webState.car2_red = webState.car2_yellow = webState.car2_green = false;
            } else if (preset == "all_on") {
                car2.setAllOn();
                webState.car2_red = webState.car2_yellow = webState.car2_green = true;
            } else if (preset == "red_only") {
                car2.setRedOnly();
                webState.car2_red = true;
                webState.car2_yellow = webState.car2_green = false;
            } else if (preset == "yellow_only") {
                car2.setYellowOnly();
                webState.car2_yellow = true;
                webState.car2_red = webState.car2_green = false;
            } else if (preset == "green_only") {
                car2.setGreenOnly();
                webState.car2_green = true;
                webState.car2_red = webState.car2_yellow = false;
            } else if (preset == "red_yellow") {
                car2.setRedYellow();
                webState.car2_red = webState.car2_yellow = true;
                webState.car2_green = false;
            }
            webState.car2_blinking = false;
        } 
        else if (light == "ped") {
            if (preset == "off") {
                pedestrian.setAllOff();
                webState.ped_red = webState.ped_green = false;
            } else if (preset == "red_only") {
                pedestrian.setPedestrianRed();
                webState.ped_red = true;
                webState.ped_green = false;
            } else if (preset == "green_only") {
                pedestrian.setPedestrianGreen();
                webState.ped_green = true;
                webState.ped_red = false;
            }
            webState.ped_blinking = false;
        }
        
        server.send(200, "application/json", "{\"success\":true}");
    } else {
        server.send(400, "application/json", "{\"success\":false}");
    }
}

// API: возврат в автоматический режим
void handleAutoMode() {
    returnToAutoMode();
    server.send(200, "application/json", "{\"success\":true}");
}

void handleStatus() {
    String json = "{";
    
    json += "\"mode\":\"" + String(autoMode ? "auto" : "manual") + "\",";
    
    // Car 1 - используем webState для отображения в браузере
    json += "\"car1\":{";
    json += "\"red\":" + String(autoMode ? (car1AutoState == STATE_RED || car1AutoState == STATE_RED_YELLOW) : webState.car1_red) + ",";
    json += "\"yellow\":" + String(autoMode ? (car1AutoState == STATE_YELLOW || car1AutoState == STATE_RED_YELLOW) : webState.car1_yellow) + ",";
    json += "\"green\":" + String(autoMode ? (car1AutoState == STATE_GREEN || car1AutoState == STATE_BLINKING) : webState.car1_green) + ",";
    json += "\"blinking\":" + String(autoMode ? (car1AutoState == STATE_BLINKING) : webState.car1_blinking) + ",";
    
    if (autoMode) updateTimers();
    json += "\"remaining\":" + String(autoMode ? max(0L, timers.car1Remaining) / 1000.0 : 0) + ",";
    json += "\"progress\":" + String(autoMode ? min(100.0f, max(0.0f, getProgress(car1AutoState))) : 0) + ",";
    json += "\"position\":" + String(autoMode ? min(99.0f, max(0.0f, getPosition(car1AutoState))) : 0) + ",";
    json += "\"sequence\":[{\"type\":\"red\",\"width\":10,\"label\":\"5s\"},{\"type\":\"green\",\"width\":40,\"label\":\"10s\"},{\"type\":\"blink\",\"width\":15,\"label\":\"3s\"},{\"type\":\"yellow\",\"width\":20,\"label\":\"5s\"},{\"type\":\"red\",\"width\":15,\"label\":\"...\"}]";
    json += "},";
    
    // Car 2
    json += "\"car2\":{";
    json += "\"red\":" + String(autoMode ? (car2AutoState == STATE_RED || car2AutoState == STATE_RED_YELLOW) : webState.car2_red) + ",";
    json += "\"yellow\":" + String(autoMode ? (car2AutoState == STATE_YELLOW || car2AutoState == STATE_RED_YELLOW) : webState.car2_yellow) + ",";
    json += "\"green\":" + String(autoMode ? (car2AutoState == STATE_GREEN || car2AutoState == STATE_BLINKING) : webState.car2_green) + ",";
    json += "\"blinking\":" + String(autoMode ? (car2AutoState == STATE_BLINKING) : webState.car2_blinking) + ",";
    json += "\"remaining\":" + String(autoMode ? max(0L, timers.car2Remaining) / 1000.0 : 0) + ",";
    json += "\"progress\":" + String(autoMode ? min(100.0f, max(0.0f, getProgress(car2AutoState))) : 0) + ",";
    json += "\"position\":" + String(autoMode ? min(99.0f, max(0.0f, getPosition(car2AutoState))) : 0) + ",";
    json += "\"sequence\":[{\"type\":\"red\",\"width\":10,\"label\":\"5s\"},{\"type\":\"green\",\"width\":40,\"label\":\"10s\"},{\"type\":\"blink\",\"width\":15,\"label\":\"3s\"},{\"type\":\"yellow\",\"width\":20,\"label\":\"5s\"},{\"type\":\"red\",\"width\":15,\"label\":\"...\"}]";
    json += "},";
    
    // Pedestrian
    json += "\"ped\":{";
    json += "\"red\":" + String(autoMode ? (pedAutoState != STATE_GREEN && pedAutoState != STATE_BLINKING) : webState.ped_red) + ",";
    json += "\"green\":" + String(autoMode ? (pedAutoState == STATE_GREEN || pedAutoState == STATE_BLINKING) : webState.ped_green) + ",";
    json += "\"blinking\":" + String(autoMode ? (pedAutoState == STATE_BLINKING) : webState.ped_blinking) + ",";
    json += "\"remaining\":" + String(autoMode ? max(0L, timers.pedRemaining) / 1000.0 : 0) + ",";
    json += "\"progress\":" + String(autoMode ? min(100.0f, max(0.0f, getProgress(pedAutoState))) : 0) + ",";
    json += "\"position\":" + String(autoMode ? min(99.0f, max(0.0f, getPosition(pedAutoState))) : 0) + ",";
    json += "\"sequence\":[{\"type\":\"red\",\"width\":25,\"label\":\"...\"},{\"type\":\"green\",\"width\":50,\"label\":\"10s\"},{\"type\":\"blink\",\"width\":15,\"label\":\"3s\"},{\"type\":\"red\",\"width\":10,\"label\":\"...\"}]";
    json += "},";
    
    // Stats
    int active = getActiveFlow();
    json += "\"activeFlow\":\"" + String(active == 0 ? "Авто 1" : (active == 1 ? "Авто 2" : (active == 2 ? "Пешеход" : (autoMode ? "Переключение" : "Ручной режим")))) + "\",";
    json += "\"cycleCount\":" + String(millis() / 25000) + ",";
    json += "\"uptime\":" + String(millis() / 1000);
    
    json += "}";
    server.send(200, "application/json", json);
}

void connectToWiFi() {
    Serial.print("Connecting to WiFi");
    WiFi.begin(ssid, password);
    
    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 30) {
        delay(500);
        Serial.print(".");
        attempts++;
    }
    
    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("\n✓ WiFi connected!");
        Serial.print("✓ IP address: ");
        Serial.println(WiFi.localIP());
        Serial.println("✓ Open this IP in your browser");
    } else {
        Serial.println("\n✗ WiFi connection failed!");
        Serial.println("  Check SSID and password in code");
    }
}

// ==================== ПРИМЕРЫ ВЫЗОВОВ ИЗ C++ ====================

// Пример автоматической последовательности в ручном режиме
unsigned long lastManualSequenceTime = 0;
int manualSequenceStep = 0;
bool demoRunning = false;

void runDemoSequence() {
    if (!demoRunning) return;
    
    unsigned long now = millis();
    
    if (now - lastManualSequenceTime >= 2000) {
        lastManualSequenceTime = now;
        
        switch(manualSequenceStep) {
            case 0:
                Serial.println("\n=== DEMO: ALL OFF ===");
                manualSetPreset("car1", "off");
                manualSetPreset("car2", "off");
                manualSetPreset("ped", "off");
                break;
            case 1:
                Serial.println("=== DEMO: ALL ON ===");
                manualSetPreset("car1", "all_on");
                manualSetPreset("car2", "all_on");
                break;
            case 2:
                Serial.println("=== DEMO: CAR1 RED+YELLOW, CAR2 RED, PED RED ===");
                manualSetPreset("car1", "red_yellow");
                manualSetPreset("car2", "red_only");
                manualSetPedColor("red", true);
                manualSetPedColor("green", false);
                break;
            case 3:
                Serial.println("=== DEMO: CAR1 GREEN, CAR2 RED, PED RED ===");
                manualSetPreset("car1", "green_only");
                break;
            case 4:
                Serial.println("=== DEMO: CAR1 RED, CAR2 GREEN, PED RED ===");
                manualSetPreset("car1", "red_only");
                manualSetPreset("car2", "green_only");
                break;
            case 5:
                Serial.println("=== DEMO: CAR1 RED, CAR2 RED, PED GREEN ===");
                manualSetPreset("car2", "red_only");
                manualSetPedColor("green", true);
                manualSetPedColor("red", false);
                break;
            case 6:
                Serial.println("=== DEMO: Toggle testing ===");
                manualToggleColor("car1", "red");
                break;
            case 7:
                manualToggleColor("car1", "yellow");
                break;
            case 8:
                manualToggleColor("car1", "green");
                break;
            case 9:
                Serial.println("=== DEMO COMPLETE, returning to AUTO mode ===");
                returnToAutoMode();
                demoRunning = false;
                manualSequenceStep = -1;
                break;
        }
        manualSequenceStep++;
    }
}

// ==================== SETUP ====================

void setup() {
    Serial.begin(115200);
    delay(1000);
    Serial.println("\n\n========================================");
    Serial.println("=== TRAFFIC LIGHT CONTROLLER v3.0 ===");
    Serial.println("========================================\n");
    
    // Начальное состояние: все красный
    car1.setRedOnly();
    car2.setRedOnly();
    pedestrian.setPedestrianRed();
    
    // Инициализация webState
    webState.car1_red = true;
    webState.car1_yellow = false;
    webState.car1_green = false;
    webState.car1_blinking = false;
    
    webState.car2_red = true;
    webState.car2_yellow = false;
    webState.car2_green = false;
    webState.car2_blinking = false;
    
    webState.ped_red = true;
    webState.ped_green = false;
    webState.ped_blinking = false;
    
    car1AutoState = STATE_RED;
    car2AutoState = STATE_RED;
    pedAutoState = STATE_RED;
    
    timers.car1Remaining = 0;
    timers.car2Remaining = 0;
    timers.pedRemaining = 0;
    
    delay(2000);
    
    // Запускаем автоматический режим с красно-желтого для CAR1
    car1AutoState = STATE_RED_YELLOW;
    setCar1AutoState(car1AutoState);
    stateStartTime = millis();
    
    Serial.println("✓ System started! Auto mode with CAR1 RED+YELLOW");
    
    connectToWiFi();
    
    if (WiFi.status() == WL_CONNECTED) {
        server.on("/", handleRoot);
        server.on("/api/status", handleStatus);
        server.on("/api/toggle", handleToggle);
        server.on("/api/preset", handlePreset);
        server.on("/api/auto_mode", handleAutoMode);
        server.begin();
        Serial.println("✓ HTTP server started");
        Serial.println("========================================");
        Serial.print("🌐 Open in browser: http://");
        Serial.println(WiFi.localIP());
        Serial.println("========================================\n");
    }
    
    // Пример: раскомментируйте для запуска демо-последовательности
    // delay(5000);
    // demoRunning = true;
    // Serial.println("=== Starting demo sequence from C++ ===");
}

// ==================== LOOP ====================

void loop() {
    if (autoMode) {
        unsigned long now = millis();
        
        if (stateStartTime > now) stateStartTime = now;
        unsigned long elapsed = now - stateStartTime;
        if (elapsed > 20000) elapsed = 0;
        
        // Обновление мигания
        if (now - lastBlinkTime >= 1000) {
            lastBlinkTime = now;
            blinkState = !blinkState;
            
            if (car1AutoState == STATE_BLINKING) setCar1AutoState(car1AutoState);
            if (car2AutoState == STATE_BLINKING) setCar2AutoState(car2AutoState);
            if (pedAutoState == STATE_BLINKING) setPedAutoState(pedAutoState);
        }
        
        // Автомобильный поток 1
        if (car1AutoState == STATE_RED_YELLOW) {
            if (elapsed >= 5000) {
                car1AutoState = STATE_GREEN;
                stateStartTime = now;
                setCar1AutoState(car1AutoState);
            }
        }
        else if (car1AutoState == STATE_GREEN) {
            if (elapsed >= 10000) {
                car1AutoState = STATE_BLINKING;
                stateStartTime = now;
                blinkState = false;
                setCar1AutoState(car1AutoState);
                Serial.println("CAR1: 🔔 Blinking (3 sec)");
            }
        }
        else if (car1AutoState == STATE_BLINKING) {
            if (elapsed >= 3000) {
                car1AutoState = STATE_YELLOW;
                stateStartTime = now;
                setCar1AutoState(car1AutoState);
            }
        }
        else if (car1AutoState == STATE_YELLOW) {
            if (elapsed >= 5000) {
                car1AutoState = STATE_RED;
                stateStartTime = now;
                setCar1AutoState(car1AutoState);
                car2AutoState = STATE_RED_YELLOW;
                setCar2AutoState(car2AutoState);
                Serial.println("=== Switching to CAR2 ===");
                stateStartTime = now;
            }
        }
        
        // Автомобильный поток 2
        if (car2AutoState == STATE_RED_YELLOW) {
            if (elapsed >= 5000 && car1AutoState == STATE_RED) {
                car2AutoState = STATE_GREEN;
                stateStartTime = now;
                setCar2AutoState(car2AutoState);
            }
        }
        else if (car2AutoState == STATE_GREEN) {
            if (elapsed >= 10000) {
                car2AutoState = STATE_BLINKING;
                stateStartTime = now;
                blinkState = false;
                setCar2AutoState(car2AutoState);
                Serial.println("CAR2: 🔔 Blinking (3 sec)");
            }
        }
        else if (car2AutoState == STATE_BLINKING) {
            if (elapsed >= 3000) {
                car2AutoState = STATE_YELLOW;
                stateStartTime = now;
                setCar2AutoState(car2AutoState);
            }
        }
        else if (car2AutoState == STATE_YELLOW) {
            if (elapsed >= 5000) {
                car2AutoState = STATE_RED;
                stateStartTime = now;
                setCar2AutoState(car2AutoState);
                pedAutoState = STATE_GREEN;
                setPedAutoState(pedAutoState);
                Serial.println("=== Switching to PEDESTRIAN ===");
                stateStartTime = now;
            }
        }
        
        // Пешеходный поток
        if (pedAutoState == STATE_GREEN) {
            if (elapsed >= 10000) {
                pedAutoState = STATE_BLINKING;
                stateStartTime = now;
                blinkState = false;
                setPedAutoState(pedAutoState);
                Serial.println("PED: 🔔 Blinking (3 sec)");
            }
        }
        else if (pedAutoState == STATE_BLINKING) {
            if (elapsed >= 3000) {
                pedAutoState = STATE_RED;
                stateStartTime = now;
                setPedAutoState(pedAutoState);
                car1AutoState = STATE_RED_YELLOW;
                setCar1AutoState(car1AutoState);
                Serial.println("=== Switching to CAR1 ===");
                stateStartTime = now;
            }
        }
    }
    
    // Запуск демо-последовательности (раскомментируйте для тестирования)
    // runDemoSequence();
    
    if (WiFi.status() == WL_CONNECTED) {
        server.handleClient();
    }
    
    delay(10);
}
