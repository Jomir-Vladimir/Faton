#include "project_generator.hpp"
#include "logs.hpp"

void debugTokens(std::vector<Token> *tokens){
  for (uint16_t index = 0; index < tokens->size(); index++){
    std::cout << "Token: " <<
                 "line: " << (*tokens)[index].returnIndexLine() << "; "
                 "key: "<< (*tokens)[index].returnKey() << "; "
                 "value:"<<(*tokens)[index].returnValue() << ";\n";
    
  }
}

int fileCheck(std::string fileName) {
  if (std::filesystem::exists(fileName)) { 
    if(fileName == "ProjectConfig.txt") {
      return 0;
    }
    else {
      return 1;
    }
  }
  return 2;
}

int syntaxAnalisis(std::string *mainBuffer, Token *token){
  bool openParathesis = false;                /* create the flag for detect open Parathesis */
  bool closeParathesis = false;               /* create the flag for detect close Parathesis */
  std::string *miniBuffer = new std::string;  /* create mini buffer for split the main buffer */
  for (char chr : *mainBuffer){               /* traversing the main buffer */
    switch(chr){                              /* check char from the main buffer */
    case ')': { if (!closeParathesis){
                  closeParathesis = true;       /* detecting closesing Parathesis */
                  token->setValue(*miniBuffer); /* write mini buffer as value in the token */
                  delete miniBuffer;            //< reset mini buffer
                  miniBuffer = new std::string;//< 
                }
                else {
                  return 4;
                }
                break;}

    case '(': { if (!openParathesis){
                  openParathesis = true;        /* detecting opening Parathesis */
                  token->setKey(*miniBuffer);   /* write mini buffer as key in the token */
                  delete miniBuffer;            //< reset mini buffer
                  miniBuffer = new std::string; //<
                }
                else {
                  return 3;
                }
                break;}
    case ' ': {}
    default : { if (!closeParathesis) {       /* check if closed Parathesis*/
                *miniBuffer += chr; }         /* adding the char on the mini buffer */
                else { return 6; } }
    }
  }
  delete miniBuffer;      /* delete mini buffer*/
  return openParathesis && closeParathesis ? 0 : 7;
}

int lexer(std::string fileName, std::vector<Token> *tokens) {
  std::fstream file(fileName);          /* open file */
  std::string buffer;                   /* create buffer*/
  for(uint16_t indexLine = 0; getline(file, buffer); indexLine++){         /* reading file */
    Token *rawToken = new Token;           /* create raw token */
    uint8_t result = syntaxAnalisis(&buffer, rawToken);   /* check token with tokenCheck function*/
    if (result) {
      delete rawToken;
      return result;  /*return error code*/
    }
    else{
      rawToken->setIndexLine(indexLine);
      tokens->push_back(*rawToken);        /* adding raw token on tokens list */
      delete rawToken;                     /* reset raw token */
      
    }
  }
  Logger::Log(TRACE, "lexer", "good");
  return 0; 
}

int project_generator(std::vector<std::string> arguments){
  std::vector<Token>tokens; /* creat tokens list */
  int result = fileCheck(arguments.back());  /* call fileCheck function for checking file */
  if (result) {
    return result;             /*return error code*/
  }
  else{ result = lexer(arguments.back(), &tokens); }
              /* ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^ 
                      read error code by lexer             */ 

  if (result == 0){
    for (uint8_t index = 0; index < tokens.size(); index++){
      if (tokens[index].compareKey("dir")){
        std::filesystem::create_directory(tokens[index].returnValue());
      }
      if (tokens[index].compareKey("file")) {
        std::ofstream file(tokens[index].returnValue());
        file.close();
      } 
    }
    Logger::Log(TRACE, "project_generator", "good");
  }
  
  return result;
}
