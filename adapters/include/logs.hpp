#include <format>
#include <string>
#include <fstream>
#include <filesystem>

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
    std::string strLevel; std::fstream file;
    file.open(pth.string() + "/.Project/currentLog.log", std::ios::app);
    switch(level) {
    case TRACE:   { strLevel = "TRACE"; break; }
    case DEBUG:   { strLevel = "DEBUG"; break; }
    case INFO:    { strLevel = "INFO"; break; }
    case WARNING: { strLevel = "WARNING"; break; }
    case ERROR:   { strLevel = "ERROR"; break; }
    case FATAL:   { strLevel = "FATAL"; break; }
    }
    file << format("[{}][{}]: {}\n", strLevel, module, message);
    file.close();
  }
};
