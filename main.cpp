#include "core.hpp"
#include "consolOutput.hpp"
#include "stringToCommand.hpp"
#include "project_generator.hpp"
#include "textEditor.hpp"
#include "logs.hpp"

int test(std::vector <std::string> asd){
  std::cout << "succses";
  return true;
}

int main (int argc, char *argv[]){
  std::vector<exeCommand> exeCommands = {
  {"-H", test},
  {"--hex", test},
  {"-G", project_generator},
  {"--generate", project_generator},
  {"-B", test},
  {"--build", test},
  {"-C", test},
  {"--cmake", test},
  {"-Ti", test},
  {"-Te", test}
  };
  Core core(Logger::log, editor, &exeCommands);
  core.execute(toCommand(argv, argc));
  return 0;
}
