/**
 * SysY Compiler - Syntax Analysis (Experiment 2)
 * C++11 Standard
 *
 * Input: testfile.txt
 * Output: output.txt
 */

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <cctype>
#include <set>
#include <algorithm>

using namespace std;

// ============================================================================
// 1. 定义 Token 类型与结构
// ============================================================================

enum TokenType {
    IDENFR, INTCON, STRCON,
    MAINTK, CONSTTK, INTTK, BREAKTK, CONTINUETK, IFTK, ELSETK,
    WHILETK, RETURNTK, PRINTFTK, VOIDTK,
    NOT,           // !
    AND, OR,       // && ||
    PLUS, MINU,    // + -
    MULT, DIV, MOD,// * / %
    LSS, LEQ,      // < <=
    GRE, GEQ,      // > >=
    EQL, NEQ,      // == !=
    ASSIGN,        // =
    SEMICN, COMMA, // ; ,
    LPARENT, RPARENT, // ( )
    LBRACK, RBRACK,   // [ ]
    LBRACE, RBRACE,   // { }
    UNKNOWN
};

// 字符串到 Token 类型的映射（用于输出）
string tokenTypeToString(TokenType type) {
    switch(type) {
        case IDENFR: return "IDENFR";
        case INTCON: return "INTCON";
        case STRCON: return "STRCON";
        case MAINTK: return "MAINTK";
        case CONSTTK: return "CONSTTK";
        case INTTK: return "INTTK";
        case BREAKTK: return "BREAKTK";
        case CONTINUETK: return "CONTINUETK";
        case IFTK: return "IFTK";
        case ELSETK: return "ELSETK";
        case WHILETK: return "WHILETK";
        case RETURNTK: return "RETURNTK";
        case PRINTFTK: return "PRINTFTK";
        case VOIDTK: return "VOIDTK";
        case NOT: return "NOT";
        case AND: return "AND";
        case OR: return "OR";
        case PLUS: return "PLUS";
        case MINU: return "MINU";
        case MULT: return "MULT";
        case DIV: return "DIV";
        case MOD: return "MOD";
        case LSS: return "LSS";
        case LEQ: return "LEQ";
        case GRE: return "GRE";
        case GEQ: return "GEQ";
        case EQL: return "EQL";
        case NEQ: return "NEQ";
        case ASSIGN: return "ASSIGN";
        case SEMICN: return "SEMICN";
        case COMMA: return "COMMA";
        case LPARENT: return "LPARENT";
        case RPARENT: return "RPARENT";
        case LBRACK: return "LBRACK";
        case RBRACK: return "RBRACK";
        case LBRACE: return "LBRACE";
        case RBRACE: return "RBRACE";
        default: return "UNKNOWN";
    }
}

struct Token {
    TokenType type;
    string value;
    int line; // 保留行号接口，虽然本次实验可能不用报错
};

// 关键字映射
map<string, TokenType> keywords = {
    {"main", MAINTK}, {"const", CONSTTK}, {"int", INTTK},
    {"break", BREAKTK}, {"continue", CONTINUETK}, {"if", IFTK},
    {"else", ELSETK}, {"while", WHILETK}, {"getint", IDENFR}, // getint 在语法中被视为标识符处理，除非特定规则
    {"return", RETURNTK}, {"printf", PRINTFTK}, {"void", VOIDTK}
};

// 全局变量
vector<Token> tokens;
int pos = 0;
ofstream outFile;

// ============================================================================
// 2. 词法分析器 (Lexer)
// ============================================================================

bool isNondigit(char c) {
    return isalpha(c) || c == '_';
}

