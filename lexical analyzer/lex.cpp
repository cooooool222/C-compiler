#include <iostream>
#include "lex.h"
#include <map>
#include <string>



LexItem getNextToken(istream& in, int& linenum) {

    enum TokState {START, INID, ININT, INFLOAT, INSTRING } lexstate = START;

    char ch;
    string line;
    string lexeme;
         
    while(in.get(ch)) {


        switch(lexstate) {
            case START: 
            lexeme = ch;
                    if(ch == '\n') {
            linenum++;        
        }
             else if(ch == '#') {
                getline(in, line);
                linenum++;
                 break;
             } else if (ch == ' ') {
                 break;
             }
                 else if(isalpha(ch) || ch == '$') {
                lexstate = INID;
                break;
             }else if(isdigit(ch)) {
                lexstate = ININT;
                break;
             }
              else  if(ch == '+') {
                 if(in.peek() == '=') {
                    in.get();
                    lexeme = "+=";
                    return LexItem(CADDA, lexeme, linenum);
                 } else {
                    return LexItem(PLUS, lexeme, linenum);
                 }
             } else if (ch == '"' || ch == '\'') {
                lexstate = INSTRING;
                break;
             } else if(ch  == '<') {
                return LexItem(NLT, lexeme, linenum);
             } else if(ch == '>') {
                if(in.peek() == '=') {
                    in.get();
                    lexeme = ">=";
                    return LexItem(NGTE, lexeme, linenum);
                }
             } else if(ch == '*') {
                if(in.peek() == '*') {
                    in.get();
                    lexeme = "**";
                    return LexItem(EXPONENT, lexeme, linenum);
                } else {
                    return LexItem(MULT, lexeme, linenum);
                }
             } else if(ch == '-') {
                if(in.peek() == '=') {
                    in.get();
                    lexeme = "-=";
                    return LexItem(CSUBA, lexeme, linenum);
                } else {
                    return LexItem(MINUS, lexeme, linenum);
                }

             } else if(ch == '/') {
                    return LexItem(DIV, lexeme, linenum);
                }
                else if(ch == '%') {
                    return LexItem(REM, lexeme, linenum);
                }
                else if(ch == '=') {
                    if(in.peek() == '=') {
                        in.get();
                        lexeme = "==";
                        return LexItem(NEQ, lexeme, linenum);
                    } else {
                        return LexItem(ASSOP, lexeme, linenum);
                    }
                }
                else if(ch == '@') {
                     if(in.peek() == 'E' || in.peek() == 'e') {
                          lexeme += in.get();
                        if(in.peek() == 'Q' || in.peek() == 'q') {
                             lexeme += in.get();
                            return LexItem(SEQ, lexeme, linenum);
                        }
                        }
                        else if(in.peek() == 'L' || in.peek() == 'l') {
                             lexeme += in.get();
                            if(in.peek() == 'E' || in.peek() == 'e') {
                                lexeme += in.get();
                                return LexItem(SLTE, lexeme, linenum);
                            }

                        }
                       else if(in.peek() == 'G' || in.peek() == 'g') {
                           
                             lexeme += in.get();
                            if(in.peek() == 'T' || in.peek() == 't') {
                                lexeme += in.get();
                                in.get();
                                
                                return LexItem(SGT, lexeme, linenum);
                            }
                        }
                        else {
                            return LexItem(ERR, lexeme, linenum);
                        }
                         
                     }
                     else if(ch == '.') {
                        if(in.peek() == 'x') {
                            in.get();
                            if(in.peek() == '.') {
                                in.get();
                                lexeme = ".x.";
                                return LexItem(SREPEAT, lexeme, linenum);
                            }
                        }
                         else if(in.peek() == '=') { 
                            in.get();
                            lexeme = ".=";
                            return LexItem(CCATA, lexeme, linenum);
                        } else {
                            return LexItem(CAT, lexeme, linenum);
                        }
                        }
                    else if(ch == '&') {
                        if(in.peek() == '&') {
                            in.get();
                            lexeme = "&&";
                            return LexItem(AND, lexeme, linenum);
                        }
                    } 
                    else if(ch == '|') {
                        if(in.peek() == '|') {
                            in.get(); 
                            lexeme = "||";
                            return LexItem(OR, lexeme, linenum);
                        }
                    }
                    else if(ch == '!') {
                        return LexItem(NOT, lexeme, linenum);
                    }
                    else if(ch == ',') {
                        return LexItem(COMMA, lexeme, linenum);
                    }
                    else if(ch == ';') {
                        return LexItem(SEMICOL, lexeme, linenum);
                    }
                    else if(ch == '(') {
                        return LexItem(LPAREN, lexeme, linenum);
                    }
                    else if(ch == ')') {
                        return LexItem(RPAREN, lexeme, linenum);
                    }
                    else if(ch == '{') {
                        return LexItem(LBRACES, lexeme, linenum);
                    }
                    else if(ch == '}') {
                        return LexItem(RBRACES, lexeme, linenum);
                    } else if( ch == '_') {
                        return LexItem(ERR, lexeme, linenum);
                    }
                    
                 

                        break;
                  
                
             case INID:

             if(isalpha(ch) || ch == '_' || isdigit(ch) || ch ==  '$' )  {
                lexeme += ch;
             } else {
                in.putback(ch);
                return  id_or_kw(lexeme, linenum);
                
             }
             break;

            
            case ININT: 
            
                    if(isdigit(ch)) {
                lexeme+=ch;
                     
               
             } else if(ch == '.') {
                  if(isdigit(in.peek())) {
                   lexeme+= ch;
                   lexstate = INFLOAT;
                   break;
                  } else {
                    in.putback(ch);
                    return LexItem(FCONST, lexeme, linenum);
                  }
                } else if(ch == 'e' ||  ch == 'E') {
                     if(isdigit(in.peek())) {
                         in.putback(ch);
                         return LexItem(ICONST, lexeme, linenum);
                     }
                    }
                else {
                in.putback(ch); 
                return  LexItem(ICONST, lexeme, linenum);
                }
                   break;
                    
             

          
            
            case INFLOAT: 
            
                if(isdigit(ch) || ch == 'e' || ch == 'E'|| ch == '+' || ch == '-') {
                    lexeme+=ch;
                } else if(ch == '.' ) {
                    lexeme += ch;
                    return LexItem(ERR, lexeme, linenum);
                }
                 else {
                    in.putback(ch);
                    return LexItem(FCONST, lexeme, linenum);
                }
                   break;
            
            case INSTRING: 
            
                if(lexeme[0] == '\"') {
                 if (ch == '\n') {
    
        return LexItem(ERR, lexeme, linenum);
    }
    else if (ch == '"') {
        lexeme += ch;
        lexeme = lexeme.substr(1, lexeme.length() - 2);
        lexstate = START;
        return LexItem(SCONST, lexeme, linenum);
    }
    else {
        lexeme += ch;
    }
                }
                
        
                

                if(lexeme[0] == '\'') {
                    if (ch == '\n') {
      
    
        return LexItem(ERR, lexeme, linenum);
    }
    else if (ch == '\'') {
        lexeme += ch;
        lexeme = lexeme.substr(1, lexeme.length() - 2);
        lexstate = START;
        return LexItem(SCONST, lexeme, linenum);
    }
    else {
        lexeme += ch;
    }
                }
                break;
            }
      
        } 
        return LexItem(DONE, lexeme, linenum);

    }
        
    
  
    
        
        

        
        
        

    ostream& operator<<(ostream& out, const LexItem& tok) {
        string lexeme = tok.GetLexeme();
        int linenum = tok.GetLinenum();
        Token token = tok.GetToken();


        switch(token) {
            case FCONST:
        out << "FCONST: [" << lexeme << "]" << endl;
        break;
    case SCONST: 
        out << "SCONST: <" << lexeme << ">" << endl;
        break;
    case IDENT: 
        out << "IDENT: (" << lexeme << ")" << endl;
        break;
    case ERR:
        out << "ERR: Error-Unrecognized Lexeme {" << lexeme << "} in line " << linenum+1 << endl;
        break;
    case CAT:
        out << "CAT: \"" << lexeme << "\"" << endl;
        break;
    case ICONST:
        out << "ICONST: [" << lexeme << "]" << endl;
        break; 
    case COMMA:
        out << "COMMA: \"" << lexeme << "\"" << endl;
        break;
    case MINUS:
        out << "MINUS: \"" << lexeme << "\"" << endl;
        break;
    case PLUS: 
        out << "PLUS: \"" << lexeme << "\"" << endl;
        break;
    case LPAREN:
        out << "LPAREN: \"" << lexeme << "\"" << endl;
        break;
    case RPAREN: 
        out << "RPAREN: \"" << lexeme << "\"" << endl;
        break;
    case LBRACES:
        out << "LBRACES: \"" << lexeme << "\"" << endl;
        break;
    case RBRACES:
        out << "RBRACES: \"" << lexeme << "\"" << endl;
        break;
    case SEMICOL:
        out << "SEMICOL: \"" << lexeme << "\"" << endl;
        break;
    case DIV:
        out << "DIV: \"" << lexeme << "\"" << endl;
        break;
    case REM:
        out << "REM: \"" << lexeme << "\"" << endl;
        break;
    case EXPONENT:
        out << "EXPONENT: \"" << lexeme << "\"" << endl;
        break;
    case AND:
        out << "AND: \"" << lexeme << "\"" << endl;
        break;
    case OR:
        out << "OR: \"" << lexeme << "\"" << endl;
        break;
    case NOT:
        out << "NOT: \"" << lexeme << "\"" << endl;
        break;
    case ASSOP:
        out << "ASSOP: \"" << lexeme << "\"" << endl;
        break;
    case CADDA:
        out << "CADDA: \"" << lexeme << "\"" << endl;
        break;
    case CSUBA:
        out << "CSUBA: \"" << lexeme << "\"" << endl;
        break;
    case CCATA:
        out << "CCATA: \"" << lexeme << "\"" << endl;
        break;
    case SLTE:
        out << "SLTE: \"" << lexeme << "\"" << endl;
        break;
    case SGT:
        out << "SGT: \"" << lexeme << "\"" << endl;
        break;
    case NEQ:
        out << "NEQ: \"" << lexeme << "\"" << endl;
        break;
    case SEQ:
        out << "SEQ: \"" << lexeme << "\"" << endl;
        break;
    case NLT:
        out << "NLT: \"" << lexeme << "\"" << endl;
        break;
    case NGTE:
        out << "NGTE: \"" << lexeme << "\"" << endl;
        break;
    case SREPEAT:
        out << "SREPEAT: \"" << lexeme << "\"" << endl;
        break;
    case PRINTLN: 
        out << "PRINTLN: \"" << lexeme << "\"" << endl;
        break;
    case ELSE: 
        out << "ELSE: \"" << lexeme << "\"" << endl;
        break;
    case MULT: 
        out << "MULT: \"" << lexeme << "\"" << endl;
        break;
    case IF:
        out << "IF: \"" << lexeme << "\"" << endl;
        break;
    case DONE: 
        out << "DONE" << endl;
        break;
        }
        return out;
    }
    
   LexItem id_or_kw(const string& lexeme, int linenum) {
      
        map<string, Token> myMap;
          myMap.insert(pair<string, Token>("if", IF));
          myMap.insert(pair<string, Token>("PRINTln", PRINTLN));
          myMap.insert(pair<string, Token>("println", PRINTLN));
          myMap.insert(pair<string, Token>("Else", ELSE));
          myMap.insert(pair<string, Token>("else", ELSE));

                    
          if(myMap.find(lexeme) != myMap.end() ) {
            return LexItem(myMap[lexeme], lexeme, linenum);
          } else {
            return LexItem(IDENT, lexeme, linenum);
          }
        


     }
       
     
           

