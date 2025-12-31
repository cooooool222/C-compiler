/* Given Part for Building a Parser
 * for the Basic Perl-Like Language (BPL)
 * GivenParserPart.cpp
 * Programming Assignment 2
 * Fall 2025
*/

#include "parser.h"

map<string, bool> defVar;
map<string, Token> SymTable;


static int error_count = 0;

int ErrCount()
{
    return error_count;
}

void ParseError(int line, string msg)
{
	++error_count;
	cout << error_count << ". Line " << line << ": " << msg << endl;
}

void CurrentPrint(LexItem tok) {
	 cout << tok.GetLexeme() << tok.GetToken();
	
}
void something(int pop) {
    cout << pop;
}

namespace Parser {
	bool pushed_back = false;
	LexItem	pushed_token;

	static LexItem GetNextToken(istream& in, int& line) {
		if( pushed_back ) {
			pushed_back = false;
			return pushed_token;
		}
		return getNextToken(in, line);
	}

	static void PushBackToken(LexItem & t) {
		if( pushed_back ) {
			abort();
		}
		pushed_back = true;
		pushed_token = t;	
	}
}

	 bool Prog(istream& in, int& line) {
        bool condition = false;
         
		condition = StmtList(in, line);

		if(!condition) {
           
			return false;
		}
         
         cout <<"Declared Variables:" << endl;
        auto last = defVar.rbegin();  
for (auto it = defVar.begin(); it != defVar.end(); ++it) {
    if (it->first == last->first) {
        cout << it->first;  
    } else {
        cout << it->first << ", ";
    }
}
         
         
         cout << endl;
         cout <<endl;
         cout<<"DONE" << endl;
        
		
		return true;
	 }
bool  StmtList(istream& in, int& line) {
     bool condition = false;
     
                 
	 condition = Stmt(in,line);
       
	 if(!condition) {
      ParseError(line, " Syntactic error in Program Body Unsuccessful Parsing");
		return false;
	 }


	 LexItem tok =  Parser::GetNextToken(in,line);
    
    
              
	 if(tok != SEMICOL) {
		ParseError(line-1, "Missing semicolon at end of Statement");
		return false;
	 } 

	 tok = Parser::GetNextToken(in,line);
   

	 if(tok == RBRACES || tok == DONE) {
		Parser::PushBackToken(tok);
		return true; 
	 } 
    if(tok == ELSE) {
        ParseError(line, "Illegal If Statement Else-Clause");
         return false;
    }
    
	
  Parser::PushBackToken(tok);
	condition = StmtList(in,line);
  
	 return condition;

	 

}
 bool Stmt(istream& in, int& line) {     
       bool condition = false;

	    LexItem tok = Parser::GetNextToken(in,line);

     

		if(tok == IF) {
			condition = IfStmt(in, line);
			if(!condition) {
                ParseError(line, "Incorrect If-Statement");
				return false;
			}
		} else if(tok == PRINTLN) {
			condition = PrintLnStmt(in, line);
			if(!condition) {
                ParseError(line, "Incorrect PrintLn Statement");
				return false;
			}
		} else if(tok == IDENT) {
			Parser::PushBackToken(tok);
            condition = AssignStmt(in,line);
			if(!condition) {
                ParseError(line, "Incorrect Assignment Statement");
				return false;
			}
		}else {
			return false;
		}
                
		return true;

	

 };
 bool PrintLnStmt(istream& in, int& line) {
     bool condition = false;
	  LexItem tok = Parser::GetNextToken(in, line);
	  
	  if(tok != LPAREN) {
		 ParseError(line, "Missing Left Parenthesis of PrintLn Statement" );
		 return false;
	  }
	  condition = ExprList(in, line);
	  if(!condition) {
		return false; 
	  }

	   tok = Parser::GetNextToken(in, line);
	  if(tok != RPAREN) {
		ParseError(line, "Missing RBRACES");
		return false;
		  }

		return true;
 }
