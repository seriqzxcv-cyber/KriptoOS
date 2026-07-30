if (cmd == "help") { Serial.println("\n+--- KERNEL SHELL COMMANDS -------------+\n| apps, game, time, cal, calc <expr>    |\n| search <word>, weather, ls            |\n| touch <file>, cat <file>, rm <file>   |\n| echo \"text\" > file, reboot           |\n+---------------------------------------+"); return; }
  if (cmd == "apps") { showApps(); return; }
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