/***********************************************************************
Project Title : Arithmetic Expression Evaluator
Group Name    : MUHAMMAD SAAD KHAN

Compiler Design Phases Implemented:
1. Lexical Analysis (Tokenizer)
2. Syntax Analysis (Parser)
3. Parse Tree Construction
4. Semantic Analysis
5. Expression Evaluation
6. Error Handling

Supported Operators:
+  Addition
-  Subtraction
*  Multiplication
/  Division

Supports Parentheses: ( )

***********************************************************************/

#include <iostream>
#include <vector>
#include <string>
#include <cctype>
#include <stdexcept>

using namespace std;

/***********************************************************************
TOKEN TYPES
***********************************************************************/
enum TokenType
{
    NUMBER,
    PLUS,
    MINUS,
    MULTIPLY,
    DIVIDE,
    LPAREN,
    RPAREN,
    END
};

/***********************************************************************
TOKEN STRUCTURE
Stores token type and value
***********************************************************************/
struct Token
{
    TokenType type;
    double value;

    Token(TokenType t, double v = 0)
    {
        type = t;
        value = v;
    }
};

/***********************************************************************
LEXICAL ANALYZER (TOKENIZER)

Responsibility:
- Read input expression
- Identify numbers
- Identify operators
- Identify parentheses
- Ignore spaces
- Generate token list

Example:
Input : (10+5)*2

Tokens:
(
10
+
5
)
*
2
***********************************************************************/
class Lexer
{
private:
    string text;
    int pos;

public:
    Lexer(string input)
    {
        text = input;
        pos = 0;
    }

    vector<Token> tokenize()
    {
        vector<Token> tokens;

        while (pos < text.length())
        {
            char current = text[pos];

            // Ignore spaces
            if (isspace(current))
            {
                pos++;
                continue;
            }

            // Number recognition
            if (isdigit(current) || current == '.')
            {
                string number;

                while (pos < text.length() &&
                       (isdigit(text[pos]) || text[pos] == '.'))
                {
                    number += text[pos];
                    pos++;
                }

                tokens.push_back(Token(NUMBER, stod(number)));
                continue;
            }

            // Operators and Parentheses
            switch (current)
            {
            case '+':
                tokens.push_back(Token(PLUS));
                break;

            case '-':
                tokens.push_back(Token(MINUS));
                break;

            case '*':
                tokens.push_back(Token(MULTIPLY));
                break;

            case '/':
                tokens.push_back(Token(DIVIDE));
                break;

            case '(':
                tokens.push_back(Token(LPAREN));
                break;

            case ')':
                tokens.push_back(Token(RPAREN));
                break;

            default:
                throw runtime_error(
                    "Lexical Error: Invalid Character '" +
                    string(1, current) + "'");
            }

            pos++;
        }

        // End token
        tokens.push_back(Token(END));

        return tokens;
    }
};

/***********************************************************************
PARSE TREE NODE

Used to construct parse tree
***********************************************************************/
struct Node
{
    string value;

    Node *left;
    Node *right;

    Node(string val)
    {
        value = val;
        left = nullptr;
        right = nullptr;
    }
};

/***********************************************************************
PARSER

Grammar:

Expression -> Term ((+ | -) Term)*

Term -> Factor ((* | /) Factor)*

Factor -> NUMBER
         | ( Expression )

Responsibilities:
- Validate syntax
- Check grammar
- Build parse tree
***********************************************************************/
class Parser
{
private:
    vector<Token> tokens;
    int current;

public:
    Parser(vector<Token> tokenList)
    {
        tokens = tokenList;
        current = 0;
    }

    Token getCurrentToken()
    {
        return tokens[current];
    }

    void eat(TokenType expected)
    {
        if (getCurrentToken().type == expected)
        {
            current++;
        }
        else
        {
            throw runtime_error("Syntax Error: Invalid Expression");
        }
    }

    /***************************************************************
    FACTOR
    ***************************************************************/
    Node* factor()
    {
        Token token = getCurrentToken();

        if (token.type == NUMBER)
        {
            eat(NUMBER);

            return new Node(to_string(token.value));
        }

        else if (token.type == LPAREN)
        {
            eat(LPAREN);

            Node* node = expression();

            eat(RPAREN);

            return node;
        }

        throw runtime_error("Syntax Error: Invalid Expression");
    }

    /***************************************************************
    TERM
    Handles * and /
    ***************************************************************/
    Node* term()
    {
        Node* node = factor();

        while (getCurrentToken().type == MULTIPLY ||
               getCurrentToken().type == DIVIDE)
        {
            Token token = getCurrentToken();

            if (token.type == MULTIPLY)
            {
                eat(MULTIPLY);

                Node* newNode = new Node("*");
                newNode->left = node;
                newNode->right = factor();

                node = newNode;
            }
            else
            {
                eat(DIVIDE);

                Node* newNode = new Node("/");
                newNode->left = node;
                newNode->right = factor();

                node = newNode;
            }
        }

        return node;
    }

