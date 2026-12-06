#pragma once

#include <string>

enum class logLevel{
  TRACE,
  DEBUG,
  INFO,
  ERROR,
  FATAL,
};

class Logger{
public:
  static void log(logLevel level, const std::string modul, const std::string message){
    
  };
};
