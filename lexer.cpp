#include <iostream>
#include<unordered_map>
#include <stdlib.h>
#include <vector>
#include <string>
#include <stdio.h>
#include <sys/stat.h>
#include <cstdint>
#define true 1
#define false 0
#define CHUNK_SIZE 65536
using namespace std;
class lexer_error_log
{
private:
	 vector<string> errors;

public:
	void add_error(string error)
	{
		errors.push_back(error);
	}
	void print_log()
	{
		for (string &err : errors)
		{
			cout << err << endl;
		}
	}
	bool has_error()
	{
		return errors.size() > 0;
	}
};

// enumerated data type
typedef enum
{
	DOT,
	NUMBER,
	STRING,
	IDENTIFIER,
	OPEN_BRACKET,
	CLOSE_BRACKET,
	OPERATOR_ADD,
	OPERATOR_SUBTRACT,
	OPERATOR_DIVIDE,
	OPERATOR_ASSIGNMENT,
	OPERATOR_MULTIPLY,
	OPERATOR_EQUAL_TO,
	OPERATOR_LESS_THAN,
	OPERATOR_GREATER_THAN,
	OPERATOR_LESS_THAN_EQUAL_TO,
	OPERATOR_GREATER_THAN_EQUAL_TO,
	KEYWORD_IF,
	KEYWORD_ENDIF,
	KEYWORD_ELSE,
	KEYWORD_VAR
} token_type;

