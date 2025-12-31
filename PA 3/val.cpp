#include "val.h"
#include <string>
#include <cmath>
#include <iostream>
Value Value::operator+(const Value &op) const
{
    double operator1;
    double operator2;

    if (IsNum() && op.IsNum())
    {
        operator1 = GetNum();
        operator2 = op.GetNum();
        return Value(operator1 + operator2);
    }
    else if (IsString() && op.IsString())
    {
        try
        {
            operator1 = stoi(GetString());
            operator2 = stoi(op.GetString());
            return Value(operator1 + operator2);
        }
        catch (invalid_argument& e)
        {
            cout << "Invalid conversion String";
            return Value();
        }
    }
    else if (IsString() && op.IsNum())
    {
        try
        {
            operator1 = stoi(GetString());
            operator2 = op.GetNum();
            return Value(operator1 + operator2);
        }
        catch (invalid_argument& e)
        {
            cout << "Invalid conversion String";
            return Value();
        }
    }
    else if (IsNum() && op.IsString())
    {
        try
        {
            operator1 = GetNum();
            operator2 = stoi(GetString());
            return Value(operator1 + operator2);
        }
        catch (invalid_argument& e)
        {
            cout << "Invalid conversion String";
            return Value();
        }
    }
    return Value("hi");
}

// numeric overloaded subtract op from this
Value Value::operator-(const Value &op) const {
    
    double operator1;
    double operator2;

    if (IsNum() && op.IsNum())
    {
        operator1 = GetNum();
        operator2 = op.GetNum();
        return Value(operator1 - operator2);
    }
    else if (IsString() && op.IsString())
    {
        try
        {
            operator1 = stoi(GetString());
            operator2 = stoi(op.GetString());
            return Value(operator1 - operator2);
        }
        catch (invalid_argument& e)
        {
            cout << "Invalid conversion String";
            return Value();
        }
    }
    else if (IsString() && op.IsNum())
    {
        try
        {
            operator1 = stoi(GetString());
            operator2 = op.GetNum();
            return Value(operator1 - operator2);
        }
        catch (invalid_argument& e)
        {
            cout << "Invalid conversion String";
            return Value();
        }
    }
    else if (IsNum() && op.IsString())
    {
        try
        {
            operator1 = GetNum();
            operator2 = stoi(GetString());
            return Value(operator1 - operator2);
        }
        catch (invalid_argument& e)
        {
            cout << "Invalid conversion String";
            return Value();
        }
    }
    return Value("hi");
}

// numeric overloaded multiply this by op
Value Value::operator*(const Value &op) const {
    double operator1;
    double operator2;

    if (IsNum() && op.IsNum())
    {
        operator1 = GetNum();
        operator2 = op.GetNum();
        return Value(operator1 * operator2);
    }
    else if (IsString() && op.IsString())
    {
        try
        {
            operator1 = stoi(GetString());
            operator2 = stoi(op.GetString());
            return Value(operator1 * operator2);
        }
        catch (invalid_argument& e)
        {
            cout << "Invalid conversion String";
            return Value();
        }
    }
    else if (IsString() && op.IsNum())
    {
        try
        {
            operator1 = stoi(GetString());
            operator2 = op.GetNum();
            return Value(operator1 * operator2);
        }
        catch (invalid_argument& e)
        {
            cout << "Invalid conversion String";
            return Value();
        }
    }
    else if (IsNum() && op.IsString())
    {
        try
        {
            operator1 = GetNum();
                 
            operator2 = stod(GetString());
            return Value(operator1 * operator2);
        }
        catch (invalid_argument& e)
        {
            cout << "Invalid conversion String";
            return Value();
        }
    }
    return Value("hi");
}

