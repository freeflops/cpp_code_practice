#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <sstream>
#include <cctype>
#include <stdexcept>

// ============================================================
// 第一部分：头文件定义 (原 lexer.h)
// ============================================================

// 单词类别码定义
enum TokenType {
    IDENFR,     // Ident
    INTCON,     // IntConst
    STRCON,     // FormatString
    MAINTK,     // main
    CONSTTK,    // const
    INTTK,      // int
    BREAKTK,    // break
    CONTINUETK, // continue
    IFTK,       // if
    ELSETK,     // else
    WHILETK,    // while
    GETINTTK,   // getint
    PRINTFTK,   // printf
    RETURNTK,   // return
    VOIDTK,     // void
    NOT,        // !
    AND,        // &&
    OR,         // ||
    PLUS,       // +
    MINU,       // -
    MULT,       // *
    DIV,        // /
    MOD,        // %
    ASSIGN,     // =
    LSS,        // <
    LEQ,        // <=
    GRE,        // >
    GEQ,        // >=
    EQL,        // ==
    NEQ,        // !=
    SEMICN,     // ;
    COMMA,      // ,
    LPARENT,    // (
    RPARENT,    // )
    LBRACK,     // [
    RBRACK,     // ]
    LBRACE,     // {
    RBRACE      // }
};

// Token结构体
struct Token {
    TokenType type;
    std::string value;
    int lineNumber;
    
    Token(TokenType t, const std::string& v, int line) 
        : type(t), value(v), lineNumber(line) {}
};

// 词法分析器类声明
class Lexer {
private:
    std::string source;
    size_t pos;
    int lineNumber;
    std::vector<Token> tokens;
    
    // 关键字映射
    std::map<std::string, TokenType> keywords;
    
    // 初始化关键字映射
    void initKeywords();
    
    // 辅助功能函数
    void skipWhitespace();
    bool skipComment();
    Token* readIdentifier();
    Token* readIntConst();
    Token* readFormatString();
    Token* readOperator();
    
    bool isLetter(char c);
    bool isDigit(char c);
    bool isNonZeroDigit(char c);
    char currentChar();
    void advance();
    bool isAtEnd();
    
public:
    Lexer();
    
    // 设置源代码
    void setSource(const std::string& src);
    
    // 执行词法分析
    void tokenize();
    
    // 获取分析结果
    std::vector<Token> getTokens() const;
    
    // 将Token转换为字符串表示
    std::string tokenToString(const Token& token) const;
};

// ============================================================
// 第二部分：类实现 (原 lexer.cpp)
// ============================================================

Lexer::Lexer() : pos(0), lineNumber(1) {
    initKeywords();
}

void Lexer::initKeywords() {
    keywords["main"] = MAINTK;
    keywords["const"] = CONSTTK;
    keywords["int"] = INTTK;
    keywords["break"] = BREAKTK;
    keywords["continue"] = CONTINUETK;
    keywords["if"] = IFTK;
    keywords["else"] = ELSETK;
    keywords["while"] = WHILETK;
    keywords["getint"] = GETINTTK;
    keywords["printf"] = PRINTFTK;
    keywords["return"] = RETURNTK;
    keywords["void"] = VOIDTK;
}

void Lexer::setSource(const std::string& src) {
    source = src;
    pos = 0;
    lineNumber = 1;
    tokens.clear();
}

void Lexer::tokenize() {
    while (!isAtEnd()) {
        // 跳过空白字符
        skipWhitespace();
        
        if (isAtEnd()) break;
        
        // 尝试跳过注释
        if (skipComment()) {
            continue;
        }
        
        Token* token = nullptr;
        
        // 根据当前字符类型识别不同的token
        char current = currentChar();
        
        if (isLetter(current) || current == '_') {
            // 标识符或关键字
            token = readIdentifier();
        } else if (isDigit(current)) {
            // 整数常量
            token = readIntConst();
        } else if (current == '"') {
            // 格式字符串
            token = readFormatString();
        } else {
            // 运算符或界符
            token = readOperator();
        }
        
        if (token != nullptr) {
            tokens.push_back(*token);
            delete token;
        }
    }
}

void Lexer::skipWhitespace() {
    while (!isAtEnd() && std::isspace(currentChar())) {
        if (currentChar() == '\n') {
            lineNumber++;
        }
        advance();
    }
}

