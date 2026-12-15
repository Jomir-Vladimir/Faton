#include "project_generator.hpp"
#include "logs.hpp"

namespace fs = std::filesystem;

int fileChecker(std::string fileName) {
  if (fs::exists(fileName)) {  
    if(fileName == "ProjectConfig.txt") {
      return 0;
    }
    else {
      Logger::log(FATAL, "fileChecker", fileName + " is not ProjectConfig.txt file");
      return 1;
    }
  }
  Logger::log(FATAL, "fileChecker", fileName + " not exists");
  return 2;
}

int syntaxAnalisis(std::string *mainBuffer, Token *token){
  bool openParathesis = false;                            /* create the flag for detect open Parathesis */
  bool closeParathesis = false;                           /* create the flag for detect close Parathesis */
  std::string *miniBuffer = new std::string;              /* create mini buffer for split the main buffer */
  for (char chr : *mainBuffer){                           /* traversing the main buffer */
    switch(chr){                                          /* check char from the main buffer */
    case ')': {
      if (!closeParathesis){                              /* detecting closesing Parathesis */
        closeParathesis = true;
        token->setValue(*miniBuffer);                     /* write mini buffer as value in the token */
        delete miniBuffer;                                // < reset mini buffer
        miniBuffer = new std::string;                     // < 
      }
      else {
        Logger::log(ERROR, "syntaxAnalisis", "Line " + std::to_string(token->returnIndexLine()) + ": the parantheses are already closed");
        return 4;
      }                                  /* return error code */
      break;
    }
    case '(': {
      if (!openParathesis){                               /* detecting opening Parathesis */
        openParathesis = true;                  
        if (*miniBuffer == "file" || *miniBuffer == "dir") {
          token->setKey(*miniBuffer);                   /* write mini buffer as value in the token */
        }
        else {
          Logger::log(ERROR, "syntaxAnalisis", "Line " + std::to_string(token->returnIndexLine()) + ": unknown function name");
          return 5;
        }
        delete miniBuffer;                                //< reset mini buffer
        miniBuffer = new std::string;                     //<
      }
      else {
        Logger::log(ERROR, "syntaxAnalisis", "Line " + std::to_string(token->returnIndexLine()) + ": the parantheses are already open");
        return 3;
      }                                  /* return error code */
      break;
    }
    case ' ': {}
    default : {
      if (!closeParathesis) {                             /* check if closed Parathesis*/
        *miniBuffer += chr;                               /* adding the char on the mini buffer */
      }         
      else {
        
        return 6;
      }                                  /* return error code */
    }
    }
  }
  delete miniBuffer;                                      /* delete mini buffer*/
  return openParathesis && closeParathesis ? 0 : 7;       /* return error code */
}

int lexer(std::string fileName, std::vector<Token> *tokens) {
  std::fstream file(fileName);                                        /* open file */
  std::string buffer;                                                 /* create buffer*/
  for(uint16_t indexLine = 0; getline(file, buffer); indexLine++){    /* reading file */
    Token *rawToken = new Token;                                      /* create raw token */
    rawToken->setIndexLine(indexLine);
    uint8_t errorCode = syntaxAnalisis(&buffer, rawToken);            /* check token with tokenCheck function*/
    if (errorCode) {
      delete rawToken;                                                /* reset raw token */
      return errorCode;                                               /* return error code */
    }
    else{
      tokens->push_back(*rawToken);                                   /* adding raw token on tokens list */
      delete rawToken;                                                /* reset raw token */ 
    }
  }
  
  return 0;
}

int project_generator(std::vector<std::string> arguments){
  std::vector<Token>tokens;                                           /* creat tokens list */
  uint8_t errorCode = fileChecker(arguments.back());                    /* call fileCheck function for checking file */
  if (errorCode) {
    return errorCode;                                                 /* return error code */
  }
  
  else{
    fs::create_directory(".Project");
    errorCode = lexer(arguments.back(), &tokens);                 /* read error code by lexer */ 
  }
  if (errorCode == 0){                                                /* check error code */
    
    for (uint8_t index = 0; index < tokens.size(); index++){          
      if (tokens[index].compareKey("dir")){                           /* check token key */
        fs::create_directory(tokens[index].returnValue());            /* create directory */
      }
      if (tokens[index].compareKey("file")) {                         /* check tokn key */
        std::ofstream file(tokens[index].returnValue());              /* create file */
        file.close();
      } 
    }
  }
  
  return errorCode;
}
