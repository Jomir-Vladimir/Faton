#pragma once

#include <vector>
#include <string>
#include <cstdint>

class Line {
public:
  unsigned short index;
  std::string characters;
};

class Cursor {
private:
  unsigned short x = 1;
  unsigned short y = 1;
  std::string tmp;
public:
  void move_to_left(){ if(x > 0) { x -= 1; }  };
  void move_to_right(){ x += 1; };
  void move_to_up(){ if(y > 0) { y -= 1; } };
  void move_to_down(){ y += 1; };
  std::string* return_position(){
    tmp = "\x1b[" + std::to_string(y) + ";" + std::to_string(x) + "H";
    return &tmp;
  };
  int return_lenght() { return tmp.size(); };
};

class Screen {
public:
  uint8_t terminal_width;
  uint8_t terminal_height;
  Cursor cursor;
  std::vector<Line> lines;
};
