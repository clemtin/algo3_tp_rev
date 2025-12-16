// Need this to use the getline C function on Linux. Works without this on MacOs. Not tested on Windows.
#define _GNU_SOURCE
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#include <math.h>

#include "token.h"
#include "queue.h"
#include "stack.h"


/** 
 * Utilities function to print the token queues
 */
void print_token(const void* e, void* user_param);
void print_queue(FILE* f, Queue* q);

bool isSymbol(char c) {
	return (c=='+'||c=='-'||c=='*'||c=='/'||c=='^'||c=='('||c==')');
}

Queue * stringToTokenQueue(const char* expression) {
	ptrQueue result = create_queue();
	const char * curpos = expression;
	while((*curpos)!='\0') {
		if(isSymbol((*curpos))){
			queue_push(result,create_token_from_string(curpos,1));
			curpos++;
		}
		else if((*curpos)>='0' && (*curpos)<='9'){
			const char * debut = curpos;
			while((*curpos)>='0' && (*curpos)<='9') {
				curpos++;
			}
			int lg = curpos-debut;
			queue_push(result, create_token_from_string(debut,lg));
		}
		else {
			curpos++;
		}
	}
	return result;
}

Queue * shuntingYard(Queue* infix) {
	ptrQueue result = create_queue();
	ptrStack operator = create_stack(queue_size(infix));
	while(!queue_empty(infix)) {
		const Token* token = queue_top(infix);
		queue_pop(infix);
		if(token_is_number(token)) {
			queue_push(result,token);
		}
		else if (token_is_operator(token)) {
			while(!stack_empty(operator)) {
				const Token* top_operator = stack_top(operator);
				if(token_is_operator(top_operator) && 
					((token_operator_priority(top_operator) > token_operator_priority(token)) ||
					(token_operator_priority(top_operator)==token_operator_priority(token) && 
					token_operator_leftAssociative(token)))) {
						queue_push(result,top_operator);
						stack_pop(operator);
					}
					else {
						break;
					}
			}
					stack_push(operator,token);
		}
		else if(token_is_parenthesis(token) && token_parenthesis(token) == '(') {
			stack_push(operator,token);
		}
		else if (token_is_parenthesis(token) && token_parenthesis(token) == ')') {
			while (!stack_empty(operator)) {
				const Token* top = stack_top(operator);
				if (token_is_parenthesis(top) && token_parenthesis(top) == '(') {
					break;
				}
				queue_push(result, top);
				stack_pop(operator);
			}
			if (!stack_empty(operator) &&
				token_is_parenthesis(stack_top(operator)) &&
				token_parenthesis(stack_top(operator)) == '(') {
		
				const Token* leftParenthese = stack_top(operator);
				stack_pop(operator);
				Token* cast_left = (Token*)leftParenthese;
				delete_token(&cast_left);
			}
			Token* cast = (Token*)token;
			delete_token(&cast);
		}		
	else {
		Token * cast = (Token*) token;
		delete_token(&cast);
		}
	}
	while(!stack_empty(operator)) {
		queue_push(result, stack_top(operator));
		stack_pop(operator);
	}
	delete_stack(&operator);
	return result;
}

Token* evaluateOperator(Token* arg1, Token* op, Token* arg2) {
	float argu1 = token_value(arg1);
	float argu2 = token_value(arg2);
	char oper = token_operator(op);
	float result = 1;

	if(oper=='+') {
		result = argu1 + argu2;
	}
	else if(oper=='-') {
		result = argu1 - argu2;
	}
	else if(oper=='*') {
		result = argu1 * argu2;
	}
	else if(oper=='/' && argu2!=0) {
		result = argu1 / argu2;
	}
	else if (oper == '^') {
    	result = powf(argu1,argu2);
	}

	return create_token_from_value(result);
}

float evaluateExpression(Queue* postfix) {
	Stack * operand_s = create_stack(queue_size(postfix));
	Token * result = 0;
	while(!(queue_empty(postfix))){
		const Token * tk = queue_top(postfix);
		Token * token = (Token *)tk;
		queue_pop(postfix);
		if(token_is_operator(token)) {
			const Token * arg2 = stack_top(operand_s);
			Token * operand_2 = (Token *)arg2;
			stack_pop(operand_s);
			const Token * arg1 = stack_top(operand_s);
			Token * operand_1 = (Token *)arg1;
			stack_pop(operand_s);
			result = evaluateOperator(operand_1,token,operand_2);
			delete_token(&operand_1);
            delete_token(&operand_2);
            delete_token(&token);
			stack_push(operand_s,result);
		}
		else if(token_is_number(token)){
			stack_push(operand_s,token);
		}
	}
	const Token * final = stack_top(operand_s);
	Token * last = (Token *)final;
	float value = token_value(last);
	stack_pop(operand_s);
	delete_token(&last);
	delete_stack(&operand_s);
	return value;
}


/** 
 * Function to be written by students
 */
void computeExpressions(FILE* input) {
    char *line = NULL;
    size_t len = 0;
    ssize_t read;

    while ((read = getline(&line, &len, input)) != -1) {
        if (read > 0 && line[read - 1] == '\n') {
            line[read - 1] = '\0';
            read--;
        }
        if (read == 0) {
        }
		else {
        printf("Input : %s\n", line);

        Queue* q = stringToTokenQueue(line);
		printf("Infix : ");
        print_queue(stdout, q);
		printf("\n");

		Queue* q2 = shuntingYard(q);
		printf("Postfix : ");
		print_queue(stdout,q2);
		printf("\n");

		float q3 = evaluateExpression(q2);
		printf("Evaluate : ");
		printf("%f",q3);
		printf("\n");
    	}
	}

    free(line);
}


/** Main function for testing.
 * The main function expects one parameter that is the file where expressions to translate are
 * to be read.
 *
 * This file must contain a valid expression on each line
 *
 */
int main(int argc, char** argv){
	if (argc<2) {
		fprintf(stderr,"usage : %s filename\n", argv[0]);
		return 1;
	}
	
	FILE* input = fopen(argv[1], "r");

	if ( !input ) {
		perror(argv[1]);
		return 1;
	}

	computeExpressions(input);

	fclose(input);
	return 0;
}
 
void print_token(const void* e, void* user_param) {
	FILE* f = (FILE*)user_param;
	Token* t = (Token*)e;
	token_dump(f, t);
}

void print_queue(FILE* f, Queue* q) {
	fprintf(f, "(%d) --  ", queue_size(q));
	queue_map(q, print_token, f);
}
