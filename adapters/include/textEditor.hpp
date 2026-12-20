#include <cstdio>
#include <cstdint>
#include <csignal>
#include <sys/ioctl.h>
#include <unistd.h>
#include <termios.h>
#include <fstream>
#include <string>

void disable_raw_mode(void);

void resize_hndler(int);

void enable_raw_mode(void);

void display(std::string*, std::string*);

void layout_engine(uint8_t);

void mapping(char);

int editor();