bool IfStmt(istream& in, int& line) {
        bool condition = false;
	  LexItem tok = Parser::GetNextToken(in, line);
	
      
      if(tok != LPAREN) {
	    ParseError(line, "Missing L braces");
		 return false;
	  }
      condition = Expr(in,line);

	  if(!condition) {
		return false;
	  }

	  tok = Parser::GetNextToken(in,line);
	  if(tok != RPAREN) {
		  ParseError(line, "Missing Right Parenthesis of If condition");
		  return false;
	  }

	  tok = Parser::GetNextToken(in,line);
	  if(tok != LBRACES) {
		ParseError(line, "Missing left brace for If Statement Clause");
		return false;
	  }
              
	  condition = StmtList(in,line);
          
	  if(!condition) {
          ParseError(line, " Missing Statement for If Statement Clause");
		return false;
	  }

       tok = Parser::GetNextToken(in,line);
      
      if (tok == ELSE) {
        ParseError(line, "Illegal If Statement Else-Clause");
        return false;
    }
	  if(tok != RBRACES) {
         ParseError(line, "illegal");
		 return false; 
	  }

	  tok = Parser::GetNextToken(in,line);
    
         if (tok == ELSE) {
		tok = Parser:: GetNextToken(in,line);
		if(tok != LBRACES) {
			ParseError(line, "Missing LBRACES");
			return false; 
		}
		condition = StmtList(in,line);
		if(!condition)  {
            ParseError(line, "Missing Statement for Else-Clause");
			return false; 
		}
		tok = Parser::GetNextToken(in,line);
		if(tok != RBRACES) {
            
			ParseError(line-1, "Missing right brace for an Else-Clause");
            something(line);
			return false;
		}
		
	  } else {
		Parser::PushBackToken(tok);
	  }
   
	  return true;

}
 bool AssignStmt(istream& in, int& line) {
	bool condition = false;

	condition = Var(in, line);
	if(!condition) {
		return false; 
	}

	condition = AssigOp(in,line);
	if(!condition) {
 
		return false;
	}
	
	condition = Expr(in,line);
	if(!condition) {
        ParseError(line, "Missing Expression in Assignment Statement");
		return false;
	}

	return true;

 }
  bool Var(istream& in, int& line) {

	LexItem tok = Parser::GetNextToken(in,line);


	if(tok != IDENT) {
	
		return false;
	    
	} 
        defVar[tok.GetLexeme()] = true;
		return true;
	}
	    

  
 bool ExprList(istream& in, int& line) {
	bool condition = false;
	condition = Expr(in, line);
	if(!condition) {
		return false; 
	}
	LexItem tok = Parser::GetNextToken(in,line);
	
    if(tok == COMMA) {
		condition = ExprList(in,line);
		if(!condition) {
			return false;
		}
	} else {
      Parser::PushBackToken(tok);
	} 
	return condition;
 }
 bool Expr(istream& in, int& line) {
	bool condition = OrExpr(in, line);

	if(!condition) {
		return false;
	}
	return true;
 }
bool AssigOp(istream& in, int& line) {
	LexItem tok = Parser::GetNextToken(in, line);
	
	if(tok != ASSOP && tok != CADDA && tok != CSUBA && tok != CCATA) {
        ParseError(line, "Missing Assignment Operator");
		return false;
		
	} else {
		return true;
	}
}
 bool OrExpr(istream& in, int& line) {
    bool condition = false;

	condition = AndExpr(in, line);
	if(!condition) {
		return false;
	} 

	LexItem tok = Parser::GetNextToken(in,line);
	
	if(tok == OR) {
		condition = AndExpr(in,line);
		if(!condition) {
			return false;
		}
	} else {
		Parser::PushBackToken(tok);
	}
	return true;

	

 }
 bool AndExpr(istream& in, int& line) {
	bool condition = false; 

	condition = RelExpr(in,line);
	
    if(!condition) {
		return false; 
	}
	LexItem tok = Parser::GetNextToken(in,line);

 
	if(tok == AND) {
		condition = RelExpr(in,line);
		if(!condition) {
			return false; 
		}
	} else {
		Parser::PushBackToken(tok);
	}
	return true;
 }