void lexer(string sourceCode) {
    int len = sourceCode.length();
    for (int i = 0; i < len; ++i) {
        char c = sourceCode[i];

        if (isspace(c)) continue;

        // 标识符或关键字
        if (isNondigit(c)) {
            string s;
            while (i < len && (isNondigit(sourceCode[i]) || isdigit(sourceCode[i]))) {
                s += sourceCode[i++];
            }
            i--; // 回退
            TokenType type = IDENFR;
            if (keywords.count(s)) type = keywords[s];
            // getint 是特殊情况，在词法层它通常也是 IDENFR，但在本题中 getint 被视为 IO 关键字处理更为方便？
            // 题目文法中：LVal '=' 'getint' '(' ')' ';'，这里 'getint' 是终结符。
            // 为了简化 Parser，我们在 Lexer 阶段把 getint 识别为 IDENFR，Parser 中特殊匹配。
            // 修正：题目样例输出显示 GETINTTK getint。这说明 getint 是专门的 Token。
            if (s == "getint") tokens.push_back({TokenType(IDENFR + 100), s, 0}); // 临时处理，稍后在 Token定义中并未定义 GETINTTK，用 IDENFR 即可，或者加一个类型
            else tokens.push_back({type, s, 0});
        }
        // 数字
        else if (isdigit(c)) {
            string s;
            while (i < len && isdigit(sourceCode[i])) {
                s += sourceCode[i++];
            }
            i--;
            tokens.push_back({INTCON, s, 0});
        }
        // 字符串常量 (FormatString)
        else if (c == '"') {
            string s = "\"";
            i++;
            while (i < len && sourceCode[i] != '"') {
                // 处理转义字符，虽然题目简化了，但为了健壮性
                if (sourceCode[i] == '\\' && i + 1 < len) {
                    s += sourceCode[i]; i++;
                }
                s += sourceCode[i]; i++;
            }
            s += "\"";
            tokens.push_back({STRCON, s, 0});
        }
        // 符号
        else {
            // 注释处理
            if (c == '/' && i + 1 < len && sourceCode[i+1] == '/') {
                while (i < len && sourceCode[i] != '\n') i++;
            }
            else if (c == '/' && i + 1 < len && sourceCode[i+1] == '*') {
                i += 2;
                while (i + 1 < len && !(sourceCode[i] == '*' && sourceCode[i+1] == '/')) i++;
                i++;
            }
            else {
                // 双字符符号
                if (c == '!' && i+1 < len && sourceCode[i+1] == '=') { tokens.push_back({NEQ, "!=", 0}); i++; }
                else if (c == '&' && i+1 < len && sourceCode[i+1] == '&') { tokens.push_back({AND, "&&", 0}); i++; }
                else if (c == '|' && i+1 < len && sourceCode[i+1] == '|') { tokens.push_back({OR, "||", 0}); i++; }
                else if (c == '<' && i+1 < len && sourceCode[i+1] == '=') { tokens.push_back({LEQ, "<=", 0}); i++; }
                else if (c == '>' && i+1 < len && sourceCode[i+1] == '=') { tokens.push_back({GEQ, ">=", 0}); i++; }
                else if (c == '=' && i+1 < len && sourceCode[i+1] == '=') { tokens.push_back({EQL, "==", 0}); i++; }
                // 单字符符号
                else if (c == '+') tokens.push_back({PLUS, "+", 0});
                else if (c == '-') tokens.push_back({MINU, "-", 0});
                else if (c == '*') tokens.push_back({MULT, "*", 0});
                else if (c == '/') tokens.push_back({DIV, "/", 0});
                else if (c == '%') tokens.push_back({MOD, "%", 0});
                else if (c == '<') tokens.push_back({LSS, "<", 0});
                else if (c == '>') tokens.push_back({GRE, ">", 0});
                else if (c == '=') tokens.push_back({ASSIGN, "=", 0});
                else if (c == ';') tokens.push_back({SEMICN, ";", 0});
                else if (c == ',') tokens.push_back({COMMA, ",", 0});
                else if (c == '(') tokens.push_back({LPARENT, "(", 0});
                else if (c == ')') tokens.push_back({RPARENT, ")", 0});
                else if (c == '[') tokens.push_back({LBRACK, "[", 0});
                else if (c == ']') tokens.push_back({RBRACK, "]", 0});
                else if (c == '{') tokens.push_back({LBRACE, "{", 0});
                else if (c == '}') tokens.push_back({RBRACE, "}", 0});
                else if (c == '!') tokens.push_back({NOT, "!", 0});
            }
        }
    }
}

// 修正 getint 的 TokenType，为了方便后续匹配
// 在词法分析后遍历修正
void fixTokens() {
    for (auto &t : tokens) {
        if (t.type == TokenType(IDENFR + 100)) {
            // 实际上题目样例输出是 GETINTTK getint
            // 我们在 Token 定义里没有加 GETINTTK，这里用特定方式输出即可
            // 或者我们可以把它当做 IDENFR 但 type 值特殊
        }
    }
}