    /***************************************************************
    EXPRESSION
    Handles + and -
    ***************************************************************/
    Node* expression()
    {
        Node* node = term();

        while (getCurrentToken().type == PLUS ||
               getCurrentToken().type == MINUS)
        {
            Token token = getCurrentToken();

            if (token.type == PLUS)
            {
                eat(PLUS);

                Node* newNode = new Node("+");
                newNode->left = node;
                newNode->right = term();

                node = newNode;
            }
            else
            {
                eat(MINUS);

                Node* newNode = new Node("-");
                newNode->left = node;
                newNode->right = term();

                node = newNode;
            }
        }

        return node;
    }

    Node* parse()
    {
        Node* root = expression();

        if (getCurrentToken().type != END)
        {
            throw runtime_error("Syntax Error: Invalid Expression");
        }

        return root;
    }
};

/***********************************************************************
SEMANTIC ANALYSIS + EVALUATION

Responsibilities:
- Check division by zero
- Evaluate expression tree
***********************************************************************/
class Evaluator
{
public:
    double evaluate(Node* root)
    {
        if (root == nullptr)
            return 0;

        // Leaf node (number)
        if (root->left == nullptr &&
            root->right == nullptr)
        {
            return stod(root->value);
        }

        double leftValue = evaluate(root->left);
        double rightValue = evaluate(root->right);

        if (root->value == "+")
            return leftValue + rightValue;

        if (root->value == "-")
            return leftValue - rightValue;

        if (root->value == "*")
            return leftValue * rightValue;

        if (root->value == "/")
        {
            // Semantic Error Check
            if (rightValue == 0)
            {
                throw runtime_error(
                    "Semantic Error: Division by Zero");
            }

            return leftValue / rightValue;
        }

        return 0;
    }
};

/***********************************************************************
PRINT TOKENS

Used to demonstrate lexical analysis
***********************************************************************/
void printTokens(vector<Token> tokens)
{
    cout << "\nGenerated Tokens:\n";

    for (auto token : tokens)
    {
        switch (token.type)
        {
        case NUMBER:
            cout << token.value << " ";
            break;

        case PLUS:
            cout << "+ ";
            break;

        case MINUS:
            cout << "- ";
            break;

        case MULTIPLY:
            cout << "* ";
            break;

        case DIVIDE:
            cout << "/ ";
            break;

        case LPAREN:
            cout << "( ";
            break;

        case RPAREN:
            cout << ") ";
            break;

        default:
            break;
        }
    }

    cout << endl;
}

/***********************************************************************
PRINT PARSE TREE

Displays tree structure
***********************************************************************/
void printTree(Node* root, int space = 0)
{
    if (root == nullptr)
        return;

    space += 8;

    printTree(root->right, space);

    cout << endl;

    for (int i = 8; i < space; i++)
        cout << " ";

    cout << root->value << endl;

    printTree(root->left, space);
}

/***********************************************************************
MAIN FUNCTION

Workflow:

Input
   ↓
Lexical Analysis
   ↓
Syntax Analysis
   ↓
Parse Tree
   ↓
Semantic Analysis
   ↓
Evaluation
   ↓
Output
***********************************************************************/
int main()
{
    try
    {
        cout << "========================================\n";
        cout << " ARITHMETIC EXPRESSION EVALUATOR\n";
        cout << " Compiler Design Project\n";
        cout << "========================================\n\n";

        string expression;

        cout << "Enter Arithmetic Expression: ";
        getline(cin, expression);

        /***********************************************************
        STEP 1: LEXICAL ANALYSIS
        ***********************************************************/
        Lexer lexer(expression);

        vector<Token> tokens = lexer.tokenize();

        printTokens(tokens);

        /***********************************************************
        STEP 2: SYNTAX ANALYSIS
        ***********************************************************/
        Parser parser(tokens);

        Node* parseTree = parser.parse();

        cout << "\nParse Tree:\n";
        printTree(parseTree);

        /***********************************************************
        STEP 3: SEMANTIC ANALYSIS + EVALUATION
        ***********************************************************/
        Evaluator evaluator;

        double result = evaluator.evaluate(parseTree);

        /***********************************************************
        STEP 4: OUTPUT
        ***********************************************************/
        cout << "\nResult = " << result << endl;
    }

    catch (exception& e)
    {
        cout << "\n" << e.what() << endl;
    }

    return 0;
}