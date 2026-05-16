#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cctype>
#include <algorithm>

// Import mma_debug (replicated)
#define MMA_DEBUG 1
#if MMA_DEBUG
    #define mma_debug std::cout
#else
    #define mma_debug if (false) std::cout
#endif

// Import mma_err
void mma_err(int err_code, std::string errdesc);

// ==================== Token definitions ====================
enum class TokenType {
    // Keywords
    KEY_CONST, KEY_MUT, KEY_TYPE, KEY_ENUM, KEY_OBJECT, KEY_FUNC,
    KEY_INT, KEY_STR, KEY_BOOL, KEY_FLOAT,
    KEY_TRUE, KEY_FALSE,
    KEY_IF, KEY_ELSE, KEY_WHILE, KEY_FOR, KEY_RETURN, KEY_NULL,

    // Literals
    IDENTIFIER,
    INT_LITERAL,   // (corrected spelling)
    FLOAT_LITERAL,
    STRING_LITERAL,

    // Operators
    OP_PLUS,          // +
    OP_MINUS,         // -
    OP_STAR,          // *
    OP_SLASH,         // /
    OP_PERCENT,       // %
    OP_POWER,         // **
    OP_INCREMENT,     // ++
    OP_DECREMENT,     // --
    OP_ASSIGN,        // =
    OP_EQUAL,         // ==
    OP_STRICT_EQUAL,  // ===
    OP_NOT_EQUAL,     // !=
    OP_LESS,          // <
    OP_GREATER,       // >
    OP_LESS_EQ,       // <=
    OP_GREATER_EQ,    // >=
    OP_AND,           // &&
    OP_OR,            // ||
    OP_NOT,           // !
    OP_LSHIFT,        // <<
    OP_RSHIFT,        // >>

    // Punctuation
    LPAREN,    // (
    RPAREN,    // )
    LBRACE,    // {
    RBRACE,    // }
    LBRACKET,  // [
    RBRACKET,  // ]
    SEMICOLON, // ;
    COLON,     // :
    DOT,       // .
    COMMA,     // ,

    END_OF_FILE
};

struct Token {
    TokenType type;
    std::string value;
    int line;
    int column;
};

// Global token list (populated by tokenize(), used by dump())
static std::vector<Token> tokenList;

// Convert TokenType to string for dump
static std::string tokenTypeToString(TokenType t) {
    switch (t) {
        // keywords
        case TokenType::KEY_CONST: return "KEY_CONST";
        case TokenType::KEY_MUT: return "KEY_MUT";
        case TokenType::KEY_TYPE: return "KEY_TYPE";
        case TokenType::KEY_ENUM: return "KEY_ENUM";
        case TokenType::KEY_OBJECT: return "KEY_OBJECT";
        case TokenType::KEY_FUNC: return "KEY_FUNC";
        case TokenType::KEY_INT: return "KEY_INT";
        case TokenType::KEY_STR: return "KEY_STR";
        case TokenType::KEY_BOOL: return "KEY_BOOL";
        case TokenType::KEY_FLOAT: return "KEY_FLOAT";
        case TokenType::KEY_TRUE: return "KEY_TRUE";
        case TokenType::KEY_FALSE: return "KEY_FALSE";
        case TokenType::KEY_IF: return "KEY_IF";
        case TokenType::KEY_ELSE: return "KEY_ELSE";
        case TokenType::KEY_WHILE: return "KEY_WHILE";
        case TokenType::KEY_FOR: return "KEY_FOR";
        case TokenType::KEY_RETURN: return "KEY_RETURN";
        case TokenType::KEY_NULL: return "KEY_NULL";
        // literals
        case TokenType::IDENTIFIER: return "IDENTIFIER";
        case TokenType::INT_LITERAL: return "INT_LITERAL";
        case TokenType::FLOAT_LITERAL: return "FLOAT_LITERAL";
        case TokenType::STRING_LITERAL: return "STRING_LITERAL";
        // operators
        case TokenType::OP_PLUS: return "OP_PLUS";
        case TokenType::OP_MINUS: return "OP_MINUS";
        case TokenType::OP_STAR: return "OP_STAR";
        case TokenType::OP_SLASH: return "OP_SLASH";
        case TokenType::OP_PERCENT: return "OP_PERCENT";
        case TokenType::OP_POWER: return "OP_POWER";
        case TokenType::OP_INCREMENT: return "OP_INCREMENT";
        case TokenType::OP_DECREMENT: return "OP_DECREMENT";
        case TokenType::OP_ASSIGN: return "OP_ASSIGN";
        case TokenType::OP_EQUAL: return "OP_EQUAL";
        case TokenType::OP_STRICT_EQUAL: return "OP_STRICT_EQUAL";
        case TokenType::OP_NOT_EQUAL: return "OP_NOT_EQUAL";
        case TokenType::OP_LESS: return "OP_LESS";
        case TokenType::OP_GREATER: return "OP_GREATER";
        case TokenType::OP_LESS_EQ: return "OP_LESS_EQ";
        case TokenType::OP_GREATER_EQ: return "OP_GREATER_EQ";
        case TokenType::OP_AND: return "OP_AND";
        case TokenType::OP_OR: return "OP_OR";
        case TokenType::OP_NOT: return "OP_NOT";
        case TokenType::OP_LSHIFT: return "OP_LSHIFT";
        case TokenType::OP_RSHIFT: return "OP_RSHIFT";
        // punctuation
        case TokenType::LPAREN: return "LPAREN";
        case TokenType::RPAREN: return "RPAREN";
        case TokenType::LBRACE: return "LBRACE";
        case TokenType::RBRACE: return "RBRACE";
        case TokenType::LBRACKET: return "LBRACKET";
        case TokenType::RBRACKET: return "RBRACKET";
        case TokenType::SEMICOLON: return "SEMICOLON";
        case TokenType::COLON: return "COLON";
        case TokenType::DOT: return "DOT";
        case TokenType::COMMA: return "COMMA";
        case TokenType::END_OF_FILE: return "END_OF_FILE";
    }
    return "UNKNOWN";
}

