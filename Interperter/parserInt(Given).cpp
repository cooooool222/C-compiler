/* Implementation of Recursive-Descent Parser
 * for the Basic Perl-Like Language (BPL)
 * parse.cpp
 * Programming Assignment 2
 * Fall 2025
*/

#include "parserInt.h"




map<string, bool> defVar;
map<string, Token> SymTable;
map<string, Value> TempsResults; //Container of temporary locations of Value objects for results of expressions, variables values and constants 
queue <Value> * ValQue; 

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


//Program is: Prog ::= StmtList
bool Prog(istream& in, int& line)
{
	bool f1;
	LexItem tok = Parser::GetNextToken(in, line);
	//cout << "in Prog" << endl;
	//cout << tok << " " << tok.GetLinenum() <<endl;
	
	if(tok.GetToken() == DONE && tok.GetLinenum() <= 1){
		ParseError(line, "Empty File");
		return true;
	}
	Parser::PushBackToken(tok);
	f1 = StmtList(in, line); 
			
	if(!f1) 
	{
		return false;
	}
	else 
	{
		
		cout << endl <<endl;
		cout << "DONE" << endl;	
		return true;
	}	
}//End of Prog

//StmtList ::= Stmt; { Stmt; }
bool StmtList(istream& in, int& line){
	bool status;
		
	LexItem tok;
	
	status = Stmt(in, line);
	while(status )
	{
		tok = Parser::GetNextToken(in, line);
		if(tok == DONE)
		{
			Parser::PushBackToken(tok);
			return true;
		}
		else if(tok == RBRACES)
		{
			Parser::PushBackToken(tok);
			return true;
		}
		
		if(tok != SEMICOL)
		{
			line--;
			ParseError(line, "Missing semicolon at end of Statement");
			return false;
		}
		
		status = Stmt(in, line);
		
	}
			
	tok = Parser::GetNextToken(in, line);
	
	if(tok == ELSE )
	{
		ParseError(line, "Illegal If Statement Else-Clause");
		return false;
	}
	else if(tok == RBRACES)
	{
		Parser::PushBackToken(tok);
		return true;
	}
	
	else if(tok == DONE && !status)
	{
		
		ParseError(line, "Syntactic error in Program Body");
		return false;
	}
	else
	{
		ParseError(line, "Syntactic error in Program Body");
		return false;
	}
	
}//End of StmtList function

//Stmt ::= AssignStme | PrintLnStmt | IfStmt  
bool Stmt(istream& in, int& line){
	bool status=false;
	
	LexItem t = Parser::GetNextToken(in, line);
	
	switch( t.GetToken() ) {
	case IDENT: 
		Parser::PushBackToken(t);
		status = AssignStmt(in, line);
		if(!status)
		{
			ParseError(line, "Incorrect Assignment Statement");
			return status;
		}
		break;
	case PRINTLN:
		
		status = PrintLnStmt(in, line);
		
		if(!status)
		{
			ParseError(line, "Incorrect PrintLn Statement");
			return status;
		}
		break;
	case IF:  
		status = IfStmt(in, line);
		
		if(!status)
		{
			ParseError(line, "Incorrect If-Statement");
			return status;
		}
		break;
	case ELSE:
		Parser::PushBackToken(t);
		return false;
		break;
	
	case DONE:
		return true;
	default:
		Parser::PushBackToken(t);
		return true;
	}
	return status;
}//End of Stmt function


//PrintLnStmt:= PRINTLN (ExpreList) 
bool PrintLnStmt(istream& in, int& line) {
	LexItem t;
	ValQue = new queue<Value>();
		
	t = Parser::GetNextToken(in, line);
	if( t != LPAREN ) {
		
		ParseError(line, "Missing Left Parenthesis of PrintLn Statement");
		return false;
	
	}
	
	bool ex = ExprList(in, line);


	
	if( !ex ) {
		ParseError(line, "Missing expression list after PrintLn");
        while(!(*ValQue).empty()) {
            ValQue -> pop();
        }
              delete ValQue;
		return false;
	}
    
        while(!(*ValQue).empty()) {
         Value values = (*ValQue).front();
		 cout << values; 
		 ValQue -> pop();
	}
        cout << endl;
	
	t = Parser::GetNextToken(in, line);
	if(t != RPAREN ) {
		
		ParseError(line, "Missing Right Parenthesis of PrintLn Statement");
		return false;
	}

	
	return true;
}//End of PrintlnStmt

