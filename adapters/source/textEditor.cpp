#include "textEditor.hpp"
#include "display.hpp"
struct termios original;

void disableRawMode(void) {
  tcsetattr(STDIN_FILENO, TCSAFLUSH, &original);  
}

void enableRawMode(void) {
  tcgetattr(STDIN_FILENO, &original);

  atexit(disableRawMode);

  struct termios raw = original;

  cfmakeraw(&raw);

  tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

int editor() {
  enableRawMode();

  Screen screen;

  Line line;
  line.index = 0;
  screen.lines.push_back(line);
  
  char chr;

  
  while (true) {
    read(STDIN_FILENO, &chr, 1);
    switch(chr){
    case 'p': { write(STDOUT_FILENO, "\x1b[2J", 4); screen.lines[0].characters = ""; break; }
    case '\x1b': {
      char seq[2];
      read(STDIN_FILENO, &seq[0], 1);
      read(STDIN_FILENO, &seq[1], 1);
      if(seq[0] == '[') {
        if (seq[1] == 'C') { screen.cursor.move_to_right(); }
        if (seq[1] == 'A') { screen.cursor.move_to_up(); }
        if (seq[1] == 'B') { screen.cursor.move_to_down(); }
        if (seq[1] == 'D') { screen.cursor.move_to_left(); }
      }
       break;
    }
    default: { screen.lines[0].characters += chr; }
    }
    if (chr == 'q') { return 0; }
    write(STDOUT_FILENO, "\x1b[2J", 4);
    write(STDOUT_FILENO, "\x1b[1;1H", 6);
    write(STDOUT_FILENO, screen.lines[0].characters.c_str(), screen.lines[0].characters.size());
    write(STDOUT_FILENO, screen.cursor.return_position(), screen.cursor.return_lenght());
  }
  return 0;
}
