Date: 22/05/2026
Каталог проекта: D:\Examples\VSCode\ESP32\DeepSeek\TrafficLights-2switch\

Код создан из проекта DeepSeek:
https://chat.deepseek.com/a/chat/s/4a7febd8-045f-4647-9de3-456ccaf451c6

Тестирование.
Скорость (10 кадров по 55 тактов, такт = 100)
- без WiFi  - 5601 sec
- с WiFi    - 6654 sec (если страница не визуализирована)
- с WiFi    - 8300 - 10000 sec (если страница визуализирована)

Асинхронный режим (без WiFi), такт = 0sec:
=== Starting demo sequence from C++ ===
Cadr(1): Time(CrossEasy)=551
Cadr(2): Time(CrossEasy)=550
Cadr(3): Time(CrossEasy)=550
Cadr(4): Time(CrossEasy)=550
Cadr(5): Time(CrossEasy)=550
Cadr(6): Time(CrossEasy)=550
Cadr(7): Time(CrossEasy)=550
Cadr(8): Time(CrossEasy)=550
Cadr(9): Time(CrossEasy)=550
Cadr(10): Time(CrossEasy)=550
test running time = 5511

Cинхронный режим, такт = 1sec (без WiFi):
=== Starting demo sequence from C++ ===
Cadr(1): Time(CrossEasy)=5502
Cadr(2): Time(CrossEasy)=5500
Cadr(3): Time(CrossEasy)=5500
Cadr(4): Time(CrossEasy)=5500
Cadr(5): Time(CrossEasy)=5500
Cadr(6): Time(CrossEasy)=5500
Cadr(7): Time(CrossEasy)=5500
Cadr(8): Time(CrossEasy)=5500
Cadr(9): Time(CrossEasy)=5500
Cadr(10): Time(CrossEasy)=5500
test running time = 55012