//IfStmt:= IF (Expr) '{' StmtList '}' [ Else '{' StmtList '}' ] 

bool IfStmt(istream& in, int& line) {
    Value retVal;
    LexItem t;
    
    
    t = Parser::GetNextToken(in, line);
    if (t != LPAREN) {
        ParseError(line, "Missing Left Parenthesis of If condition");
        return false;
    }
    
    if (!Expr(in, line, retVal)) {
        ParseError(line, "Missing if statement Logic Expression");
        return false;
    }
    bool cond = false;
    if(retVal.IsBool()) {
        cond = retVal.GetBool();
    }else if(retVal.IsString()) {
        if(retVal.GetString() == "true") {
            cond = true;
        } else if(retVal.GetString() == "false") {
            cond = false;
        }
    }

    t = Parser::GetNextToken(in, line);
    if (t != RPAREN) {
        ParseError(line, "Missing Right Parenthesis of If condition");
        return false;
    }

    t = Parser::GetNextToken(in, line);
    if (t != LBRACES) {
        ParseError(line, "Missing left brace for If Statement Clause");
        Parser::PushBackToken(t);
        return false;
    }

    if (cond) {
        if (!StmtList(in, line)) {
            ParseError(line, "Invalid statements in If block");
            return false;
        }
    }
    else {
        int braceCount = 1;
        while (braceCount > 0) {
            t = Parser::GetNextToken(in, line);
            if (t == DONE || t == ERR) {
                ParseError(line, "Unterminated if block");
                return false;
            }
            if (t == LBRACES) braceCount++;
            if (t == RBRACES) braceCount--;
        }
        Parser::PushBackToken(t);
    }

    t = Parser::GetNextToken(in, line);
    if (t != RBRACES) {
        ParseError(line, "Missing right brace for If Statement Clause");
        return false;
    }

    t = Parser::GetNextToken(in, line);
    if (t != ELSE) {
        Parser::PushBackToken(t);
        return true;  // no else
    }

    t = Parser::GetNextToken(in, line);
    if (t != LBRACES) {
        ParseError(line, "Missing left brace for Else-Clause");
        Parser::PushBackToken(t);
        return false;
    }

    if (!cond) {
        if (!StmtList(in, line)) {
            ParseError(line, "Invalid statements in Else block");
            return false;
        }
    }
    else {
        int braceCount = 1;
        while (braceCount > 0) {
            t = Parser::GetNextToken(in, line);
            if (t == DONE || t == ERR) {
                ParseError(line, "Unterminated else block");
                return false;
            }
            if (t == LBRACES) braceCount++;
            if (t == RBRACES) braceCount--;
        }
        Parser::PushBackToken(t); 
    }

    t = Parser::GetNextToken(in, line);
    if (t != RBRACES) {
        ParseError(line, "Missing right brace for Else-Clause");
        return false;
    }

    return true;
}
//Var ::= IDENT
 bool Var(istream& in, int& line, LexItem & idtok)
{
	string identstr;
	
     idtok = Parser::GetNextToken(in, line);
	
	if (idtok == IDENT ){
		identstr = idtok.GetLexeme();
		
		if (!(defVar.find(identstr)->second))
		{
			defVar[identstr] = true;
			
		}	
		return true;
	}
	else if(idtok.GetToken() == ERR){
		ParseError(line, "Unrecognized Input Pattern");
		
		return false;
	}
	
	return false;
}//End of Var

//AssignStmt:= Var AssignOp Expr
bool AssignStmt(istream& in, int& line) {
	bool varstatus = false, status = false;
	LexItem t;
	Value retVal;
    Value value;
	

	
	varstatus = Var( in, line, t);
	string something = t.GetLexeme(); 
     value = TempsResults[t.GetLexeme()];
    
		
	if (varstatus){
		t = Parser::GetNextToken(in, line);
		
		if (t == ASSOP || t == CADDA || t == CSUBA || t == CCATA){
			status = Expr(in, line, retVal);
			
			if(!status) {
				ParseError(line, "Missing Expression in Assignment Statement");
				return status;
			}
            if (retVal.IsBool()) {
    ParseError(line, "Illegal Assignment of a boolean value to a variable.");
    return false;
}
            if(t == CADDA) {
                
                retVal = retVal + value;
            }
            if(t == CSUBA) {
                retVal = value - retVal;
            }
            if(t == CCATA) {
                retVal = value.Catenate(retVal);
             
            }
            
            
           
           
            
			TempsResults[something] = retVal;
			
		}
		else if(t.GetToken() == ERR){
			ParseError(line, "Unrecognized Input Pattern");
			cout << "(" << t.GetLexeme() << ")" << endl;
			return false;
		}
		else {
			ParseError(line, "Missing Assignment Operator");
			return false;
		}
	}
	else {
		ParseError(line, "Missing Left-Hand Side Variable in Assignment statement");
		return false;
	}
	return status;	
}//End of AssignStmt

