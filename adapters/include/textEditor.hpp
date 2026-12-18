#include <cstdio>
#include <cstdlib>
#include <unistd.h>
#include <termios.h>
#include <fstream>
#include <string>

void disableRawMode(void);

void enableRawMode(void);

int editor();