// Check if a string is a keyword, and return its TokenType.
static TokenType checkKeyword(const std::string& str) {
    if (str == "const")   return TokenType::KEY_CONST;
    if (str == "mut")     return TokenType::KEY_MUT;
    if (str == "type")    return TokenType::KEY_TYPE;
    if (str == "enum")    return TokenType::KEY_ENUM;
    if (str == "object")  return TokenType::KEY_OBJECT;
    if (str == "func")    return TokenType::KEY_FUNC;
    if (str == "int")     return TokenType::KEY_INT;
    if (str == "str")     return TokenType::KEY_STR;
    if (str == "bool")    return TokenType::KEY_BOOL;
    if (str == "float")   return TokenType::KEY_FLOAT;
    if (str == "true")    return TokenType::KEY_TRUE;
    if (str == "false")   return TokenType::KEY_FALSE;
    if (str == "if")      return TokenType::KEY_IF;
    if (str == "else")    return TokenType::KEY_ELSE;
    if (str == "while")   return TokenType::KEY_WHILE;
    if (str == "for")     return TokenType::KEY_FOR;
    if (str == "return")  return TokenType::KEY_RETURN;
    if (str == "null")    return TokenType::KEY_NULL;
    return TokenType::IDENTIFIER;
}

// Helper: read next character (with line/col tracking)
static char nextChar(std::istream& in, int& line, int& col) {
    char c;
    if (in.get(c)) {
        if (c == '\n') {
            line++;
            col = 1;
        } else {
            col++;
        }
        return c;
    }
    return '\0'; // EOF indicated by null char
}

// Peek ahead by n characters (0 = current) without advancing line/col
static char peekChar(std::istream& in, int offset = 0) {
    // Save current position
    auto pos = in.tellg();
    char c = '\0';
    for (int i = 0; i <= offset; ++i) {
        if (!in.get(c)) {
            c = '\0';
            break;
        }
    }
    // Restore position
    in.clear(); // clear eof if set
    in.seekg(pos);
    return c;
}

/**
 * @brief Tokenize the given input stream, filling the global tokenList.
 */