//ExprList:= Expr {,Expr}
bool ExprList(istream& in, int& line) {
	bool status = false;
	Value retval; 
	
	status = Expr(in, line, retval);
	if(!status){
		ParseError(line, "Missing Expression");
		return false;
	}
    
	ValQue->push(retval);
	
	LexItem tok = Parser::GetNextToken(in, line);
	
	if (tok == COMMA) {
		
		status = ExprList(in, line);
		
	}
	else if(tok.GetToken() == ERR){
		ParseError(line, "Unrecognized Input Pattern");
		cout << "(" << tok.GetLexeme() << ")" << endl;
		return false;
	}
	else{
		Parser::PushBackToken(tok);
		return true;
	}
	return status;
}//End of ExprList

//Expr ::= OrExpr ::= AndExpr { || AndExpr }
bool Expr(istream& in, int& line, Value & retVal) {
	
	LexItem tok;
	Value tval1, tval2;
	bool t1 = AndExpr(in, line, tval1);
		
	if( !t1 ) {
		return false;
	}
    retVal = tval1;
	
	tok = Parser::GetNextToken(in, line);
	if(tok.GetToken() == ERR){
		ParseError(line, "Unrecognized Input Pattern");
		cout << "(" << tok.GetLexeme() << ")" << endl;
		return false;
	}
	while ( tok == OR  ) 
	{
		t1 = AndExpr(in, line, tval2);
		if( !t1 ) 
		{
			ParseError(line, "Missing operand after OR operator");
			return false;
		}
		retVal = (retVal || tval2);
		
		tok = Parser::GetNextToken(in, line);
		if(tok.GetToken() == ERR){
			ParseError(line, "Unrecognized Input Pattern");
			cout << "(" << tok.GetLexeme() << ")" << endl;
			return false;
		}		
		
	}
	Parser::PushBackToken(tok);
	return true;
}//End of OrExpr or Expr

//	AndExpr ::= RelExpr  [ && RelExpr ]
 bool AndExpr(istream& in, int& line, Value & retVal) {
	LexItem tok;
	Value tval1, tval2;

	bool t1 = RelExpr(in, line, tval1);
     
		
	if( !t1 ) {
		return false;
	}
    retVal = tval1;
	
	tok = Parser::GetNextToken(in, line);
	if(tok.GetToken() == ERR){
		ParseError(line, "Unrecognized Input Pattern");
		cout << "(" << tok.GetLexeme() << ")" << endl;
		return false;
	}
	while ( tok == AND  ) 
	{
		t1 = RelExpr(in, line, tval2);
		if( !t1 ) 
		{
			ParseError(line, "Missing operand after AND operator");
			return false;
		}
		retVal = (tval1 && tval2);
		tok = Parser::GetNextToken(in, line);
		if(tok.GetToken() == ERR){
			ParseError(line, "Unrecognized Input Pattern");
			cout << "(" << tok.GetLexeme() << ")" << endl;
			return false;
		}		
		
	}
	Parser::PushBackToken(tok);
	return true;
}//End of AndExpr

