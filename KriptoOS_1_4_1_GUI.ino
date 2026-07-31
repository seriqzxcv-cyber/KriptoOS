void updateSnake() {
  if (!snake.active) return;
  if (millis() - lastSnakeMove < SNAKE_SPEED) return;
  lastSnakeMove = millis();
  for (int i = snake.length - 1; i > 0; i--) {
    snake.x[i] = snake.x[i - 1];
    snake.y[i] = snake.y[i - 1];
  }
  snake.x[0] += snake.dirX;
  snake.y[0] += snake.dirY;
  if (snake.x[0] >= BOARD_SIZE) snake.x[0] = 0;
  if (snake.x[0] < 0) snake.x[0] = BOARD_SIZE - 1;
  if (snake.y[0] >= BOARD_SIZE) snake.y[0] = 0;
  if (snake.y[0] < 0) snake.y[0] = BOARD_SIZE - 1;
  if (snake.x[0] == snake.fruitX && snake.y[0] == snake.fruitY) {
    if (snake.length < SNAKE_MAX_LENGTH) snake.length++;
    do {
      snake.fruitX = random(0, BOARD_SIZE);
      snake.fruitY = random(0, BOARD_SIZE);
    } while (isSnakeCell(snake.fruitX, snake.fruitY));
  }
  for (int i = 1; i < snake.length; i++) {
    if (snake.x[0] == snake.x[i] && snake.y[0] == snake.y[i]) {
      snake.active = false;
      statusMessage = "Game Over! Score: ";
      statusMessage = statusMessage + String(snake.length - 3);
      messageTimeout = millis() + 3000;
      currentScreen = SCREEN_DESKTOP;
      return;
    }
  }
}

void saveFilesToFlash() {
  flash.begin("files", false);
  for (int i = 0; i < MAX_FILES; i++) {
    String key = "file";
    key = key + String(i);
    if (fs[i].used) {
      String data = fs[i].name;
      data = data + "|";
      data = data + fs[i].content;
      flash.putString(key.c_str(), data);
    } else {
      flash.putString(key.c_str(), "");
    }
  }
  flash.end();
}

void loadFilesFromFlash() {
  flash.begin("files", true);
  for (int i = 0; i < MAX_FILES; i++) {
    String key = "file";
    key = key + String(i);
    String data = flash.getString(key.c_str(), "");
    if (data.length() > 0) {
      int sep = data.indexOf("|");
      if (sep > 0) {
        fs[i].name = data.substring(0, sep);
        fs[i].content = data.substring(sep + 1);
        fs[i].used = true;
      }
    }
  }
  flash.end();
}

int countLines(String text) {
  if (text.length() == 0) return 0;
  int lines = 1;
  for (int i = 0; i < text.length(); i++) {
    if (text.charAt(i) == '\n') lines++;
  }
  return lines;
}