bool RelExpr(istream& in, int& line) {
	bool condition = AddExpr(in,line);
	if(!condition) {
		return false;
	}

	LexItem tok = Parser::GetNextToken(in,line);
	if(tok == NEQ || tok == SEQ || tok == SLTE || tok == SGT || tok == NLT || tok == NGTE ) {
       condition = AddExpr(in,line);
	   if(!condition) {
		return false;
	   }
	} else {
		Parser::PushBackToken(tok);
	}
	return true;
}
 bool AddExpr(istream& in, int& line) {
	bool condition = false;
	condition = MultExpr(in , line);
	if(!condition) {
       
		return false;
	}

	LexItem tok = Parser::GetNextToken(in,line);
	if(tok == PLUS || tok == MINUS || tok == CAT ) {
		condition = MultExpr(in,line);
		if(!condition) {
            ParseError(line, "Missing operand after an operator");
   
		return false;
	}
	} else {
		Parser::PushBackToken(tok);
	}
	return true;
 }
 bool MultExpr(istream& in, int& line) {
	bool condition = UnaryExpr(in, line);
	if(!condition) {
        ParseError(line, "Missing operand for an operator");
		return false;
	}
	LexItem tok = Parser::GetNextToken(in,line);
	if(tok == MULT || tok == DIV || tok == SREPEAT) {
		condition = MultExpr(in, line);
		if(!condition) {
		return false;
	}
	} else {
		Parser::PushBackToken(tok);
	}
	return condition;
 }
 bool UnaryExpr(istream& in, int& line) {
	bool condition = false;
    LexItem tok = Parser::GetNextToken(in,line);
	if(tok == MINUS) {
		condition = ExponExpr(in, line, MINUS);
		if(!condition) {
		return false;
		}
	} else if(tok == PLUS) {
		condition = ExponExpr(in, line, PLUS);
		if(!condition) {
			return false;
		}
	} else if(tok == NOT) {
		condition = ExponExpr(in, line, NOT);
		if(!condition) {
			return false;
		}
	} else {
       Parser::PushBackToken(tok);
	   condition = ExponExpr(in, line, 1);
       if(!condition) {
		return false;
	   }

	}
	return true;
 }

 bool ExponExpr(istream& in, int& line, int sign) {
	bool condition = false;
    if(sign == MINUS || sign == PLUS || sign == NOT) {
      condition = PrimaryExpr(in, line, sign);
	  if(!condition) {                  

		return false;
	  }
		LexItem tok = Parser::GetNextToken(in,line);
					if(tok == EXPONENT) {
				condition = PrimaryExpr(in, line,sign);
				if(!condition) {
					return false;
				}
			} else {
				Parser::PushBackToken(tok);
			}
		}
	   else if(sign == 1) {
		 condition = PrimaryExpr(in, line, sign);
		 if(!condition) {
			return false;
		 }
		 LexItem tok = Parser::GetNextToken(in,line);
         if(tok == EXPONENT) {
				condition = PrimaryExpr(in, line,sign);
				if(!condition) {
                     ParseError(line, "Missing exponent operand after exponentiation");
                   
                    ParseError(line, "Missing operand after operator");

					return false;
				}
	  }else {
		Parser::PushBackToken(tok);
	  }

	}
	return true;
}
	
	
 
 bool PrimaryExpr(istream& in, int& line, int sign) {
    bool condition = false; 
	LexItem tok = Parser::GetNextToken(in, line);
    
     if(tok == IDENT) {
         if(!defVar[tok.GetLexeme()]) {
             ParseError(line, "Undefined Variable: " + tok.GetLexeme());
             return false;
         }
        return true;
     }

  else if(tok == ICONST || tok == FCONST || tok == IDENT || tok == SCONST) {
		return true; 
	} else if(tok == LPAREN) {
         condition = Expr(in, line);
		 if(!condition) {
             ParseError(line, "Missing expression after Left Parenthesis"); 
			return false; 
		 }
		 tok = Parser::GetNextToken(in, line);
		 if(tok != RPAREN) {
             ParseError(line, "Missing right Parenthesis after expression");
			return false;
		 }
		 return condition;
		} else {
			return false;
		}
	}
 