//RelExpr ::= AddExpr  [ ( @le | @gt | @eq | < | >= | == ) AddExpr ]
 bool RelExpr(istream& in, int& line, Value & retVal) {
	LexItem tok;
	Value tval1, tval2;
	bool t1 = AddExpr(in, line, tval1);
		
	if( !t1 ) {
		return false;
	}
     retVal = tval1;
	
	tok = Parser::GetNextToken(in, line);
	if(tok.GetToken() == ERR){
		ParseError(line, "Unrecognized Input Pattern");
		cout << "(" << tok.GetLexeme() << ")" << endl;
		return false;
	}
	if ( tok == NGTE || tok == NLT || tok == NEQ || tok == SLTE || tok == SGT || tok == SEQ ) 
	{
		t1 = AddExpr(in, line, tval2);
		if( !t1 ) 
		{
			ParseError(line, "Missing operand after a relational operator");
			return false;
		}
         
		if(tok == NGTE) {
			retVal = retVal >= tval2;
		}else if (tok == NLT) {
			retVal = retVal < tval2;
            if(retVal.IsErr()) {
               ParseError(line, "Illegal relational operation");
			return false;
            }
		}else if (tok == NEQ) {
            retVal = retVal == tval2;
		}else if(tok == SLTE) {
            retVal = retVal.SLE(tval2);
		}else if (tok == SGT ) {
			retVal = retVal.SGT(tval2);
                 if(retVal.IsErr())  {
                        ParseError(line, "Illegal relational operation");
			return false;
                 }
                    
       }else if (tok == SEQ) {
			retVal = retVal.SEQ(tval2);
		} 
 		
		tok = Parser::GetNextToken(in, line);
		if(tok.GetToken() == ERR){
			ParseError(line, "Unrecognized Input Pattern");
			cout << "(" << tok.GetLexeme() << ")" << endl;
			return false;
		}		
		
	}
	
	Parser::PushBackToken(tok);
	return true;
}//End of RelExpr

//AddExpr :: MultExpr { ( + | - | .) MultExpr }
bool AddExpr(istream& in, int& line, Value & retVal) {
	Value tval1, tval2;
	bool t1 = MultExpr(in, line, tval1);
	LexItem tok;
	
	if( !t1 ) {
		return false;
	}
    retVal = tval1;
	
	tok = Parser::GetNextToken(in, line);
	if(tok.GetToken() == ERR){
		ParseError(line, "Unrecognized Input Pattern");
		cout << "(" << tok.GetLexeme() << ")" << endl;
		return false;
	}
	while ( tok == PLUS || tok == MINUS || tok == CAT) 
	{
		t1 = MultExpr(in, line, tval2);
		if( !t1 ) 
		{
			ParseError(line, "Missing operand after operator");
			return false;
		}
		
		if(tok == PLUS) {
			retVal = retVal + tval2;
		}else if (tok == MINUS) {
			retVal = retVal - tval2;
            if(retVal.IsErr()) {
                ParseError(line, "Illegal operand type for sign operation");
			return false;
            }
		} else if (tok == CAT) {
			retVal = retVal.Catenate(tval2);
		}
		tok = Parser::GetNextToken(in, line);
		if(tok.GetToken() == ERR){
			ParseError(line, "Unrecognized Input Pattern");
			cout << "(" << tok.GetLexeme() << ")" << endl;
			return false;
		}		
		
	}
	Parser::PushBackToken(tok);
	return true;
}//End of AddExpr

//MultExpr ::= ExponExpr { ( * | / | .x.) ExponExpr }
bool MultExpr(istream& in, int& line, Value & retVal) {
		Value tval1, tval2;
	bool t1 = UnaryExpr(in, line, tval1);
	LexItem tok;
	 
	if( !t1 ) {
		return false;
	}
    
    retVal = tval1;
	
	tok	= Parser::GetNextToken(in, line);
	if(tok.GetToken() == ERR){
			ParseError(line, "Unrecognized Input Pattern");
			cout << "(" << tok.GetLexeme() << ")" << endl;
			return false;
	}
	while ( tok == MULT || tok == DIV  || tok == SREPEAT || tok == REM)
	{
		t1 = UnaryExpr(in, line, tval2);
		
		if( !t1 ) {
			ParseError(line, "Missing operand after operator");
			return false;
		}

		if(tok == MULT) {
			retVal = retVal*tval2;
		} else if(tok == DIV) {
			retVal = retVal/tval2;
		} else if (tok == SREPEAT) {
        
			retVal = retVal.Repeat(tval2);
                
		} else if (tok == REM) {
            retVal = retVal % tval2;
        }
        	if(retVal.IsErr()){
			ParseError(line, "Missing Program");
			return false;
		}
		
		tok	= Parser::GetNextToken(in, line);
		if(tok.GetToken() == ERR){
			ParseError(line, "Unrecognized Input Pattern");
			cout << "(" << tok.GetLexeme() << ")" << endl;
			return false;
		}
		
	}
	Parser::PushBackToken(tok);
	return true;
}//End of MultExpr