// 辅助打印函数
void printToken(const Token& t) {
    if (t.type == TokenType(IDENFR + 100)) {
         outFile << "GETINTTK " << t.value << endl;
    } else {
        outFile << tokenTypeToString(t.type) << " " << t.value << endl;
    }
}

// ============================================================================
// 3. 语法分析器 (Parser)
// ============================================================================

// 前向声明
void CompUnit();
void Decl();
void FuncDef();
void MainFuncDef();
void ConstDecl();
void VarDecl();
void ConstDef();
void VarDef();
void ConstInitVal();
void InitVal();
void FuncFParams();
void FuncFParam();
void Block();
void BlockItem();
void Stmt();
void Exp();
void Cond();
void LVal();
void PrimaryExp();
void UnaryExp();
void MulExp();
void AddExp();
void RelExp();
void EqExp();
void LAndExp();
void LOrExp();
void ConstExp();

// 工具函数
Token peek(int offset = 0) {
    if (pos + offset >= tokens.size()) return {UNKNOWN, "", 0};
    return tokens[pos + offset];
}

void match(TokenType type) {
    if (pos >= tokens.size()) return;
    // 特殊处理 getint
    if (type == IDENFR && tokens[pos].type == TokenType(IDENFR+100)) {
        // expected IDENFR but got GETINTTK? 
        // 实际上 getint 在文法中既可以作为 'getint' 终结符，也可以作为 Ident 吗？
        // 题目文法：LVal '=' 'getint' '(' ')' ';'
        // 这里 getint 是作为终结符出现的。
        // 但题目注：使用的 Ident 必须是常量...
        // 简单处理：如果我们需要匹配 'getint' 这个特定的词（TokenType(IDENFR+100)）
    }
    
    printToken(tokens[pos]);
    pos++;
}

// 重载 match 处理 getint 这种特殊终结符
void matchGetint() {
    if (tokens[pos].value == "getint") {
        printToken(tokens[pos]);
        pos++;
    }
}

// 1. 编译单元 CompUnit -> {Decl} {FuncDef} MainFuncDef
void CompUnit() {
    // 预读逻辑：
    // Decl 以 const 或 int/float 开头。
    // FuncDef 以 int/float/void 开头。
    // MainFuncDef 以 int main 开头。
    
    while (pos < tokens.size()) {
        Token t1 = peek(0);
        Token t2 = peek(1);
        Token t3 = peek(2);

        if (t1.type == CONSTTK) {
            Decl();
        } else if (t1.type == INTTK && t2.type == MAINTK) {
            // int main ... -> MainFuncDef
            MainFuncDef();
            break; // Main 是最后一个
        } else if (t1.type == VOIDTK) {
            // void ... -> FuncDef
            FuncDef();
        } else if (t1.type == INTTK || t1.type == IDENFR) { // float 暂不支持但逻辑类似
            // int name ( ... ) -> FuncDef
            // int name ... ; -> Decl
            // int name [ ... -> Decl
            // 此时 t1=int, t2=name
            if (t3.type == LPARENT) {
                FuncDef();
            } else {
                Decl();
            }
        } else {
            break; // Should not happen in valid input
        }
    }
    outFile << "<CompUnit>" << endl;
}

// 2. 声明 Decl -> ConstDecl | VarDecl
void Decl() {
    if (peek().type == CONSTTK) {
        ConstDecl();
    } else {
        VarDecl();
    }
    // <Decl> 不输出
}

// 5. 常量声明 ConstDecl -> 'const' BType ConstDef { ',' ConstDef } ';'
void ConstDecl() {
    match(CONSTTK);
    match(INTTK); // BType 目前只有 int
    ConstDef();
    while (peek().type == COMMA) {
        match(COMMA);
        ConstDef();
    }
    match(SEMICN);
    outFile << "<ConstDecl>" << endl;
}

// 11. 基本类型 BType -> 'int' (题目中忽略了float)
// <BType> 不输出

