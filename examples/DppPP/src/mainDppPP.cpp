#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <ArduinoJson.h>
#include "DiningTable.h"
#include "PhilAdapter.h"
#include "Config.h"
#include <TAppProcesses.h>        // ядро интерпретации автоматов

// Настройки WiFi
const char* ssid = "Your_SSID";
const char* password = "Your_PASSWORD";
WebServer server(80);
DiningTable diningTable;

// Глобальный указатель на вашу структуру (должен быть определен в вашем коде)
//extern FDppDiningRoom* pFDppDiningRoom;
#if defined(IF_DPP)
#include "FsaExampl/ClassicTasks/DPP/FDppDiningRoom.h"
extern FDppDiningRoom *pFDppDiningRoom;
#endif //IF_DPP

// Создаем адаптер
PhilAdapter* philAdapter = nullptr;

// Объявление функции handleRoot
void handleRoot();

void LoadingFsaProsesses();
void setup() {
    VCPaCore_init();                // создание ядра FSM
// загружаем автоматные процессы  
  LoadingFsaProsesses();
  string str = "Setting1";
  CVarSetting *pVarSet = pTAppProcesses->pSetVarSetting->GetAddressVar(str);
  #if defined(IF_USING_FSM_MAX_SPEED)
    if (pVarSet) { pVarSet->dDeltaTime = 2; }          // дискретное время процессов - 2 мсек
  #else
    if (pVarSet) { pVarSet->dDeltaTime = 2000; }          // дискретное время процессов - t1 = 10 мсек
  #endif
    Serial.begin(115200);
    
    // Настройка WiFi
    WiFi.begin(ssid, password);
    Serial.print("Подключение к WiFi");
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println("");
    Serial.println("WiFi подключен!");
    Serial.print("IP адрес: ");
    Serial.println(WiFi.localIP());
    
    // Инициализация стола
    diningTable.initialize();
    
    // Инициализация адаптера (если ваш код уже инициализирован)
    if (pFDppDiningRoom) {
        philAdapter = new PhilAdapter(&diningTable, pFDppDiningRoom);
        Serial.println("Адаптер философов инициализирован");
    } else {
        Serial.println("ВНИМАНИЕ: pFDppDiningRoom не инициализирован!");
    }
    
    // Настройка сервера
    server.on("/", handleRoot);

    server.on("/api/status", HTTP_GET, []() {
        String json;
        if (philAdapter) {
            json = philAdapter->getSyncedStatusJson();
        } else {
            json = diningTable.getStatusJson();
        }
        server.send(200, "application/json", json);
    });
    
    server.on("/api/philosophers", HTTP_GET, []() {
        String json;
        if (philAdapter) {
            json = philAdapter->getSyncedPhilosophersJson();
        } else {
            json = diningTable.getPhilosophersJson();
        }
        server.send(200, "application/json", json);
    });
    
    // Остальные обработчики остаются без изменений
    server.on("/api/step/1", HTTP_GET, []() {
        diningTable.executeStep(1);
        server.send(200, "application/json", "{\"status\":\"success\"}");
    });
    
    // ... другие обработчики шагов ...
    
    server.on("/api/ip", HTTP_GET, []() {
        String json = "{\"ip\":\"" + WiFi.localIP().toString() + "\"}";
        server.send(200, "application/json", json);
    });
// Или с задержкой для надежности
    server.on("/api/reset", HTTP_GET, []() {
    server.send(200, "application/json", "{\"status\":\"rebooting_in_3s\"}");
    
    // Асинхронная перезагрузка через 3 секунды
    delay(3000);
    ESP.restart();
    });
    
    server.begin();
    Serial.println("HTTP сервер запущен");
}

void loop() {
// моделирование дискретного времени сети автоматов 
    VCPaCore_TimerEvent(0);
    server.handleClient();
    
    // Регулярная синхронизация состояний из вашего кода C++
    static unsigned long lastSyncTime = 0;
    unsigned long currentTime = millis();
    
    if (currentTime - lastSyncTime > 500) { // Синхронизируем каждые 500мс
        lastSyncTime = currentTime;
        
        if (philAdapter && pFDppDiningRoom) {
            // Синхронизируем состояния
            philAdapter->syncFromCpp();
            
            // Логирование для отладки
            static uint8_t lastStep = 0;
            if (pFDppDiningRoom->IArrayDppPhil.size() > 0) {
                // Ваш существующий код логирования
                if (!pFDppDiningRoom->bOkSort) {
                    // Здесь ваш код протокола, но мы его адаптируем
                    FDppPhil *currentPhilosopher = nullptr;
                    
                    // Можно добавить логирование синхронизированных состояний
                    Serial.println("=== Синхронизированные состояния ===");
                    for (int i = 0; i < 5; i++) {
                        Philosopher* webPhil = diningTable.getPhilosopher(i + 1);
                        if (webPhil) {
                            Serial.printf("Web Phil_%d: %s\n", 
                                i + 1, 
                                webPhil->getStateString().c_str());
                        }
                    }
                    Serial.println("================================");
                }
            }
        }
    }
    
    delay(10);
}

int random(int num)
{
    int n = rand();
    double m =  (n/32767.0)*num;
    if (m<1)
        m *=num;
    return m;
}
