#pragma once

#include <vector>
#include <string>

class Line {
public:
  int index;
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
  const char* return_position(){
    tmp = "\x1b[" + std::to_string(y) + ";" + std::to_string(x) + "H";
    return tmp.c_str();
  };
  int return_lenght() { return tmp.size(); };
};

class Screen {
public:
  Cursor cursor;
  std::vector<Line> lines;
};