// numeric overloaded divide this by op
Value Value::operator/(const Value &op) const
{ 
    double operator1;
    double operator2;

    if (IsNum() && op.IsNum())
    {
        operator1 = GetNum();
        operator2 = op.GetNum();
        if(operator2 == 0) {
            cout << "Run-Time Error: Illegal Division by Zero";
              return Value();
        }
        return Value(operator1 / operator2);
    }
    else if (IsString() && op.IsString())
    {
        try
        {
            operator1 = stoi(GetString());
            operator2 = stoi(op.GetString());
             if(operator2 == 0) {
             cout << "Run-Time Error: Illegal Division by Zero";
              return Value();
        }
            return Value(operator1 / operator2);
        }
        catch (invalid_argument& e)
        {
            cout << "Invalid conversion String";
            return Value();
        }
    }
    else if (IsString() && op.IsNum())
    {
        try
        {
            operator1 = stoi(GetString());
            operator2 = op.GetNum();
             if(operator2 == 0) {
             cout << "Run-Time Error: Illegal Division by Zero";
              return Value();
        }
            return Value(operator1 / operator2);
        }
        catch (invalid_argument& e)
        {
            cout << "Invalid conversion String";
            return Value();
        }
    }
    else if (IsNum() && op.IsString())
    {
        try
        {
            operator1 = GetNum();
            operator2 = stoi(GetString());
             if(operator2 == 0) {
             cout << "Run-Time Error: Illegal Division by Zero";
              return Value();
        }
            return Value(operator1 / operator2);
        }
        catch (invalid_argument& e)
        {
            cout << "Invalid conversion String";
            return Value();
        }
    }
    return Value("hi");
}


// numeric remaider of integer division of this by op
Value Value::operator%(const Value &op) const{
        double operator1;
    double operator2;

    if (IsNum() && op.IsNum())
    {
        operator1 = GetNum();
        operator2 = op.GetNum();
        return Value(fmod(operator1,operator2));
    }
    else if (IsString() && op.IsString())
    {
        try
        {
            operator1 = stoi(GetString());
            operator2 = stoi(op.GetString());
            return Value(fmod(operator1, operator2));
        }
        catch (invalid_argument& e)
        {
            cout << "Invalid conversion String";
            return Value();
        }
    }
    else if (IsString() && op.IsNum())
    {
        try
        {
            operator1 = stoi(GetString());
            operator2 = op.GetNum();
            return Value(fmod(operator1,operator2));
        }
        catch (invalid_argument& e)
        {
            cout << "Invalid conversion String";
            return Value();
        }
    }
    else if (IsNum() && op.IsString())
    {
        try
        {
            operator1 = GetNum();
            operator2 = stoi(GetString());
            return Value(fmod(operator1, operator2));
        }
        catch (invalid_argument& e)
        {
            cout << "Invalid conversion String";
            return Value();
        }
    }
    return Value();
}


// numeric overloaded equality operator of this with op
Value Value::operator==(const Value &op) const {
              double operator1;
    double operator2;

    if (IsNum() && op.IsNum())
    {
        operator1 = GetNum();
        operator2 = op.GetNum();
        return Value(operator1 == operator2);
    }
    else if (IsString() && op.IsString())
    {
        try
        {
            operator1 = stoi(GetString());
            operator2 = stoi(op.GetString());
            return Value(operator1 == operator2);
        }
        catch (invalid_argument& e)
        {
            cout << "Invalid conversion String";
            return Value();
        }
    }
    else if (IsString() && op.IsNum())
    {
        try
        {
            operator1 = stoi(GetString());
            operator2 = op.GetNum();
            return Value(operator1 == operator2);
        }
        catch (invalid_argument& e)
        {
            cout << "Invalid conversion String";
            return Value();
        }
    }
    else if (IsNum() && op.IsString())
    {
        try
        {
            operator1 = GetNum();
            operator2 = stoi(GetString());
            return Value(operator1 == operator2);
        }
        catch (invalid_argument& e)
        {
            cout << "Invalid conversion String";
            return Value();
        }
    }
    return Value("hi");

}
// numeric overloaded greater than operator of this with op
Value Value::operator>=(const Value &op) const {
             double operator1;
    double operator2;

    if (IsNum() && op.IsNum())
    {
        operator1 = GetNum();
        operator2 = op.GetNum();
        return Value(operator1 >= operator2);
    }
    else if (IsString() && op.IsString())
    {
        try
        {
            operator1 = stoi(GetString());
            operator2 = stoi(op.GetString());
            return Value(operator1 >= operator2);
        }
        catch (invalid_argument& e)
        {
            cout << "Invalid conversion String";
            return Value();
        }
    }
    else if (IsString() && op.IsNum())
    {
        try
        {
            operator1 = stoi(GetString());
            operator2 = op.GetNum();
            return Value(operator1 >= operator2);
        }
        catch (invalid_argument& e)
        {
            cout << "Invalid conversion String";
            return Value();
        }
    }
    else if (IsNum() && op.IsString())
    {
        try
        {
            operator1 = GetNum();
            operator2 = stoi(GetString());
            return Value(operator1 >= operator2);
        }
        catch (invalid_argument& e)
        {
            cout << "Invalid conversion String";
            return Value();
        }
    }
    return Value("hi");
}
// numeric overloaded less than operator of this with op
Value Value::operator<(const Value &op) const {
             double operator1;
    double operator2;

    if (IsNum() && op.IsNum())
    {
        operator1 = GetNum();
        operator2 = op.GetNum();
        return Value(operator1 < operator2);
    }
    else if (IsString() && op.IsString())
    {
        try
        {
            operator1 = stoi(GetString());
            operator2 = stoi(op.GetString());
            return Value(operator1 < operator2);
        }
        catch (invalid_argument& e)
        {
            cout << "Invalid conversion String";
            return Value();
        }
    }
    else if (IsString() && op.IsNum())
    {
        try
        {
            operator1 = stoi(GetString());
            operator2 = op.GetNum();
            return Value(operator1 < operator2);
        }
        catch (invalid_argument& e)
        {
            cout << "Invalid conversion String";
            return Value();
        }
    }
    else if (IsNum() && op.IsString())
    {
        try
        {
            operator1 = GetNum();
            operator2 = stoi(GetString());
            return Value(operator1 < operator2);
        }
        catch (invalid_argument& e)
        {
            cout << "Invalid conversion String";
            return Value();
        }
    }
    return Value();
}