void handleInput(String input) {
  input.trim();
  if (input.length() == 0) return;
  
  if (input == "h" || input == "H") {
    snake.active = false;
    currentScreen = SCREEN_DESKTOP;
    inputBuffer = "";
    return;
  }
  
  if (currentScreen == SCREEN_DESKTOP) {
    if (input == "1") { currentScreen = SCREEN_WEATHER; return; }
    if (input == "2") { currentScreen = SCREEN_CALENDAR; return; }
    if (input == "3") { currentScreen = SCREEN_GAME; initSnake(); return; }
    if (input == "4") { currentScreen = SCREEN_CALCULATOR; return; }
    if (input == "5") { currentScreen = SCREEN_FILES; return; }
    if (input == "0") { currentScreen = SCREEN_SETTINGS; return; }
    return;
  }
  
  if (currentScreen == SCREEN_GAME && snake.active) {
    if (input == "w" || input == "W") { if (snake.dirY == 0) { snake.dirX = 0; snake.dirY = -1; } }
    if (input == "s" || input == "S") { if (snake.dirY == 0) { snake.dirX = 0; snake.dirY = 1; } }
    if (input == "a" || input == "A") { if (snake.dirX == 0) { snake.dirX = -1; snake.dirY = 0; } }
    if (input == "d" || input == "D") { if (snake.dirX == 0) { snake.dirX = 1; snake.dirY = 0; } }
    updateSnake();
    return;
  }
  
  if (currentScreen == SCREEN_CALCULATOR) {
    if (input == "C" || input == "c") { inputBuffer = ""; calcExpression = ""; }
    else if (input == "=") { calcExpression = inputBuffer; inputBuffer = ""; }
    else { inputBuffer = inputBuffer + input; }
    return;
  }
  
  if (currentScreen == SCREEN_FILES) {
    if (input == "ENTER") {
      String cmd = "";
      String arg1 = "";
      String arg2 = "";
      int sp1 = inputBuffer.indexOf(' ');
      if (sp1 != -1) {
        cmd = inputBuffer.substring(0, sp1);
        String rest = inputBuffer.substring(sp1 + 1);
        rest.trim();
        int sp2 = rest.indexOf(' ');
        if (sp2 != -1) {arg1 = rest.substring(0, sp2);
          arg2 = rest.substring(sp2 + 1);
        } else {
          arg1 = rest;
        }
      } else {
        cmd = inputBuffer;
      }
      if (cmd == "mkfile" && arg1.length() > 0) {
        int slot = -1;
        for (int i = 0; i < MAX_FILES; i++) {
          if (!fs[i].used) { slot = i; break; }
        }
        if (slot != -1) {
          fs[slot].name = arg1;
          fs[slot].content = arg2;
          fs[slot].used = true;
          saveFilesToFlash();
        }
      }
      inputBuffer = "";
    } else if (input.length() == 1) {
      inputBuffer = inputBuffer + input;
    }
    return;
  }
  
  if (currentScreen == SCREEN_TEXT_EDITOR) {
    if (input == ":w") {
      for (int i = 0; i < MAX_FILES; i++) {
        if (fs[i].used && fs[i].name == textEditorFileName) {
          fs[i].content = textEditorContent;
          saveFilesToFlash();
          statusMessage = "Saved!";
          messageTimeout = millis() + 2000;
          break;
        }
      }
    } else if (input == ":q") {
      currentScreen = SCREEN_FILES;
      inputBuffer = "";
    } else if (input.length() == 1) {
      textEditorContent = textEditorContent + input;
    }
    return;
  }
  
  if (currentScreen == SCREEN_SETTINGS) {
    if (input == "1") { ESP.restart(); }
    if (input == "2") {
      flash.begin("files", false);
      flash.clear();
      flash.end();
      for (int i = 0; i < MAX_FILES; i++) fs[i].used = false;
      statusMessage = "Reset done!";
      messageTimeout = millis() + 2000;
      currentScreen = SCREEN_DESKTOP;
    }
    return;
  }
}

void renderSystem() {
  switch (currentScreen) {
    case SCREEN_DESKTOP: drawDesktop(); break;
    case SCREEN_WEATHER: drawWeather(); break;
    case SCREEN_CALENDAR: drawCalendar(); break;
    case SCREEN_GAME: drawSnakeBoard(); break;
    case SCREEN_CALCULATOR: drawCalculator(); break;
    case SCREEN_FILES: drawFileManager(); break;
    case SCREEN_SETTINGS: drawSettings(); break;
    case SCREEN_TEXT_EDITOR: drawTextEditor(); break;
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  for (int i = 0; i < MAX_FILES; i++) fs[i].used = false;
  loadFilesFromFlash();
  WiFi.begin(ssid, password);
  unsigned long startAttempt = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - startAttempt < 5000) {
    delay(100);
  }
  if (WiFi.status() == WL_CONNECTED) {
    configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
  }
  randomSeed(analogRead(0));
  renderSystem();
}

void loop() {
  unsigned long currentTime = millis();
  if (currentTime - lastRenderTime > REFRESH_RATE) {
    lastRenderTime = currentTime;
    if (currentScreen == SCREEN_GAME) { updateSnake(); }
    renderSystem();
  }
  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n');
    handleInput(input);
  }
}