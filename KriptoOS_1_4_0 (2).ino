#include <Arduino.h>
#include <Preferences.h>
#include <WiFi.h>      
#include "time.h"      

#define VERSION "1.4.0"
#define MAX_FILES 10

const char* ssid     = "ВАШЕ_ИМЯ_WI-FI";      
const char* password = "ВАШ_ПАРОЛЬ_WI-FI";    

const long  gmtOffset_sec = 3 * 3600; 
const int   daylightOffset_sec = 0; 
const char* ntpServer = "pool.ntp.org";

Preferences flash;
String pwd = "";
bool locked = true;
bool hasPwd = false;

struct File {
  String name;
  String content;
  bool used;
};

File fs[MAX_FILES];

// --- ИСПРАВЛЕНО: Теперь это полноценные массивы для координат тела змейки ---
bool gameActive = false;
const int boardSize = 10;
int snakeX[100]; 
int snakeY[100]; 
int snakeLength = 3;
int fruitX, fruitY;
int dirX = 1, dirY = 0;Serial.println("| * Background: System Idle (Sleeping)  |");
  }
  Serial.println("|=======================================|");
  Serial.println("'======================================='");
}

void openWeatherWidget() {
  Serial.println("\n+---------------------------------------+");
  Serial.println("| [WEATHER MODULE] Opening forecast...  |");
  Serial.println("+---------------------------------------+");
  Serial.println("  URL: https://yandex.ru          ");
  Serial.println("+---------------------------------------+");
}

void runCalculator(String expr) {
  expr.trim(); if (expr.length() == 0) { Serial.println("Usage: calc 25 * 4"); return; }
  int opPos = -1; char op = ' '; char operators[] = {'+', '-', '*', '/'};
  for (int i = 0; i < 4; i++) { opPos = expr.indexOf(operators[i]); if (opPos != -1) { op = operators[i]; break; } }
  if (opPos == -1) { Serial.println("[ERR] Use: +, -, *, /"); return; }
  String sNum1 = expr.substring(0, opPos); String sNum2 = expr.substring(opPos + 1);
  sNum1.trim(); sNum2.trim(); if (sNum1.length() == 0 || sNum2.length() == 0) return;
  float num1 = sNum1.toFloat(); float num2 = sNum2.toFloat(); float result = 0;
  if (op == '+') result = num1 + num2;
  else if (op == '-') result = num1 - num2;
  else if (op == '*') result = num1 * num2;
  else if (op == '/') { if (num2 == 0) return; result = num1 / num2; }
  Serial.println("\n+--- CALCULATOR ------------------------+");
  Serial.printf("|  Math expression: %-19s |\n", expr.c_str());
  Serial.printf("|  Result:          %-19.2f |\n", result);
  Serial.println("+---------------------------------------+");
}

void printCalendar() {
  struct tm timeinfo;
  int year = 2026, month = 7; 
  if(getLocalTime(&timeinfo)) { year = timeinfo.tm_year + 1900; month = timeinfo.tm_mon + 1; }
  const char* months[] = {"January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December"};
  int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) daysInMonth[1] = 29; 
  int d = 1, m = month, y = year;
  if (m < 3) { m += 12; y--; }
  int weekday = (d + 2*m + 3*(m+1)/5 + y + y/4 - y/100 + y/400 + 1) % 7;
  weekday = (weekday + 5) % 7; 
  Serial.println("\n+--- CALENDAR COMPONENT ----------------+");
  Serial.printf("|             %s %-18d |\n", months[month-1], year);
  Serial.println("+---------------------------------------+");
  Serial.println("  Mon  Tue  Wed  Thu  Fri  Sat  Sun     ");
  for (int i = 0; i < weekday; i++) Serial.print("     ");
  for (int day = 1; day <= daysInMonth[month-1]; day++) {
    Serial.printf("%5d", day);
    if ((day + weekday) % 7 == 0 || day == daysInMonth[month-1]) Serial.println();
  }
  Serial.println("\n+---------------------------------------+");
}

void initSnake() {
  snakeLength = 3;
  snakeX[0] = 5; snakeY[0] = 5; // Голова
  snakeX[1] = 4; snakeY[1] = 5;
  snakeX[2] = 3; snakeY[2] = 5;
  dirX = 1; dirY = 0;
  fruitX = random(0, boardSize);
  fruitY = random(0, boardSize);
  gameActive = true;
}

