#include "project_generator.hpp"
#include "logs.hpp"

namespace fs = std::filesystem

int fileCheck(std::string fileName) {
  if (fs::exists(fileName)) {  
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
      else { return 4; }                                  /* return error code */
      break;
    }
    case '(': {
      if (!openParathesis){                               /* detecting opening Parathesis */
        openParathesis = true;                  
        token->setKey(*miniBuffer);                       /* write mini buffer as key in the token */
        delete miniBuffer;                                //< reset mini buffer
        miniBuffer = new std::string;                     //<
      }
      else { return 3; }                                  /* return error code */
      break;
    }
    case ' ': {}
    default : {
      if (!closeParathesis) {                             /* check if closed Parathesis*/
        *miniBuffer += chr;                               /* adding the char on the mini buffer */
      }         
      else { return 6; }                                  /* return error code */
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
    uint8_t errorCode = syntaxAnalisis(&buffer, rawToken);               /* check token with tokenCheck function*/
    if (errorCode) {
      delete rawToken;                                                /* reset raw token */
      return errorCode;                                               /* return error code */
    }
    else{
      rawToken->setIndexLine(indexLine);
      tokens->push_back(*rawToken);                                   /* adding raw token on tokens list */
      delete rawToken;                                                /* reset raw token */ 
    }
  }
  Logger::Log(TRACE, "lexer", "good");
  return 0;
}

int project_generator(std::vector<std::string> arguments){
  std::vector<Token>tokens;                                           /* creat tokens list */
  uint8_t errorCode = fileCheck(arguments.back());                    /* call fileCheck function for checking file */
  if (errorCode) {
    return errorCode;                                                 /* return error code */
  }
  
  else{ errorCode = lexer(arguments.back(), &tokens); }               /* read error code by lexer */ 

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
    Logger::Log(TRACE, "project-generator", "good");
  }
  
  return errorCode;
}
