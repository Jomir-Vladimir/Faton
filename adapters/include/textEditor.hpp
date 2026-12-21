#pragma once
#include <cstdint>
#include <cstdlib>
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

void layout_engine();

void write(std::string*, char, size_t*);

void mapping(char);

int editor();