//UnaryExpr ::= [( - | + | ! )] ExponExpr 
bool UnaryExpr(istream& in, int& line, Value & retVal){
	LexItem t = Parser::GetNextToken(in, line);
	bool status;
	int sign = 0;
	if(t == MINUS )
	{
		sign = -1;
	}
	else if(t == PLUS)
	{
		sign = 1;
	}
	else if (t == NOT) {
        bool status = UnaryExpr(in, line, retVal);
        if (!status) {
            ParseError(line, "Missing operand after NOT");
            return false;
        }

        retVal = !retVal;
        if(retVal.IsErr()) {
              ParseError(line, "Illegal operand type for sign operation");
            return false;
        }
        return true;
    }else
		Parser::PushBackToken(t);
    
	
    
	status = ExponExpr(in, line, sign, retVal);
	if(!status)
	{    
      
		ParseError(line, "Missing operand for an operator");
		return false;
	}
	return status;
}//End of UnaryExpr

//ExponExpr ::= PrimaryExpr { ** PrimaryExpr }
//enforcing right associativity using right recursiveness
 bool ExponExpr(istream& in, int& line, int sign, Value & retVal)
{
	bool status;
	Value tval1, tval2;
	status = PrimaryExpr(in, line, sign, tval1);
	if( !status ) {
		return false;
	}
     retVal = tval1;
	
	LexItem tok = Parser::GetNextToken(in, line);
	if (tok == EXPONENT)
	{
		status = ExponExpr(in, line, sign, tval2);
		if( !status ) {
			ParseError(line, "Missing exponent operand after exponentiation");
			return false;
		}

        retVal = retVal.Expon(tval2);
        if(retVal.IsErr()) {
            ParseError(line, "Illegal exponentiation operation.");
			return false;
        }
		
		tok	= Parser::GetNextToken(in, line);
		if(tok.GetToken() == ERR){
			ParseError(line, "Unrecognized Input Pattern");
			cout << "(" << tok.GetLexeme() << ")" << endl;
			return false;
		}
	}
	else if(tok.GetToken() == ERR){
			ParseError(line, "Unrecognized Input Pattern");
			cout << "(" << tok.GetLexeme() << ")" << endl;
			return false;
	}
     
	Parser::PushBackToken(tok);
	return true;
}//End of ExponExpr


//PrimaryExpr ::= IDENT | ICONST | FCONST | SCONST | (Expr)
bool PrimaryExpr(istream& in, int& line, int sign, Value & retVal) {
	
	LexItem tok = Parser::GetNextToken(in, line);


	
	if( tok == IDENT ) {
		 
		string lexeme = tok.GetLexeme();
		retVal = TempsResults[lexeme];
        if(retVal.IsErr()) {
            ParseError(line-3, "Illegal Operand Type for Sign Operator");
            ParseError(line-3, "Missing Program");
			return false;
        }
		if (!(defVar.find(lexeme)->second))
		{
			ParseError(line, "Using Undefined Variable: "+ lexeme);
			Parser::PushBackToken(tok);
			
			return false;	
		}
		return true;
	}
	else if( tok == ICONST ) {
		if(sign == -1) {
			retVal = Value(-1 * stod(tok.GetLexeme()));
		}else if(sign == 1) {
			retVal = Value( stod(tok.GetLexeme()));
		} else {
            retVal = Value(stod(tok.GetLexeme()));
        }
		
		return true;
	}
	else if( tok == SCONST ) {
	
			
            string lexeme = tok.GetLexeme();
    
  
    

    retVal = Value(lexeme);  
		
		return true;
	}
	else if( tok == FCONST ) {
			if(sign == -1) {
			retVal = Value(-1 * stod(tok.GetLexeme()));
		}else if(sign == 1) {
			retVal = Value( stod(tok.GetLexeme()));
		} else {
               retVal = Value(stod(tok.GetLexeme()));
            }
		return true;
	}
	else if( tok == LPAREN ) {
		bool ex = Expr(in, line, retVal);
		if( !ex ) {
			ParseError(line, "Missing expression after Left Parenthesis");
			return false;
		}
		if( Parser::GetNextToken(in, line) == RPAREN )
			return ex;
		else 
		{
			Parser::PushBackToken(tok);
			ParseError(line, "Missing right Parenthesis after expression");
			return false;
		}
	}
	else if(tok.GetToken() == ERR){
		 retVal = Value(false); 
    return true; 
		
	}

	
	
	return false;
}



