#include <WebServer.h>
extern WebServer server;

void handleRoot() {
String HTML = R"rawliteral(
<!DOCTYPE html>
<html lang="ru">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Философы ESP32</title>
    <style>
        * { margin: 0; padding: 0; box-sizing: border-box; }
        body {
            font-family: Arial, sans-serif;
            background: linear-gradient(135deg, #1a1a2e 0%, #16213e 100%);
            color: #f0f0f0;
            min-height: 100vh;
            padding: 20px;
        }
        .container {
            max-width: 1200px;
            margin: 0 auto;
        }
        header {
            text-align: center;
            margin-bottom: 30px;
            padding: 20px;
            background: rgba(22, 33, 62, 0.8);
            border-radius: 15px;
            box-shadow: 0 5px 15px rgba(0,0,0,0.3);
        }
        h1 {
            color: #4cc9f0;
            margin-bottom: 10px;
            font-size: 2.5rem;
        }
        .subtitle {
            color: #a3a3c2;
            font-size: 1.2rem;
        }
        .wifi-info {
            background: rgba(15, 52, 96, 0.8);
            padding: 15px;
            border-radius: 10px;
            margin: 20px auto;
            text-align: center;
            max-width: 500px;
            border: 2px solid #4cc9f0;
        }
        .wifi-info h3 {
            color: #4cc9f0;
            margin-bottom: 10px;
        }
        .main-content {
            display: flex;
            flex-wrap: wrap;
            gap: 30px;
            justify-content: center;
        }
        .visualization {
            flex: 1;
            min-width: 500px;
            background: rgba(22, 33, 62, 0.8);
            padding: 25px;
            border-radius: 15px;
            box-shadow: 0 5px 15px rgba(0,0,0,0.3);
        }
        .controls {
            flex: 1;
            min-width: 400px;
            background: rgba(22, 33, 62, 0.8);
            padding: 25px;
            border-radius: 15px;
            box-shadow: 0 5px 15px rgba(0,0,0,0.3);
        }
        .dining-room {
            position: relative;
            width: 450px;
            height: 450px;
            margin: 0 auto;
        }
        .table {
            position: absolute;
            top: 50%; left: 50%;
            transform: translate(-50%, -50%);
            width: 250px; height: 250px;
            background: radial-gradient(circle, #0f3460 0%, #0a2342 100%);
            border-radius: 50%;
            box-shadow: inset 0 0 50px rgba(0,0,0,0.8), 0 0 40px rgba(76, 201, 240, 0.3);
            border: 8px solid #162447;
        }
        .philosopher {
            position: absolute;
            width: 70px; height: 70px;
            border-radius: 50%;
            display: flex;
            flex-direction: column;
            align-items: center;
            justify-content: center;
            font-weight: bold;
            transition: all 0.5s;
            box-shadow: 0 5px 20px rgba(0,0,0,0.4);
            z-index: 2;
            cursor: pointer;
        }
        .philosopher-id {
            font-size: 16px;
            margin-bottom: 5px;
            color: white;
        }
        .philosopher-state {
            font-size: 11px;
            padding: 3px 10px;
            border-radius: 12px;
            background: rgba(0,0,0,0.5);
            color: white;
        }
            #phil-1 { 
                top: 10%; 
                left: 50%; 
                transform: translateX(-50%); 
            }
            #phil-2 { 
                top: 28%; 
                right: 12%; 
            }
            #phil-3 { 
                bottom: 28%; 
                right: 12%; 
            }
            #phil-4 { 
                bottom: 10%; 
                left: 50%; 
                transform: translateX(-50%); 
            }
            #phil-5 { 
                bottom: 28%; 
                left: 12%; 
            }
            .stick {
            position: absolute;
            background: linear-gradient(to right, #8b4513 0%, #a0522d 100%);
            border-radius: 4px;
            z-index: 1;
            box-shadow: 0 3px 10px rgba(0,0,0,0.5);
        }
        .stick-1 { top: 25%; left: 35%; width: 90px; height: 10px; transform: rotate(70deg); }
        .stick-2 { top: 43%; right: 18%; width: 90px; height: 10px; transform: rotate(20deg); }
        .stick-3 { bottom: 43%; right: 18%; width: 90px; height: 10px; transform: rotate(-20deg); }
        .stick-4 { bottom: 25%; left: 35%; width: 90px; height: 10px; transform: rotate(-70deg); }
        .stick-5 { bottom: 38%; left: 18%; width: 90px; height: 10px; transform: rotate(160deg); }
        .state-st { background: linear-gradient(135deg, #4cd137 0%, #44bd32 100%); }
        .state-wf { background: linear-gradient(135deg, #ffd700 0%, #e6c200 100%); color: #333; }
        .state-high { background: linear-gradient(135deg, #ffffff 0%, #e6e6e6 100%); color: #333; }
        .state-eats { background: linear-gradient(135deg, #00a8ff 0%, #0097e6 100%); }
        .state-eo { background: linear-gradient(135deg, #e84118 0%, #c23616 100%); }
        .state-wo { background: linear-gradient(135deg, #ff9800 0%, #e68900 100%); }
        .step-indicator {
            background: rgba(15, 52, 96, 0.8);
            padding: 20px;
            border-radius: 10px;
            margin-bottom: 25px;
            text-align: center;
            border: 2px solid #4cc9f0;
        }
        .step-number {
            font-size: 2.5rem;
            color: #4cc9f0;
            font-weight: bold;
            margin: 10px 0;
        }
        .legend {
            display: grid;
            grid-template-columns: repeat(2, 1fr);
            gap: 15px;
            margin-bottom: 25px;
        }
        .legend-item {
            display: flex;
            align-items: center;
            padding: 10px;
            background: rgba(255,255,255,0.05);
            border-radius: 8px;
        }
        .legend-color {
            width: 25px;
            height: 25px;
            border-radius: 50%;
            margin-right: 12px;
        }
        .buttons {
            display: grid;
            grid-template-columns: repeat(2, 1fr);
            gap: 15px;
            margin-bottom: 25px;
        }
        button {
            padding: 15px;
            border: none;
            border-radius: 10px;
            font-size: 16px;
            font-weight: bold;
            cursor: pointer;
            transition: all 0.3s;
        }
        .prev-btn {
            background: linear-gradient(135deg, #2d4059 0%, #3a506b 100%);
            color: white;
        }
        .next-btn {
            background: linear-gradient(135deg, #00a8ff 0%, #0097e6 100%);
            color: white;
        }
        .auto-btn {
            background: linear-gradient(135deg, #4cd137 0%, #44bd32 100%);
            color: white;
            grid-column: span 2;
        }
        .stop-btn {
            background: linear-gradient(135deg, #e84118 0%, #c23616 100%);
            color: white;
            grid-column: span 2;
        }
        .log {
            background: rgba(15, 52, 96, 0.8);
            padding: 20px;
            border-radius: 10px;
            height: 250px;
            display: flex;
            flex-direction: column;
        }
        .log-content {
            flex: 1;
            overflow-y: auto;
            background: rgba(0,0,0,0.3);
            padding: 15px;
            border-radius: 8px;
            font-family: 'Courier New', monospace;
            font-size: 13px;
        }
        .log-entry {
            padding: 8px;
            margin-bottom: 8px;
            background: rgba(255,255,255,0.05);
            border-radius: 5px;
            border-left: 4px solid #4cc9f0;
        }
        @media (max-width: 1100px) {
            .main-content {
                flex-direction: column;
            }
            .visualization, .controls {
                min-width: 100%;
            }
        }
    </style>
</head>
<body>
    <div class="container">
        <header>
            <h1>Философы ESP32</h1>
            <p class="subtitle">Визуализация задачи об обедающих философах</p>
        </header>
        
        <div class="wifi-info">
            <h3>Подключение</h3>
            <p>WiFi: <strong>ESP32_Philosophers</strong></p>
        </div>
        
        <div class="main-content">
            <div class="visualization">
                <h2 style="text-align: center; margin-bottom: 20px; color: #4cc9f0;">Стол философов</h2>
                <div class="dining-room">
                    <div class="table"></div>
                    <div class="stick stick-1"></div>
                    <div class="stick stick-2"></div>
                    <div class="stick stick-3"></div>
                    <div class="stick stick-4"></div>
                    <div class="stick stick-5"></div>
                    
                    <div class="philosopher state-st" id="phil-1">
                        <div class="philosopher-id">Phil_1</div>
                        <div class="philosopher-state">st</div>
                    </div>
                    <div class="philosopher state-st" id="phil-2">
                        <div class="philosopher-id">Phil_2</div>
                        <div class="philosopher-state">st</div>
                    </div>
                    <div class="philosopher state-st" id="phil-3">
                        <div class="philosopher-id">Phil_3</div>
                        <div class="philosopher-state">st</div>
                    </div>
                    <div class="philosopher state-st" id="phil-4">
                        <div class="philosopher-id">Phil_4</div>
                        <div class="philosopher-state">st</div>
                    </div>
                    <div class="philosopher state-st" id="phil-5">
                        <div class="philosopher-id">Phil_5</div>
                        <div class="philosopher-state">st</div>
                    </div>
                </div>
            </div>
            
            <div class="controls">
                <div class="step-indicator">
                    <h3>Текущий шаг</h3>
                    <div class="step-number">Step = <span id="step-number">1</span></div>
                    <p>Всего шагов: <strong>6</strong></p>
                </div>
                
                <div class="legend">
                    <div class="legend-item"><div class="legend-color state-st"></div><span>st (начальное)</span></div>
                    <div class="legend-item"><div class="legend-color state-wf"></div><span>wf (ожидание)</span></div>
                    <div class="legend-item"><div class="legend-color state-eats"></div><span>eats (ест)</span></div>
                    <div class="legend-item"><div class="legend-color state-high"></div><span>high (сыт)</span></div>
                    <div class="legend-item"><div class="legend-color state-eo"></div><span>eo (ошибка)</span></div>
                    <div class="legend-item"><div class="legend-color state-wo"></div><span>wo (ждёт другого)</span></div>
                </div>
                
                <div class="buttons">
                    <button class="prev-btn" id="prev-btn">Предыдущий</button>
                    <button class="next-btn" id="next-btn">Следующий</button>
                    <button class="auto-btn" id="auto-btn">Автозапуск</button>
                    <button class="stop-btn" id="stop-btn" style="display:none;">Стоп</button>
                </div>
                
                <div class="log">
                    <h3 style="color: #4cc9f0; margin-bottom: 10px;">Лог событий</h3>
                    <div class="log-content" id="log-container">
                        <div class="log-entry">[00:00:00] Система инициализирована</div>
                    </div>
                </div>
            </div>
        </div>
    </div>

    <script>
        let currentStep = 1;
        let autoPlayInterval = null;
        const maxSteps = 6;
        let isAutoMode = false;
        
        // Элементы DOM
        const stepNumberEl = document.getElementById('step-number');
        const logContainer = document.getElementById('log-container');
        
        // Функция для форматирования времени
        function getTimeString() {
            const now = new Date();
            return now.toTimeString().split(' ')[0];
        }
        
        // Функция добавления записи в лог
        function addLogEntry(message) {
            const time = getTimeString();
            const logEntry = document.createElement('div');
            logEntry.className = 'log-entry';
            logEntry.textContent = `[${time}] ${message}`;
            logContainer.prepend(logEntry);
            
            // Ограничиваем лог 15 записями
            if (logContainer.children.length > 15) {
                logContainer.removeChild(logContainer.lastChild);
            }
        }
        
        // Функция обновления состояния философов
        async function updatePhilosophers() {
            try {
                const response = await fetch('/api/philosophers');
                const philosophers = await response.json();
                
                philosophers.forEach(phil => {
                    const element = document.getElementById(`phil-${phil.id}`);
                    if (element) {
                        element.className = 'philosopher';
                        element.classList.add(`state-${phil.state}`);
                        const stateEl = element.querySelector('.philosopher-state');
                        if (stateEl) {
                            stateEl.textContent = phil.state;
                        }
                    }
                });
                
                // Получаем статус системы
                const statusResponse = await fetch('/api/status');
                const status = await statusResponse.json();
                
                // Обновляем информацию о шаге
                stepNumberEl.textContent = status.currentStep;
                currentStep = status.currentStep;
                isAutoMode = status.autoMode || false;
                
                // Обновляем состояние кнопок
                document.getElementById('prev-btn').disabled = currentStep <= 1;
                document.getElementById('next-btn').disabled = currentStep >= maxSteps;
                
                // Обновляем кнопки авторежима
                const autoBtn = document.getElementById('auto-btn');
                const stopBtn = document.getElementById('stop-btn');
                if (isAutoMode) {
                    autoBtn.style.display = 'none';
                    stopBtn.style.display = 'block';
                } else {
                    autoBtn.style.display = 'block';
                    stopBtn.style.display = 'none';
                }
                
                if (status.isSorted) {
                    addLogEntry('Сортировка завершена успешно!');
                }
                
            } catch (error) {
                console.error('Ошибка при обновлении:', error);
                addLogEntry('Ошибка соединения');
            }
        }
        
        // Функция выполнения шага
        async function executeStep(step) {
            try {
                const response = await fetch(`/api/step/${step}`);
                if (response.ok) {
                    await updatePhilosophers();
                    addLogEntry(`Выполнен шаг ${step}`);
                }
            } catch (error) {
                console.error('Ошибка выполнения шага:', error);
                addLogEntry('Ошибка выполнения шага');
            }
        }
        
        // Функции управления шагами
        function nextStep() {
            if (currentStep < maxSteps) {
                executeStep(currentStep + 1);
            }
        }
        
        function prevStep() {
            if (currentStep > 1) {
                executeStep(currentStep - 1);
            }
        }
        
        async function toggleAutoPlay() {
            const autoBtn = document.getElementById('auto-btn');
            const stopBtn = document.getElementById('stop-btn');
            const prevBtn = document.getElementById('prev-btn');
            const nextBtn = document.getElementById('next-btn');
            
            if (isAutoMode) {
                // Останавливаем авторежим
                try {
                    await fetch('/api/auto/stop');
                    isAutoMode = false;
                    autoBtn.style.display = 'block';
                    stopBtn.style.display = 'none';
                    prevBtn.disabled = false;
                    nextBtn.disabled = false;
                    addLogEntry('Авторежим остановлен');
                } catch (error) {
                    console.error('Ошибка остановки авторежима:', error);
                }
            } else {
                // Запускаем авторежим
                try {
                    await fetch('/api/auto/start');
                    isAutoMode = true;
                    autoBtn.style.display = 'none';
                    stopBtn.style.display = 'block';
                    prevBtn.disabled = true;
                    nextBtn.disabled = true;
                    addLogEntry('Авторежим запущен');
                } catch (error) {
                    console.error('Ошибка запуска авторежима:', error);
                }
            }
            
            // Обновляем состояние
            await updatePhilosophers();
        }
        
        async function resetSystem() {
            try {
                await fetch('/api/reset');
                await updatePhilosophers();
                addLogEntry('Система сброшена');
            } catch (error) {
                console.error('Ошибка сброса:', error);
            }
        }
        
        // Инициализация
        function init() {
            // Получаем IP адрес
            fetch('/api/ip')
                .then(response => response.json())
                .then(data => {
                    document.querySelector('.wifi-info').innerHTML += 
                        `<p>IP адрес ESP32: <strong>${data.ip}</strong></p>`;
                });
            
            // Загружаем начальное состояние
            updatePhilosophers();
            
            // Добавляем обработчики событий
            document.getElementById('prev-btn').addEventListener('click', prevStep);
            document.getElementById('next-btn').addEventListener('click', nextStep);
            document.getElementById('auto-btn').addEventListener('click', toggleAutoPlay);
            document.getElementById('stop-btn').addEventListener('click', toggleAutoPlay);
            
            // Добавляем кнопку сброса
            const resetBtn = document.createElement('button');
            resetBtn.textContent = 'Сброс системы';
            resetBtn.style.background = 'linear-gradient(135deg, #9c27b0 0%, #7b1fa2 100%)';
            resetBtn.style.color = 'white';
            resetBtn.style.padding = '15px';
            resetBtn.style.borderRadius = '10px';
            resetBtn.style.fontSize = '16px';
            resetBtn.style.fontWeight = 'bold';
            resetBtn.style.cursor = 'pointer';
            resetBtn.style.marginTop = '10px';
            resetBtn.addEventListener('click', resetSystem);
            document.querySelector('.buttons').appendChild(resetBtn);
            
            // Автоматическое обновление состояния каждую секунду
            setInterval(updatePhilosophers, 1000);
            
            addLogEntry('Система готова к работе');
            addLogEntry(`Подключено к WiFi: ${ssid}`);
        }
        
        document.addEventListener('DOMContentLoaded', init);
    </script>
</body>
</html>
)rawliteral";
server.send(200, "text/html", HTML);
}