// Numeric exponentiation operation this raised to the power of op
Value Value::Expon(const Value &oper) const {
             double operator1;
    double operator2;

    if (IsNum() && oper.IsNum())
    {
        operator1 = GetNum();
        operator2 = oper.GetNum();
        return Value(pow(operator1, operator2));
    }
  
    return Value();
}

// string concatenation operation of this with op
Value Value::Catenate(const Value &oper) const{
          string operator1;
    string operator2;

    if (IsNum() && oper.IsNum())
    {
        operator1 = to_string(GetNum());
        operator2 = to_string(oper.GetNum());
        return Value(operator1 + operator2);
    }
    else if (IsString() && oper.IsString())
    {
        
            operator1 = GetString();
            operator2 = oper.GetString();
            return Value(operator1 + operator2);
        
      
    }
    else if (IsString() && oper.IsNum())
    {
       
            operator1 = GetString();
               ostringstream ss;
    ss << defaultfloat << oper.GetNum();
            operator2 = ss.str();
            return Value(operator1 + operator2);
      
    }
    else if (IsNum() && oper.IsString())
    { 
              ostringstream ss;
    ss << defaultfloat << GetNum();
        
            operator1 = ss.str();
            operator2 = oper.GetString();
            return Value(operator1 + operator2);
      
    }
    return Value();
}

// string repetition operation of this with op
Value Value::Repeat(const Value &oper) const {
    string operator1;
    double operator2;
    string something;
    string bat;
    if(IsString() && oper.IsNum()) {
        operator1 = GetString();
        operator2 = oper.GetNum();
        for(int i = 0; i < operator2-1; i++) {
            something += operator1;
        }
        return Value(something);
    } else if (IsNum() && oper.IsNum()) {
         ostringstream ss;
    ss << defaultfloat << GetNum();
         operator1 = ss.str();
        operator2 = oper.GetNum();
       
        for(int i = 0; i < operator2; i++) {
            bat += operator1;
        }
        return Value(bat);
    } else {
        return Value();
    }
}
// string equality (-eq) operator of this with op
Value Value::SEQ(const Value &oper) const {
           string operator1;
    string operator2;

    if (IsNum() && oper.IsNum())
    {
        operator1 = to_string(GetNum());
        operator2 = to_string(oper.GetNum());
        return Value(operator1 == operator2);
    }
    else if (IsString() && oper.IsString())
    {
        
            operator1 = GetString();
            operator2 = oper.GetString();
            return Value(operator1 == operator2);
        
      
    }
    else if (IsString() && oper.IsNum())
    {
       
            operator1 = GetString();
            operator2 = to_string(oper.GetNum());
            return Value(operator1 == operator2);
      
    }
    else if (IsNum() && oper.IsString())
    {
        
            operator1 = to_string(GetNum());
            operator2 = oper.GetString();
            return Value(operator1 == operator2);
      
    }
    return Value("hi");
}
// string greater than (-gt) operator of this with op
Value Value::SGT(const Value &oper) const {
     string operator1;
     string operator2;

    if (IsNum() && oper.IsNum())
    {
        operator1 = to_string(GetNum());
        operator2 = to_string(oper.GetNum());
        return Value(operator1 > operator2);
    }
    else if (IsString() && oper.IsString())
    {
        
            operator1 = GetString();
            operator2 = oper.GetString();
            return Value(operator1 > operator2);
        
      
    }
    else if (IsString() && oper.IsNum())
    {
       
            operator1 = GetString();
            operator2 = to_string(oper.GetNum());
            return Value(operator1 > operator2);
      
    }
    else if (IsNum() && oper.IsString())
    {
        
            operator1 = to_string(GetNum());
            operator2 = oper.GetString();
            return Value(operator1 > operator2);
      
    }
    return Value();
}
// string less than operator of this with op
Value Value::SLE(const Value &oper) const{
       string operator1;
     string operator2;

    if (IsNum() && oper.IsNum())
    {
        operator1 = to_string(GetNum());
        operator2 = to_string(oper.GetNum());
        return Value(operator1 < operator2);
    }
    else if (IsString() && oper.IsString())
    {
        
            operator1 = GetString();
            operator2 = oper.GetString();
            return Value(operator1 < operator2);
        
      
    }
    else if (IsString() && oper.IsNum())
    {
       
            operator1 = GetString();
            operator2 = to_string(oper.GetNum());
            return Value(operator1 < operator2);
      
    }
    else if (IsNum() && oper.IsString())
    {
        
            operator1 = to_string(GetNum());
            operator2 = oper.GetString();
            return Value(operator1 < operator2);
      
    }
    return Value("hi");
}