class token
{
public:
	string lexeme;
	string literal;
	token_type type;
	uint64_t line_number;

public:
	token(string lexeme, string literal, token_type type, uint64_t line_number)
	{
		this->lexeme=lexeme;
		this->literal=literal;
		this->type=type;
		this->line_number=line_number;
	}
};
int main(int argc, char *argv[])
{
	if (argc != 2)
	{
		cout << "Usage[ lexer source_file ]";
		return EXIT_FAILURE;
	}

	struct stat s;
	if (stat(argv[1], &s) < 0)
	{
		cout << "Cannot find file";
		return EXIT_FAILURE;
	}
	FILE *f;
	f = fopen(argv[1], "rb");
	lexer_error_log err_log;
	char *buffer;
	buffer = (char *)malloc(sizeof(char) * s.st_size);
	if (buffer == NULL)
	{
		cout << "Low Memory , cannot lex";
	}
	uint64_t remaining_bytes_to_fetch=s.st_size;
	uint64_t bytes_fetched;
	char *ptr = buffer;
	while (remaining_bytes_to_fetch > 0)
	{
		bytes_fetched = fread(ptr, sizeof(char), CHUNK_SIZE, f);
		remaining_bytes_to_fetch -= bytes_fetched;
		ptr += bytes_fetched;
	}
	fclose(f);
	static vector<token> tokens;
	uint64_t buffer_size = s.st_size;
	uint64_t line_number=1;
	string literal;
	unordered_map<string,token_type> keywords;
	keywords.insert("if","KEYWORD_IF");
	keywords.insert("else","KEYWORD_ELSE");
	keywords.insert("then","KEYWORD_THEN");
	keywords.insert("var","KEYWORD_VAR");
	keywords.insert("do","KEYWORD_DO");
	keywords.insert("while","KEYWORD_WHILE");
	keywords.insert("enddo","KEYWORD_ENDDO");
	keywords.insert("endif","KEYWORD_ENDIF");
	keywords.insert("elif","KEYWORD_ELIF");
	keywords.insert("break","KEYWORD_BREAK");
	keywords.insert("continue","KEYWORD_CONTINUE");
	char ch;
	string err_string;
	string word;
	int start;
	int current;
	start = 0;
	current = 0;
	while (current < buffer_size)
	{
		switch (buffer[current])
		{
		case '(':
			tokens.push_back(token(string(buffer + start, current - start + 1), "", OPEN_BRACKET, line_number));
			++current;
			start = current;
			break;
		case ')':
			tokens.push_back(token(string(buffer + start, current - start + 1), "", CLOSE_BRACKET, line_number));
			++current;
			start = current;
			break;
		case '+':
			tokens.push_back(token(string(buffer + start, current - start + 1), "", OPERATOR_ADD, line_number));
			++current;
			start = current;
			break;
		case '-':
			tokens.push_back(token(string(buffer + start, current - start + 1), "", OPERATOR_SUBTRACT, line_number));
			++current;
			start = current;
			break;
		case '*':
			tokens.push_back(token(string(buffer + start, current - start + 1), "", OPERATOR_MULTIPLY, line_number));
			++current;
			start = current;
			break;
		case '/':
			tokens.push_back(token(string(buffer + start, current - start + 1), "", OPERATOR_DIVIDE, line_number));
			++current;
			start = current;
			break;
		case '>':
			if (current < buffer_size && buffer[current + 1] != '=')
			{
				tokens.push_back(token(string(buffer + start, current - start + 1), "", OPERATOR_GREATER_THAN, line_number));
				++current;
				start = current;
				break;
			}
			else
			{
				tokens.push_back(token(string(buffer + start, current - start + 1), "", OPERATOR_GREATER_THAN_EQUAL_TO, line_number));
				++current;
				start = current;
			}
			break;
		case '<':
			if (current < buffer_size && buffer[current + 1] != '=')
			{
				tokens.push_back(token(string(buffer + start, current - start + 1), "", OPERATOR_LESS_THAN, line_number));
				++current;
				start = current;
				break;
			}
			else
			{
				tokens.push_back(token(string(buffer + start, current - start + 1), "", OPERATOR_LESS_THAN_EQUAL_TO, line_number));
				++current;
				start = current;
			}
			break;
		case '=':
			if (current < buffer_size && buffer[current + 1] != '=')
			{
				tokens.push_back(token(string(buffer + start, current - start + 1), "", OPERATOR_ASSIGNMENT, line_number));
				++current;
				start = current;
			}
			else
			{
				tokens.push_back(token(string(buffer + start, current - start + 1), "", OPERATOR_EQUAL_TO, line_number));
				++current;
				start = current;
			}
			break;
		case '0':
		case '1':
		case '2':
		case '3':
		case '4':
		case '5':
		case '6':
		case '7':
		case '8':
		case '9':
			for (++current; current < buffer_size && (buffer[current] >= 48 && buffer[current] <= 57); current++)
				;
			if (current < buffer_size)
			{
				if (buffer[current] == '.')
				{
					if (current < buffer_size - 1 && (buffer[current + 1] >= '0' && buffer[current + 1] <= '9'))
					{
						for (++current; current < buffer_size && buffer[current + 1] >= 48 && buffer[current + 1] <= 57; current++)
							;
					}
				}
			} // if_1 ends
			literal = string(buffer + current, current - start);
			tokens.push_back(token(literal, literal, NUMBER, line_number));
			start = current;
			break;
		case '\n':
			++line_number;
		// case '':
		case '\r':
			++current;
			start = current;
			break;
		default:
			ch=buffer[current];
			if(current<buffer_size && (( ch>='A' && ch<='Z') || (ch>='a'  && ch<='z') || ch='_' ))
			{
				current++;
				ch=buffer[current];
				while(current<buffer_size && (( ch>='A' && ch<='Z') || (ch>='a'  && ch<='z') || ch='_' ))
				{
					current++;
					if(ch<buffer[current]) ch=buffer[current];
				}
				word=string(buffer+start,current-start);
				auto iter=keywords.find(word);
				if(iter==keywords.end())
				{
					tokens.push_back(token(word,"", IDENTIFIER ,line_number));
				}
				else
				{
					tokens.push_back(token(word,"",iter->second,line_number));
				}
				start=current;
				break;
			}
			if(ch='"')
			{
				for(++current;current<buffer_size;current++)
				{
					
				}
			}
			err_string = "Line ";
			err_string = to_string(line_number);
			err_string += string("(");
			err_string += buffer[current];
			err_string += string(")Invalid Symbol");
			err_log.add_error(err_string);
			++current;
			start = current;
		}
	}
	if (err_log.has_error())
	{
		cout << "---------";
		cout << "ERRORS";
		cout << "---------";
		err_log.print_log();
	}

	cout << "---------";
	cout << "TOKENS";
	cout << "---------";
	cout <<"\n" << "Number of Tokens : " << tokens.size()<<endl;
	for (token &t : tokens)
		cout << "Line " << t.line_number << ":" << t.lexeme<<"\n";
	return EXIT_SUCCESS;
}