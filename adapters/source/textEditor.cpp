#include "textEditor.hpp"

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

  char chr;

  while (true) {
    read(STDIN_FILENO, &chr, 1);
    write(STDOUT_FILENO, &chr, 1);
    
  }
  return 0;
}
