#pragma once

#include <vector>
#include <string>
#include <cstdlib>

class Cursor {
public:
  size_t x = 1;
  size_t y = 1;
  std::string tmp;
  void move_to_left(){ if(x - 1 > 0) { x -= 1; }  };
  void move_to_right(){ x += 1; };
  void move_to_up(){ if(y - 1 > 0) { y -= 1; } };
  void move_to_down(){ y += 1; };
  std::string* return_position(){
    tmp = "\x1b[" + std::to_string(y) + ";" + std::to_string(x) + "H";
    return &tmp;
  };
  int return_lenght() { return tmp.size(); };
};

class Screen {
public:
  size_t terminal_width;
  size_t terminal_height;
  Cursor cursor;
  std::vector<std::string> lines;
};
