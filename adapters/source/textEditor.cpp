#include "textEditor.hpp"
#include "display.hpp"

volatile std::sig_atomic_t resized = 0;

struct winsize ws;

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

void resizeHndler(int) {
  resized = 1;
}

void display(std::vector<std::string>* lines, std::string* position){
  write(STDOUT_FILENO, "\x1b[2J", 4);
  write(STDOUT_FILENO, "\x1b[1;1H", 6);
  for (std::string line : *lines){
    write(STDOUT_FILENO, line.c_str(), line.size());
  }
  write(STDOUT_FILENO, position->c_str(), position->size());
}

std::string wrapper(std::string line, uint8_t width) {
  std::string visual_line;
  int i = 1;
  for (int pos = 0; pos < line.size(); pos++) {
    if (pos == (width * i) - i) {
      visual_line += "\\";
      i++;
    }
    visual_line += line[pos];
  }
  return visual_line;
}

void layout_engine(Screen* screen) {
  std::vector<std::string> visual_lines;
  for (Line line : screen->lines) {
    visual_lines.push_back(wrapper(line.characters, screen->terminal_width));
  }
  display(&visual_lines, screen->cursor.return_position());
}

void mapping(Screen* screen, char input) {
  switch(input){
    case 'p': { write(STDOUT_FILENO, "\x1b[2J", 4); screen->lines[0].characters.clear(); break; }
    case '\x1b': {
      char seq[2];
      read(STDIN_FILENO, &seq[0], 1);
      read(STDIN_FILENO, &seq[1], 1);
      if(seq[0] == '[') {
        if (seq[1] == 'C') { screen->cursor.move_to_right(); }
        if (seq[1] == 'A') { screen->cursor.move_to_up(); }
        if (seq[1] == 'B') { screen->cursor.move_to_down(); }
        if (seq[1] == 'D') { screen->cursor.move_to_left(); }
      }
      break;
    }
    default: { screen->lines[0].characters += input; }
  }
}

int editor() {
  enableRawMode();

  std::signal(SIGWINCH, resizeHndler);

  ioctl(STDIN_FILENO, TIOCGWINSZ, &ws);

  Screen screen;
  
  screen.terminal_width = ws.ws_col;
  screen.terminal_height = ws.ws_row;
  
  Line line;
  line.index = 0;
  screen.lines.push_back(line);
  
  char input = 'p';

  while (true) {
    if (resized) {
      resized = 0;
      ioctl(STDIN_FILENO, TIOCGWINSZ, &ws);
      screen.terminal_width = ws.ws_col;
      screen.terminal_height = ws.ws_row;
    }
    
    mapping(&screen, input);
    
    if (input == 'q') { break; }

    layout_engine(&screen);

    read(STDIN_FILENO, &input, 1);
  }
  return 0;
}
