#pragma once

#include "../domain/command.hpp"
#include <string>

class Core {
private:
  //// Ports ////
  void(*log)(short, const std::string, const std::string);
  int (*editor)();
  std::vector<exeCommand> *exeCommands;
public:
  Core (void (*inLog)(short, const std::string, const std::string), int (*inEditor)(), std::vector<exeCommand> *inExeCommands){
    log = inLog;
    editor = inEditor;
    exeCommands = inExeCommands;
  }
  void execute(ioCommand inCommand){
    for (exeCommand exe_Command : *exeCommands){
      if (inCommand.name == exe_Command.name){
        log(1, "Core", "Error code: " + std::to_string(exe_Command.function(inCommand.arguments)));
        log(1, "Core", "Argument count: " + std::to_string(inCommand.arguments.size()));
      }
      else {
        log(1, "Core", "Error code: " + std::to_string(editor()));
        log(1, "Core", "Argument count: " + std::to_string(inCommand.arguments.size()));
      } 
    }
  } 
};
