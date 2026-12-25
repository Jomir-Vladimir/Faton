#pragma once
#include <cstdint>
#include <cstdlib>
#include <csignal>
#include <poll.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <termios.h>
#include <fstream>
#include <filesystem>
#include <string>

void editor(std::string);
