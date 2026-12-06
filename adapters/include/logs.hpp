#include <format>
#include <string>
#include <fstream>
#include <filesystem>
#include <ctime>

namespace fs = std::filesystem;

enum{
  TRACE,
  DEBUG,
  INFO,
  WARNING,
  ERROR,
  FATAL
};

class Logger {
public:
  static void Log(
              short level,
              const std::string module,
              const std::string message
              ) {
    fs::path pth = fs::current_path();
    bool flag = false;
    do{
      for (fs::path p : fs::directory_iterator(pth)) {
        if (p.filename() == ".Project"){
          flag = true;
        }
      }
      if (!flag){pth = pth.parent_path();} 
    }while(!flag);
    std::string strLevel;
    std::fstream file; 
    file.open(pth.string() + "/.Project/lastLog.log", std::ios::app);
    
    switch(level) {
    case TRACE:   { strLevel = "TRACE"; break; }
    case DEBUG:   { strLevel = "DEBUG"; break; }
    case INFO:    { strLevel = "INFO"; break; }
    case WARNING: { strLevel = "WARNING"; break; }
    case ERROR:   { strLevel = "ERROR"; break; }
    case FATAL:   { strLevel = "FATAL"; break; }
    }
    time_t now = time(nullptr);
    struct tm *local_time = localtime(&now);
    unsigned short years = local_time->tm_year + 1900;
    unsigned short month = local_time->tm_mon + 1;
    unsigned short day = local_time->tm_mday;
    unsigned short hours = local_time->tm_hour;
    unsigned short minutes = local_time->tm_min;
    file << format("[{}:{}:{}][{}:{}][{}][{}]: {}\n", day, month, years, hours, minutes, strLevel, module, message);
    file.close();
  }
};