bool Lexer::skipComment() {
    if (currentChar() == '/') {
        advance();
        if (isAtEnd()) {
            pos--;  // 回退
            return false;
        }
        
        if (currentChar() == '/') {
            // 单行注释
            advance();
            while (!isAtEnd() && currentChar() != '\n') {
                advance();
            }
            return true;
        } else if (currentChar() == '*') {
            // 多行注释
            advance();
            while (!isAtEnd()) {
                if (currentChar() == '\n') {
                    lineNumber++;
                } else if (currentChar() == '*') {
                    advance();
                    if (!isAtEnd() && currentChar() == '/') {
                        advance();
                        return true;
                    }
                    continue;
                }
                advance();
            }
            // 注释未正确结束，这里可以添加错误处理
            return true;
        } else {
            // 不是注释，回退
            pos--;
            return false;
        }
    }
    return false;
}

Token* Lexer::readIdentifier() {
    std::string value;
    int startLine = lineNumber;
    
    while (!isAtEnd() && (isLetter(currentChar()) || isDigit(currentChar()) || currentChar() == '_')) {
        value += currentChar();
        advance();
    }
    
    // 检查是否是关键字
    TokenType type;
    if (keywords.find(value) != keywords.end()) {
        type = keywords[value];
    } else {
        type = IDENFR;
    }
    
    return new Token(type, value, startLine);
}

Token* Lexer::readIntConst() {
    std::string value;
    int startLine = lineNumber;
    
    if (currentChar() == '0') {
        value += currentChar();
        advance();
    } else {
        while (!isAtEnd() && isDigit(currentChar())) {
            value += currentChar();
            advance();
        }
    }
    
    return new Token(INTCON, value, startLine);
}

Token* Lexer::readFormatString() {
    std::string value;
    int startLine = lineNumber;
    
    // 读取开头的双引号
    value += currentChar();
    advance();
    
    while (!isAtEnd() && currentChar() != '"') {
        if (currentChar() == '\\') {
            // 处理转义字符
            value += currentChar();
            advance();
            if (!isAtEnd()) {
                value += currentChar();
                advance();
            }
        } else {
            value += currentChar();
            advance();
        }
    }
    
    // 读取结束的双引号
    if (!isAtEnd() && currentChar() == '"') {
        value += currentChar();
        advance();
    }
    
    return new Token(STRCON, value, startLine);
}

Token* Lexer::readOperator() {
    char current = currentChar();
    int startLine = lineNumber;
    
    switch (current) {
        case '!':
            advance();
            if (!isAtEnd() && currentChar() == '=') {
                advance();
                return new Token(NEQ, "!=", startLine);
            }
            return new Token(NOT, "!", startLine);
            
        case '&':
            advance();
            if (!isAtEnd() && currentChar() == '&') {
                advance();
                return new Token(AND, "&&", startLine);
            }
            return nullptr;
            
        case '|':
            advance();
            if (!isAtEnd() && currentChar() == '|') {
                advance();
                return new Token(OR, "||", startLine);
            }
            return nullptr;
            
        case '+':
            advance();
            return new Token(PLUS, "+", startLine);
            
        case '-':
            advance();
            return new Token(MINU, "-", startLine);
            
        case '*':
            advance();
            return new Token(MULT, "*", startLine);
            
        case '/':
            advance();
            return new Token(DIV, "/", startLine);
            
        case '%':
            advance();
            return new Token(MOD, "%", startLine);
            
        case '=':
            advance();
            if (!isAtEnd() && currentChar() == '=') {
                advance();
                return new Token(EQL, "==", startLine);
            }
            return new Token(ASSIGN, "=", startLine);
            
        case '<':
            advance();
            if (!isAtEnd() && currentChar() == '=') {
                advance();
                return new Token(LEQ, "<=", startLine);
            }
            return new Token(LSS, "<", startLine);
            
        case '>':
            advance();
            if (!isAtEnd() && currentChar() == '=') {
                advance();
                return new Token(GEQ, ">=", startLine);
            }
            return new Token(GRE, ">", startLine);
            
        case ';':
            advance();
            return new Token(SEMICN, ";", startLine);
            
        case ',':
            advance();
            return new Token(COMMA, ",", startLine);
            
        case '(':
            advance();
            return new Token(LPARENT, "(", startLine);
            
        case ')':
            advance();
            return new Token(RPARENT, ")", startLine);
            
        case '[':
            advance();
            return new Token(LBRACK, "[", startLine);
            
        case ']':
            advance();
            return new Token(RBRACK, "]", startLine);
            
        case '{':
            advance();
            return new Token(LBRACE, "{", startLine);
            
        case '}':
            advance();
            return new Token(RBRACE, "}", startLine);
            
        default:
            advance();
            return nullptr;
    }
}

