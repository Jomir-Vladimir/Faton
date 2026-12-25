#include "textEditor.hpp"
#include "display.hpp"
//asdfghj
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

void display(std::vector<std::string>& lines, std::string& position){
  write(STDOUT_FILENO, "\x1b[2J", 4);
  write(STDOUT_FILENO, "\x1b[1;1H", 6);
  std::string tmp;
  for (unsigned short index = 1; index <= lines.size(); index++){
    tmp = "\x1b[" + std::to_string(index) + ";1H";
    write(STDOUT_FILENO, tmp.c_str(), tmp.size());
    write(STDOUT_FILENO, lines[index - 1].c_str(), lines[index - 1].size());
  }
  write(STDOUT_FILENO, position.c_str(), position.size());
}

std::string wrapper(std::string line, size_t width) {
  std::string visual_line;
  int interval = 1;
  for (int pos = 0; pos < line.size(); pos++) {
    if (pos == (width * interval) - interval) {
      visual_line += "\\";
      interval++;
    }
    visual_line += line[pos];
  }
  return visual_line;
}

void layout_engine(Screen& screen) {
  std::vector<std::string> visual_lines;
  for (unsigned short index = 0; index < screen.lines.size(); index++) {
    visual_lines.push_back(wrapper(screen.lines[index], screen.terminal_width));
  }
  display(visual_lines, screen.cursor.return_position());
}

void write(std::string& line, char input, size_t& cursor_position) {
  if (cursor_position <= line.size()) {
  line = line.substr(0 ,cursor_position - 1) + input + line.substr(cursor_position - 1, line.size());
  }
  else {
    line += input;
  }
}

void backspace(std::string& line, size_t& cursor_position) {
  if (cursor_position <= line.size() && cursor_position != 1) {
  line = line.substr(0 ,cursor_position - 2) + line.substr(cursor_position - 1, line.size());
  }
  else if (cursor_position > line.size()){
    line.pop_back(); 
  }
}

void delet(std::string& line, size_t& cursor_position) {
  if (cursor_position < line.size()) {
  line = line.substr(0 ,cursor_position - 1) + line.substr(cursor_position, line.size());
  }
  else if (cursor_position == line.size()) {
    line.pop_back();
  }
}

void enter(std::vector<std::string>& lines, size_t coordonat, std::string line) {
  lines.push_back("");
  for (size_t i = lines.size() - 1; i > coordonat; i--) {
    if (i - 1 == coordonat) {
      lines[i] = line;
      for (size_t j = 0; j < line.size(); j++){
        lines[i - 1].pop_back();
      }
    }
    else {
      lines[i] = lines[i - 1];
    }
  }
}

void mapping(Screen& screen, char input) {
  switch(input){
  case '\r': {
    enter(
          screen.lines,
          screen.cursor.y - 1,
          screen.lines[screen.cursor.y - 1].substr(screen.cursor.x - 1, screen.lines[screen.cursor.y - 1].size() - 1)
         );
    break; }
    case '\x1b': {
      char seq[3];
      read(STDIN_FILENO, &seq[0], 1);
      read(STDIN_FILENO, &seq[1], 1);
      if(seq[0] == '[') {
        if (seq[1] == 'C') {
          if (screen.cursor.x <= screen.lines[screen.cursor.y - 1].size()) {
            screen.cursor.x += 1;;
          }
        }
        if (seq[1] == 'A') {
          if(screen.cursor.y - 1 > 0) { screen.cursor.y -= 1; };
          if (screen.cursor.x > screen.lines[screen.cursor.y - 1].size()) {
            screen.cursor.x = screen.lines[screen.cursor.y - 1].size() + 1;
          }
        }
        if (seq[1] == 'B') {
          if (screen.cursor.y < screen.lines.size()) {
            screen.cursor.y += 1;
            if (screen.cursor.x > screen.lines[screen.cursor.y - 1].size()) {
              screen.cursor.x = screen.lines[screen.cursor.y - 1].size() + 1;
            }
          }
        }
        if (seq[1] == 'D') { if(screen.cursor.x - 1 > 0) { screen.cursor.x -= 1; } }
      }
      break;
    }
  case '\x7f' : {
    if (!screen.lines[screen.cursor.y - 1].empty()) {
      backspace(screen.lines[screen.cursor.y - 1], screen.cursor.x); if(screen.cursor.x - 1 > 0) { screen.cursor.x -= 1; }
    }
    break;
  }
  case '~' : {
    if (!screen.lines[screen.cursor.y - 1].empty()) {
      delet(screen.lines[screen.cursor.y - 1], screen.cursor.x);
    }
    break;
  } 
  default: { write(screen.lines[screen.cursor.y - 1], input, screen.cursor.x); screen.cursor.x += 1; }
  }
}

void load_file(std::vector<std::string>& lines, std::string file_name) {
  std::ifstream file(file_name);
  std::string line;
  while (getline(file, line)){
    lines.push_back(line);
  }
  if (file.eof()) {
    lines.push_back("");
  }
  file.close();
}

void write_to_file(std::vector<std::string>& lines, std::string file_name) {
  std::ofstream file(file_name);
  for (int i = 0; i < lines.size(); i++) {
    file << lines[i] << "\n";
  }
}

void editor(std::string file_name) {
  enableRawMode();

  std::signal(SIGWINCH, resizeHndler);

  ioctl(STDIN_FILENO, TIOCGWINSZ, &ws);
  
  Screen screen;

  screen.terminal_width = ws.ws_col;
  screen.terminal_height = ws.ws_row;
  
  char input;
  
  if (std::filesystem::exists(file_name)) {
    load_file(screen.lines, file_name);
  }
  else {
    screen.lines.push_back("");
  }

  struct pollfd pfd;

  pfd.fd = STDIN_FILENO;

  pfd.events = POLLIN;

  int result;
    
  while(true) {

    if (resized) {
      resized = 0;
      ioctl(STDIN_FILENO, TIOCGWINSZ, &ws);
      screen.terminal_width = ws.ws_col;
      screen.terminal_height = ws.ws_row;
    }

    result = poll(&pfd, 1, 1000);
    
    if (result > 0 && (pfd.events & POLLIN)) {
      read(STDIN_FILENO, &input, 1);
      mapping(screen, input);
    }

    if (input == 'q') {
      write_to_file(screen.lines, file_name);
      break;
    }
    
    layout_engine(screen);
    
  }
}