// 40. 常数定义 ConstDef -> Ident { '[' ConstExp ']' } '=' ConstInitVal
void ConstDef() {
    match(IDENFR);
    while (peek().type == LBRACK) {
        match(LBRACK);
        ConstExp();
        match(RBRACK);
    }
    match(ASSIGN);
    ConstInitVal();
    outFile << "<ConstDef>" << endl;
}

// 39. 常量初值 ConstInitVal -> ConstExp | '{' [ ConstInitVal { ',' ConstInitVal } ] '}'
void ConstInitVal() {
    if (peek().type == LBRACE) {
        match(LBRACE);
        if (peek().type != RBRACE) {
            ConstInitVal();
            while (peek().type == COMMA) {
                match(COMMA);
                ConstInitVal();
            }
        }
        match(RBRACE);
    } else {
        ConstExp();
    }
    outFile << "<ConstInitVal>" << endl;
}

// 6. 变量声明 VarDecl -> BType VarDef { ',' VarDef } ';'
void VarDecl() {
    match(INTTK); // BType
    VarDef();
    while (peek().type == COMMA) {
        match(COMMA);
        VarDef();
    }
    match(SEMICN);
    outFile << "<VarDecl>" << endl;
}

// 12. 变量定义 VarDef -> Ident { '[' ConstExp ']' } | Ident { '[' ConstExp ']' } '=' InitVal
void VarDef() {
    match(IDENFR);
    while (peek().type == LBRACK) {
        match(LBRACK);
        ConstExp();
        match(RBRACK);
    }
    if (peek().type == ASSIGN) {
        match(ASSIGN);
        InitVal();
    }
    outFile << "<VarDef>" << endl;
}

// 16. 变量初值 InitVal -> Exp | '{' [ InitVal { ',' InitVal } ] '}'
void InitVal() {
    if (peek().type == LBRACE) {
        match(LBRACE);
        if (peek().type != RBRACE) {
            InitVal();
            while (peek().type == COMMA) {
                match(COMMA);
                InitVal();
            }
        }
        match(RBRACE);
    } else {
        Exp();
    }
    outFile << "<InitVal>" << endl;
}

// 3. 函数定义 FuncDef -> FuncType Ident '(' [FuncFParams] ')' Block
void FuncDef() {
    // FuncType
    if (peek().type == VOIDTK) match(VOIDTK);
    else match(INTTK);
    outFile << "<FuncType>" << endl;

    match(IDENFR);
    match(LPARENT);
    // 判断是否有形参：看下一位是不是 ')'，如果不是，就是有形参
    // 形参以 int/float 开头
    if (peek().type == INTTK) { // 题目目前只有 int
        FuncFParams();
    }
    match(RPARENT);
    Block();
    outFile << "<FuncDef>" << endl;
}

// 4. 主函数定义 MainFuncDef -> 'int' 'main' '(' ')' Block
void MainFuncDef() {
    match(INTTK);
    match(MAINTK);
    match(LPARENT);
    match(RPARENT);
    Block();
    outFile << "<MainFuncDef>" << endl;
}

// 9. 函数形参表 FuncFParams -> FuncFParam { ',' FuncFParam }
void FuncFParams() {
    FuncFParam();
    while (peek().type == COMMA) {
        match(COMMA);
        FuncFParam();
    }
    outFile << "<FuncFParams>" << endl;
}

// 13. 函数形参 FuncFParam -> BType Ident ['[' ']' { '[' ConstExp ']' }]
void FuncFParam() {
    match(INTTK); // BType
    match(IDENFR);
    if (peek().type == LBRACK) {
        match(LBRACK);
        match(RBRACK);
        while (peek().type == LBRACK) {
            match(LBRACK);
            ConstExp();
            match(RBRACK);
        }
    }
    outFile << "<FuncFParam>" << endl;
}

// 10. 语句块 Block -> '{' { BlockItem } '}'
void Block() {
    match(LBRACE);
    while (peek().type != RBRACE) {
        BlockItem();
    }
    match(RBRACE);
    outFile << "<Block>" << endl;
}

// 14. 语句块项 BlockItem -> Decl | Stmt
void BlockItem() {
    if (peek().type == CONSTTK || peek().type == INTTK) {
        Decl();
    } else {
        Stmt();
    }
    // <BlockItem> 不输出
}