// Logic overloaded Anding of this and op
Value Value::operator&&(const Value &op) const {
        bool operator1;
        bool operator2;

        if(IsBool() && op.IsBool()) {
            operator1 = GetBool();
            operator2 = op.GetBool();
            return Value(operator1 && operator2);
        } else if (IsNum() && op.IsBool()) {
            operator1 = (GetNum() != 0);
            operator2 = op.GetBool();
            return Value(operator1 && operator2);
            
        } else if(IsBool() && op.IsNum()) {
            operator1 = GetBool();
            operator2 = (op.GetNum() != 0);
            return Value(operator1 && operator2);
        } else if (IsString() && op.IsBool()) {
            operator1 = (GetString() != "0" && GetString() != "");
            operator2 = op.GetBool();
            return Value(operator1 && operator2);
        } else if (IsBool() && op.IsString()) {
            operator1 = GetBool();
            operator2 = (op.GetString() != "0" && op.GetString() != "");
            return Value(operator1 && operator2);
        } else if (IsString() && op.IsString()) {
            operator1 = (GetString() !="0" && GetString() !="");
           operator2 = (op.GetString() !="0" && op.GetString() !="");
           return Value(operator1 && operator2);
        }
        return Value();
}
// Logic overloaded Oring of this and op
Value Value::operator||(const Value &op) const {
  bool operator1;
        bool operator2;

        if(IsBool() && op.IsBool()) {
            operator1 = GetBool();
            operator2 = op.GetBool();
            return Value(operator1 || operator2);
        } else if (IsNum() && op.IsBool()) {
            operator1 = (GetNum() != 0);
            operator2 = op.GetBool();
            return Value(operator1 || operator2);
            
        } else if(IsBool() && op.IsNum()) {
            operator1 = GetBool();
            operator2 = (op.GetNum() != 0);
            return Value(operator1 || operator2);
        } else if (IsString() && op.IsBool()) {
            operator1 = (GetString() != "0" && GetString() != "");
            operator2 = op.GetBool();
            return Value(operator1 || operator2);
        } else if (IsBool() && op.IsString()) {
            operator1 = GetBool();
            operator2 = (op.GetString() != "0" && op.GetString() != "");
            return Value(operator1 || operator2);
        } else if (IsString() && op.IsString()) {
            operator1 = (GetString() !="0" && GetString() !="");
           operator2 = (op.GetString() !="0" && op.GetString() !="");
           return Value(operator1 || operator2);
        }
        return Value("hi");
}
// Logic overloaded Not of this
Value Value::operator!() const {
    bool val;
     if(IsBool()) {
      return Value(!GetBool());
     }
     else if(IsNum()) {
        if(GetNum() == 0) {
            return Value("true");
        } else if(GetNum()!= 0){
            return Value("false");
        }
     } else if(IsString()) {
         val = !(GetString() == "" || GetString() == "0");
         return Value(!val);
    } 
    
    return Value();

}