void tokenize(std::istream& program_file) {
    tokenList.clear();
    int line = 1, col = 0;

    while (true) {
        // Skip whitespace (but not newline for line tracking)
        char c = nextChar(program_file, line, col);
        while (c != '\0' && std::isspace(static_cast<unsigned char>(c))) {
            c = nextChar(program_file, line, col);
        }
        if (c == '\0') break; // EOF

        std::string value;
        TokenType type;

        // Identifier or keyword: start with letter or underscore
        if (std::isalpha(static_cast<unsigned char>(c)) || c == '_') {
            value = c;
            while (true) {
                char next = peekChar(program_file);
                if (next != '\0' && (std::isalnum(static_cast<unsigned char>(next)) || next == '_')) {
                    // consume it
                    nextChar(program_file, line, col); // read and advance line/col
                    value += next;
                } else {
                    break;
                }
            }
            // Check if it's a keyword
            type = checkKeyword(value);
        }
        // Number: start with digit
        else if (std::isdigit(static_cast<unsigned char>(c))) {
            value = c;
            bool isFloat = false;
            // integer part
            while (true) {
                char next = peekChar(program_file);
                if (next != '\0' && std::isdigit(static_cast<unsigned char>(next))) {
                    nextChar(program_file, line, col);
                    value += next;
                } else {
                    break;
                }
            }
            // check for fraction
            char p1 = peekChar(program_file);
            char p2 = peekChar(program_file, 1);
            if (p1 == '.' && p2 != '\0' && std::isdigit(static_cast<unsigned char>(p2))) {
                // consume dot
                nextChar(program_file, line, col);
                value += '.';
                // fractional digits
                while (true) {
                    char next = peekChar(program_file);
                    if (next != '\0' && std::isdigit(static_cast<unsigned char>(next))) {
                        nextChar(program_file, line, col);
                        value += next;
                    } else {
                        break;
                    }
                }
                isFloat = true;
            }
            // If there was a dot but no digit after, it's not part of number (stay as int, dot handled later)
            type = isFloat ? TokenType::FLOAT_LITERAL : TokenType::INT_LITERAL;
        }
        // String literal
        else if (c == '"') {
            value = "";
            bool terminated = false;
            while (true) {
                char nc = nextChar(program_file, line, col);
                if (nc == '\0') break; // EOF inside string
                if (nc == '"') {
                    terminated = true;
                    break;
                }
                if (nc == '\\') {
                    // escape sequence
                    char ec = nextChar(program_file, line, col);
                    if (ec == '\0') break;
                    switch (ec) {
                        case 'n': value += '\n'; break;
                        case 't': value += '\t'; break;
                        case '\\': value += '\\'; break;
                        case '"': value += '\"'; break;
                        default: value += ec; break;
                    }
                } else {
                    value += nc;
                }
            }
            if (!terminated) {
                mma_err(2, "Unterminated string literal at line " + std::to_string(line));
            }
            type = TokenType::STRING_LITERAL;
        }
        // Operators and punctuation
        else {
            switch (c) {
                case '+': {
                    char next = peekChar(program_file);
                    if (next == '+') {
                        nextChar(program_file, line, col);
                        type = TokenType::OP_INCREMENT;
                        value = "++";
                    } else {
                        type = TokenType::OP_PLUS;
                        value = "+";
                    }
                    break;
                }
                case '-': {
                    char next = peekChar(program_file);
                    if (next == '-') {
                        nextChar(program_file, line, col);
                        type = TokenType::OP_DECREMENT;
                        value = "--";
                    } else {
                        type = TokenType::OP_MINUS;
                        value = "-";
                    }
                    break;
                }
                case '*': {
                    char next = peekChar(program_file);
                    if (next == '*') {
                        nextChar(program_file, line, col);
                        type = TokenType::OP_POWER;
                        value = "**";
                    } else {
                        type = TokenType::OP_STAR;
                        value = "*";
                    }
                    break;
                }
                case '/': {
                    char next = peekChar(program_file);
                    if (next == '/') {
                        // Single-line comment: skip until end of line or EOF
                        nextChar(program_file, line, col); // consume second '/'
                        // Skip all characters until newline or EOF
                        while (true) {
                            char nc = peekChar(program_file);
                            if (nc == '\0' || nc == '\n') break;
                            nextChar(program_file, line, col); // consume comment character
                        }
                        // Do not create a token for the comment
                        continue; // skip token creation, go back to main loop
                    } else {
                        type = TokenType::OP_SLASH;
                        value = "/";
                    }
                    break;
                }
                case '%': {
                    type = TokenType::OP_PERCENT; value = "%";
                    break;
                }
                case '=': {
                    char n1 = peekChar(program_file);
                    if (n1 == '=') {
                        char n2 = peekChar(program_file, 1);
                        if (n2 == '=') {
                            nextChar(program_file, line, col); // second =
                            nextChar(program_file, line, col); // third =
                            type = TokenType::OP_STRICT_EQUAL;
                            value = "===";
                        } else {
                            nextChar(program_file, line, col);
                            type = TokenType::OP_EQUAL;
                            value = "==";
                        }
                    } else {
                        type = TokenType::OP_ASSIGN;
                        value = "=";
                    }
                    break;
                }
                case '!': {
                    char next = peekChar(program_file);
                    if (next == '=') {
                        nextChar(program_file, line, col);
                        type = TokenType::OP_NOT_EQUAL;
                        value = "!=";
                    } else {
                        type = TokenType::OP_NOT;
                        value = "!";
                    }
                    break;
                }
                case '<': {
                    char next = peekChar(program_file);
                    if (next == '<') {
                        nextChar(program_file, line, col);
                        type = TokenType::OP_LSHIFT;
                        value = "<<";
                    } else if (next == '=') {
                        nextChar(program_file, line, col);
                        type = TokenType::OP_LESS_EQ;
                        value = "<=";
                    } else {
                        type = TokenType::OP_LESS;
                        value = "<";
                    }
                    break;
                }
                case '>': {
                    char next = peekChar(program_file);
                    if (next == '>') {
                        nextChar(program_file, line, col);
                        type = TokenType::OP_RSHIFT;
                        value = ">>";
                    } else if (next == '=') {
                        nextChar(program_file, line, col);
                        type = TokenType::OP_GREATER_EQ;
                        value = ">=";
                    } else {
                        type = TokenType::OP_GREATER;
                        value = ">";
                    }
                    break;
                }
                case '&': {
                    char next = peekChar(program_file);
                    if (next == '&') {
                        nextChar(program_file, line, col);
                        type = TokenType::OP_AND;
                        value = "&&";
                    } else {
                        // single & not defined, skip
                        continue;
                    }
                    break;
                }
                case '|': {
                    char next = peekChar(program_file);
                    if (next == '|') {
                        nextChar(program_file, line, col);
                        type = TokenType::OP_OR;
                        value = "||";
                    } else {
                        // single | not defined, skip
                        continue;
                    }
                    break;
                }
                // Punctuation
                case '(': type = TokenType::LPAREN; value = "("; break;
                case ')': type = TokenType::RPAREN; value = ")"; break;
                case '{': type = TokenType::LBRACE; value = "{"; break;
                case '}': type = TokenType::RBRACE; value = "}"; break;
                case '[': type = TokenType::LBRACKET; value = "["; break;
                case ']': type = TokenType::RBRACKET; value = "]"; break;
                case ';': type = TokenType::SEMICOLON; value = ";"; break;
                case ':': type = TokenType::COLON; value = ":"; break;
                case '.': type = TokenType::DOT; value = "."; break;
                case ',': type = TokenType::COMMA; value = ","; break;
                default:
                    // Unknown character; we can print an error or ignore
                    mma_err(3, "Unexpected character '" + std::string(1, c) + "' at line " + std::to_string(line));
                    continue; // skip adding token
            }
        }

        // Add token to list
        tokenList.push_back({type, value, line, col - (int)value.length() + 1}); // approximate start column
    }

    // Add EOF token
    tokenList.push_back({TokenType::END_OF_FILE, "", line, col});
}

/**
 * @brief Write all tokens to "tokens.txt"
 */
void dump() {
    std::ofstream out("tokens.txt");
    if (!out.is_open()) {
        mma_err(4, "Could not open tokens.txt for writing");
        return;
    }

    for (const auto& tok : tokenList) {
        out << tokenTypeToString(tok.type)
            << " '" << tok.value << "'"
            << " line " << tok.line << " col " << tok.column << '\n';
    }
    out.close();
    mma_debug << "Token dump written to tokens.txt\n";
}