// 17. 语句 Stmt
void Stmt() {
    TokenType t = peek().type;
    
    if (t == IFTK) {
        match(IFTK);
        match(LPARENT);
        Cond();
        match(RPARENT);
        Stmt();
        if (peek().type == ELSETK) {
            match(ELSETK);
            Stmt();
        }
    } else if (t == WHILETK) {
        match(WHILETK);
        match(LPARENT);
        Cond();
        match(RPARENT);
        Stmt();
    } else if (t == BREAKTK) {
        match(BREAKTK);
        match(SEMICN);
    } else if (t == CONTINUETK) {
        match(CONTINUETK);
        match(SEMICN);
    } else if (t == RETURNTK) {
        match(RETURNTK);
        // Exp? Check if next is ;
        if (peek().type != SEMICN) {
            Exp();
        }
        match(SEMICN);
    } else if (t == PRINTFTK) {
        match(PRINTFTK);
        match(LPARENT);
        match(STRCON); // FormatString
        while (peek().type == COMMA) {
            match(COMMA);
            Exp();
        }
        match(RPARENT);
        match(SEMICN);
    } else if (t == LBRACE) {
        Block();
    } else if (t == SEMICN) {
        match(SEMICN); // [Exp] ; (Empty exp)
    } else if (t == IDENFR) {
        // LVal '=' Exp ';'
        // LVal '=' 'getint' '(' ')' ';'
        // [Exp] ';'
        
        // 需要区分是 Assignment 还是 Exp
        // LVal 也是 Exp 的一种 (PrimaryExp -> LVal)
        // 预读：看有没有 '='
        // LVal 的构成是 ID {[Exp]}
        
        int temp = 0;
        bool isAssign = false;
        // 简单的启发式预读：扫描直到遇到 ;，如果中间有 = 且 = 不在括号内（或者是顶层等号），则是赋值
        // 这里为了精确，模拟解析 LVal
        // 我们可以向后看。
        // 如果是 IDENFR 且后面跟着 = ，肯定是赋值
        // 如果是 IDENFR [ ... ] = ，也是赋值
        // 如果是 IDENFR ( ... ) ，是函数调用 -> Exp
        // 如果是 IDENFR + ... ，是 Exp
        
        // 我们用更简单的逻辑：
        // 尝试解析 LVal，如果紧接着是 ASSIGN，则是赋值语句，否则回溯当做 Exp 处理？
        // 这里的回溯比较麻烦因为不能真的回溯输出。
        // 方案：利用 Parse Pointer 向后看。
        int savePos = pos;
        // 模拟跳过 LVal
        pos++; // skip ID
        while (pos < tokens.size() && tokens[pos].type == LBRACK) {
            // 跳过 [...] 里的内容，直到匹配的 ]
            int bracketCnt = 1;
            pos++;
            while (bracketCnt > 0 && pos < tokens.size()) {
                if (tokens[pos].type == LBRACK) bracketCnt++;
                if (tokens[pos].type == RBRACK) bracketCnt--;
                pos++;
            }
        }
        if (pos < tokens.size() && tokens[pos].type == ASSIGN) {
            isAssign = true;
        }
        
        pos = savePos; // 恢复位置

        if (isAssign) {
            LVal();
            match(ASSIGN);
            if (peek().value == "getint") { // 特殊处理 getint
                matchGetint();
                match(LPARENT);
                match(RPARENT);
                match(SEMICN);
            } else {
                Exp();
                match(SEMICN);
            }
        } else {
            Exp();
            match(SEMICN);
        }
    } else {
        // [Exp] ; (Exp starts with (, Number, UnaryOp)
        if (t != SEMICN) Exp();
        match(SEMICN);
    }
    outFile << "<Stmt>" << endl;
}

// 19. 表达式 Exp -> AddExp
void Exp() {
    AddExp();
    outFile << "<Exp>" << endl;
}

// 21. 条件表达式 Cond -> LOrExp
void Cond() {
    LOrExp();
    outFile << "<Cond>" << endl;
}

// 20. 左值 LVal -> Ident {'[' Exp ']'}
void LVal() {
    match(IDENFR);
    while (peek().type == LBRACK) {
        match(LBRACK);
        Exp();
        match(RBRACK);
    }
    outFile << "<LVal>" << endl;
}