void drawSnakeBoard() {
  Serial.println("\n+--- KRIPTOSNAKE v1.0 ---------------+");
  for (int y = 0; y < boardSize; y++) {
    Serial.print("| ");
    for (int x = 0; x < boardSize; x++) {
      bool isPrinted = false;
      if (x == snakeX[0] && y == snakeY[0]) { Serial.print("O "); isPrinted = true; } 
      else if (x == fruitX && y == fruitY) { Serial.print("X "); isPrinted = true; }  
      else {
        for (int i = 1; i < snakeLength; i++) {
          if (x == snakeX[i] && y == snakeY[i]) { Serial.print("o "); isPrinted = true; break; } 
        }
      }
      if (!isPrinted) Serial.print(". "); 
    }
    Serial.println("|");
  }
  Serial.println("+-------------------------------------+");
  Serial.println("| Controls: w, a, s, d + Enter        |");
  Serial.println("| Type 'exit' to close application    |");
  Serial.println("+-------------------------------------+");
}if (snakeX[0] == fruitX && snakeY[0] == fruitY) {
    if (snakeLength < 100) snakeLength++;
    fruitX = random(0, boardSize); fruitY = random(0, boardSize);
    Serial.println("[YUM!] Delicious! Snake grew bigger!");
  }
  drawSnakeBoard();
}

void parseCommand(String cmd) {
  cmd.trim(); if (cmd.length() == 0) return;
  if (cmd == "help") { Serial.println("\n+--- KERNEL SHELL COMMANDS -------------+\n| apps, status, time, cal, calc <expr>  |\n| search <word>, weather, ls            |\n| touch <file>, cat <file>, rm <file>   |\n| echo \"text\" > file, reboot           |\n+---------------------------------------+"); return; }
  if (cmd == "apps") { showApps(); return; }
  if (cmd == "status" || cmd == "sh") { showNotificationCenter(); return; }
  if (cmd == "game") { initSnake(); drawSnakeBoard(); return; }
  if (cmd == "cal") { printCalendar(); return; }
  if (cmd == "weather") { openWeatherWidget(); return; }
  if (cmd == "ls") { listFiles(); return; }
  if (cmd == "reboot") { saveFiles(); ESP.restart(); return; }
  if (cmd == "time") { Serial.printf("\n[CLOCK SYSTEM] Time: %s\n", getClock().c_str()); return; }
  if (cmd.startsWith("calc ")) { runCalculator(cmd.substring(5)); return; }
  if (cmd.startsWith("search ")) { searchSystem(cmd.substring(7)); return; }
  if (cmd.startsWith("touch ")) {
    String name = cmd.substring(6); name.trim(); int slot = freeSlot();
    if (slot != -1) { fs[slot].name = name; fs[slot].content = ""; fs[slot].used = true; saveFiles(); Serial.printf("[SYSTEM] Created: %s\n", name.c_str()); }
    return;
  }
  if (cmd.startsWith("cat ")) { 
    int idx = findFile(cmd.substring(4)); 
    if (idx != -1) { Serial.printf("\n+--- READING: %-25s +\n", fs[idx].name.c_str()); Serial.println(fs[idx].content); Serial.println("+---------------------------------------+"); } 
    return;
  }
  if (cmd.startsWith("rm ")) { int idx = findFile(cmd.substring(3)); if (idx != -1) { fs[idx].used = false; saveFiles(); Serial.println("[SYSTEM] File deleted."); } return; }
  if (cmd.startsWith("echo ")) {
    int pos = cmd.indexOf('>'); if (pos == -1) return;
    String text = cmd.substring(5, pos); String name = cmd.substring(pos + 1);
    text.trim(); name.trim(); if (text.startsWith("\"") && text.endsWith("\"")) text = text.substring(1, text.length() - 1);
    int idx = findFile(name); if (idx != -1) { fs[idx].content = text; saveFiles(); Serial.println("[SYSTEM] Written successfully."); }
    return;
  }
  Serial.printf("[!] Unknown command: %s\n", cmd.c_str());
}

void loop() {
  if (Serial.available()) {
    String input = Serial.readStringUntil('\n'); input.trim();
    if (locked && hasPwd) { if (input == pwd) { locked = false; playBootAnimation(); showApps(); } return; }
    if (!hasPwd) {
      if (input.length() >= 4) { pwd = input; hasPwd = true; locked = false; flash.putString("pwd", pwd.c_str()); playBootAnimation(); showApps(); }
      return;
    }
    if (input == "lock") { locked = true; Serial.print("[LOCKED]\n"); return; }
    
    if (gameActive) { playSnakeStep(input); Serial.print("snake_game> "); } 
    else { parseCommand(input); Serial.print("kripto_os> "); }
  }
}