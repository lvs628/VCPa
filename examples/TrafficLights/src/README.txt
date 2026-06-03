Каталог проекта: D:\Examples\VSCode\ESP32\DeepSeek\TrafficLights-2fsm\

Date: 22/05/2026
Код создан путем переноса автоматных классов из проекта:
D:\Examples\VSCode\Lws\ForESP32\VCPa\Engee\TrafficLights-2\
(см. изменения в файле FTrafficLight.cpp)
в проект DeepSeek:D:\Examples\VSCode\ESP32\DeepSeek\TrafficLights-2\

Тестирование.
Скорость (10 кадров по 55 тактов)
- без WiFi  - 5501 sec
- с WiFi    - 6654 sec (если страница не визуализирована)
- с WiFi    - 8000 - 10000 sec (если страница визуализирована)

Асинхронный режим (без WiFi):
=== Starting demo sequence from C++ ===
Cadr(1): Time(CrossEasy)=11
Cadr(2): Time(CrossEasy)=10
Cadr(3): Time(CrossEasy)=10
Cadr(4): Time(CrossEasy)=9
Cadr(5): Time(CrossEasy)=10
Cadr(6): Time(CrossEasy)=10
Cadr(7): Time(CrossEasy)=10
Cadr(8): Time(CrossEasy)=10
Cadr(9): Time(CrossEasy)=10
Cadr(10): Time(CrossEasy)=9
test running time = 101

Cинхронный режим 1sec (без WiFi):
=== Starting demo sequence from C++ ===
Cadr(1): Time(CrossEasy)=53518
Cadr(2): Time(CrossEasy)=55000
Cadr(3): Time(CrossEasy)=55000
Cadr(4): Time(CrossEasy)=55000
Cadr(5): Time(CrossEasy)=55000
Cadr(6): Time(CrossEasy)=55000
Cadr(7): Time(CrossEasy)=55000
Cadr(8): Time(CrossEasy)=55000
Cadr(9): Time(CrossEasy)=55000
Cadr(10): Time(CrossEasy)=55000
test running time = 548519