// 32. 基本表达式 PrimaryExp -> '(' Exp ')' | LVal | Number
void PrimaryExp() {
    if (peek().type == LPARENT) {
        match(LPARENT);
        Exp();
        match(RPARENT);
    } else if (peek().type == INTCON) {
        match(INTCON);
        outFile << "<Number>" << endl;
    } else {
        LVal();
    }
    outFile << "<PrimaryExp>" << endl;
}

// 27. 一元表达式 UnaryExp
// UnaryExp -> PrimaryExp | Ident '(' [FuncRParams] ')' | UnaryOp UnaryExp
void UnaryExp() {
    Token t = peek();
    if (t.type == PLUS || t.type == MINU || t.type == NOT) {
        match(t.type); // UnaryOp
        outFile << "<UnaryOp>" << endl;
        UnaryExp();
        outFile << "<UnaryExp>" << endl;
    } else if (t.type == IDENFR && peek(1).type == LPARENT) {
        // 函数调用
        match(IDENFR);
        match(LPARENT);
        if (peek().type != RPARENT) {
            // FuncRParams -> Exp { , Exp }
            Exp();
            while (peek().type == COMMA) {
                match(COMMA);
                Exp();
            }
            outFile << "<FuncRParams>" << endl;
        }
        match(RPARENT);
        outFile << "<UnaryExp>" << endl;
    } else {
        PrimaryExp();
        outFile << "<UnaryExp>" << endl;
    }
}

// 23. MulExp -> UnaryExp | MulExp ('*' | '/' | '%') UnaryExp
// 改写为：UnaryExp { (* / %) UnaryExp }
// 注意输出要求：每次归约都要输出 <MulExp>
void MulExp() {
    UnaryExp();
    outFile << "<MulExp>" << endl;
    while (peek().type == MULT || peek().type == DIV || peek().type == MOD) {
        match(peek().type);
        UnaryExp();
        outFile << "<MulExp>" << endl;
    }
}

// 18. AddExp -> MulExp | AddExp ('+' | '-') MulExp
void AddExp() {
    MulExp();
    outFile << "<AddExp>" << endl;
    while (peek().type == PLUS || peek().type == MINU) {
        match(peek().type);
        MulExp();
        outFile << "<AddExp>" << endl;
    }
}

// 28. RelExp
void RelExp() {
    AddExp();
    outFile << "<RelExp>" << endl;
    while (peek().type == LSS || peek().type == LEQ || peek().type == GRE || peek().type == GEQ) {
        match(peek().type);
        AddExp();
        outFile << "<RelExp>" << endl;
    }
}

// 26. EqExp
void EqExp() {
    RelExp();
    outFile << "<EqExp>" << endl;
    while (peek().type == EQL || peek().type == NEQ) {
        match(peek().type);
        RelExp();
        outFile << "<EqExp>" << endl;
    }
}

// 25. LAndExp
void LAndExp() {
    EqExp();
    outFile << "<LAndExp>" << endl;
    while (peek().type == AND) {
        match(AND);
        EqExp();
        outFile << "<LAndExp>" << endl;
    }
}

// 24. LOrExp
void LOrExp() {
    LAndExp();
    outFile << "<LOrExp>" << endl;
    while (peek().type == OR) {
        match(OR);
        LAndExp();
        outFile << "<LOrExp>" << endl;
    }
}

// 15. 常量表达式 ConstExp -> AddExp
void ConstExp() {
    AddExp();
    outFile << "<ConstExp>" << endl;
}


// ============================================================================
// 4. 主程序
// ============================================================================

int main() {
    // 设置输入输出
    // 实际运行时请确保文件路径正确，或者将文件放在同一目录下
    ifstream inFile("testfile.txt");
    if (!inFile.is_open()) {
        cerr << "Error: Cannot open testfile.txt" << endl;
        return 1;
    }

    string sourceCode((istreambuf_iterator<char>(inFile)), istreambuf_iterator<char>());
    inFile.close();

    outFile.open("output.txt");

    // 1. 词法分析
    lexer(sourceCode);
    fixTokens();

    // 2. 语法分析
    CompUnit();

    outFile.close();
    return 0;
}