bool Lexer::isLetter(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

bool Lexer::isDigit(char c) {
    return c >= '0' && c <= '9';
}

bool Lexer::isNonZeroDigit(char c) {
    return c >= '1' && c <= '9';
}

char Lexer::currentChar() {
    if (pos >= source.length()) {
        return '\0';
    }
    return source[pos];
}

void Lexer::advance() {
    if (pos < source.length()) {
        pos++;
    }
}

bool Lexer::isAtEnd() {
    return pos >= source.length();
}

std::vector<Token> Lexer::getTokens() const {
    return tokens;
}

std::string Lexer::tokenToString(const Token& token) const {
    std::string typeStr;
    switch (token.type) {
        case IDENFR: typeStr = "IDENFR"; break;
        case INTCON: typeStr = "INTCON"; break;
        case STRCON: typeStr = "STRCON"; break;
        case MAINTK: typeStr = "MAINTK"; break;
        case CONSTTK: typeStr = "CONSTTK"; break;
        case INTTK: typeStr = "INTTK"; break;
        case BREAKTK: typeStr = "BREAKTK"; break;
        case CONTINUETK: typeStr = "CONTINUETK"; break;
        case IFTK: typeStr = "IFTK"; break;
        case ELSETK: typeStr = "ELSETK"; break;
        case WHILETK: typeStr = "WHILETK"; break;
        case GETINTTK: typeStr = "GETINTTK"; break;
        case PRINTFTK: typeStr = "PRINTFTK"; break;
        case RETURNTK: typeStr = "RETURNTK"; break;
        case VOIDTK: typeStr = "VOIDTK"; break;
        case NOT: typeStr = "NOT"; break;
        case AND: typeStr = "AND"; break;
        case OR: typeStr = "OR"; break;
        case PLUS: typeStr = "PLUS"; break;
        case MINU: typeStr = "MINU"; break;
        case MULT: typeStr = "MULT"; break;
        case DIV: typeStr = "DIV"; break;
        case MOD: typeStr = "MOD"; break;
        case ASSIGN: typeStr = "ASSIGN"; break;
        case LSS: typeStr = "LSS"; break;
        case LEQ: typeStr = "LEQ"; break;
        case GRE: typeStr = "GRE"; break;
        case GEQ: typeStr = "GEQ"; break;
        case EQL: typeStr = "EQL"; break;
        case NEQ: typeStr = "NEQ"; break;
        case SEMICN: typeStr = "SEMICN"; break;
        case COMMA: typeStr = "COMMA"; break;
        case LPARENT: typeStr = "LPARENT"; break;
        case RPARENT: typeStr = "RPARENT"; break;
        case LBRACK: typeStr = "LBRACK"; break;
        case RBRACK: typeStr = "RBRACK"; break;
        case LBRACE: typeStr = "LBRACE"; break;
        case RBRACE: typeStr = "RBRACE"; break;
        default: typeStr = "UNKNOWN"; break;
    }
    
    return typeStr + " " + token.value;
}

// ============================================================
// 第三部分：主函数 (原 code1.cpp)
// ============================================================

// 读取文件内容
std::string readFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open file " << filename << std::endl;
        return "";
    }
    
    std::string content((std::istreambuf_iterator<char>(file)),
                        std::istreambuf_iterator<char>());
    file.close();
    return content;
}

// 写入结果到文件
void writeOutput(const std::string& filename, const std::vector<Token>& tokens, const Lexer& lexer) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open output file " << filename << std::endl;
        return;
    }
    
    for (const auto& token : tokens) {
        file << lexer.tokenToString(token) << std::endl;
    }
    
    file.close();
}

int main() {
    // 读取输入文件
    // 注意：请确保当前目录下有 testfile.txt
    std::string sourceCode = readFile("testfile.txt");
    if (sourceCode.empty()) {
        std::cerr << "请确保当前目录下存在 testfile.txt 文件" << std::endl;
        return 1;
    }
    
    // 创建词法分析器
    Lexer lexer;
    lexer.setSource(sourceCode);
    
    // 执行词法分析
    lexer.tokenize();
    
    // 获取分析结果
    std::vector<Token> tokens = lexer.getTokens();
    
    // 写入输出文件
    writeOutput("output.txt", tokens, lexer);
    
    std::cout << "Lexical analysis completed. Output written to output.txt" << std::endl;
    
    return 0;
}