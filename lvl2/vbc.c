// Assignment name:		vbc
// Expected files:		*.c *h
// Allowed functions:	malloc, calloc, realloc, free, printf, isdigit, write

// Write a program that prints the result of a mathematical expression given as argument.
// It must handle addition, multiplication and parenthesis. All values are between 0 and 9 included.
// In case of an unexpected symbol, you must print "Unexpected token '%c'\n".
// If the expression ends unexpectedly, you must print "Unexpected end of input\n".
// The same rule applies if finding an unexpected '(' or ')'.
// In case of a syscall failure, you must exit with 1.

// Examples:
// $> ./vbc '1' | cat -e
// 1$
// $> ./vbc '2+3' | cat -e
// 5$
// $> ./vbc '3*4+5' | cat -e
// 17$
// $> ./vbc '3+4*5' | cat -e
// 23$
// $> ./vbc '(3+4)*5' | cat -e
// 35$
// $> ./vbc '(((((2+2)*2+2)*2+2)*2+2)*2+2)*2' | cat -e
// 188$
// $> ./vbc '1+'
// Unexpected end of input
// $> ./vbc '1+2)' | cat -e
// Unexpected token ')'$

// File provided: vbc.c, see below.


//This file is given at the exam

#include <stdio.h>
#include <malloc.h>
#include <ctype.h>

typedef struct node {
    enum {
        ADD,
		SUB,
        MULTI,
		DIV,
        VAL
    }   type;
    int val;
    struct node *l;
    struct node *r;
}   node;

node    *new_node(node n)
{
    node *ret = calloc(1, sizeof(*ret)); // MODIFIED: sizeof(*ret) instead sizeof(n)
    if (!ret)
        return (NULL);
    *ret = n;
    return (ret);
}

void    destroy_tree(node *n)
{
    if (!n)
        return ;
    destroy_tree(n->l);
    destroy_tree(n->r);
    free(n);
}

void    unexpected(char c)
{
    if (c)
        printf("Unexpected token '%c'\n", c);
    else
        printf("Unexpected end of input\n"); // MODIFIED: correct message according to the subject
}

int accept(char **s, char c)
{
    if (**s == c)
    {
        (*s)++;
        return (1);
    }
    return (0);
}

int expect(char **s, char c)
{
    if (accept(s, c))
        return (1);
    unexpected(**s);
    return (0);
}

node *parse_expr(char **s);
node *parse_term(char **s);
node *parse_factor(char **s);

node *parse_factor(char **s)
{
	node *ret = NULL;
	if (accept(s, '('))
	{
		ret = parse_expr(s);
		if (!ret || !expect(s, ')'))
		{
			destroy_tree(ret);
			return (NULL);
		}
	}
	else if (isdigit(**s))
	{
		node n = {VAL, **s - '0', NULL, NULL};
		ret = new_node(n);
		if (!ret)
			return (NULL);
		(*s)++;
	}
	else
	{
		unexpected(**s);
		return (NULL);
	}
	return (ret);
}

node *parse_term(char **s)
{
	int op;
	node *left = parse_factor(s);
	if (!left)
		return (NULL);
	while (**s == '*' || **s == '/')
	{
		if (**s == '*')
			op = MULTI;
		else
			op = DIV;
		(*s)++;
		node *right = parse_factor(s);
		if (!right)
		{
			destroy_tree(left);
			return (NULL);
		}
		node n = {op, 0, left, right};
		left = new_node(n);
		if (!left)
		{
			destroy_tree(right);
			return (NULL);
		}
	}
	return (left);
}

node    *parse_expr(char **s)
{
	int op;
	node *left = parse_term(s);
	if (!left)
		return (NULL);
	while (**s == '+' || **s == '-')
	{
		if (**s == '+')
			op = ADD;
		else
			op = SUB;
		(*s)++;
		node *right = parse_term(s);
		if (!right)
		{
			destroy_tree(left);
			return (NULL);
		}
		node n = {op, 0, left, right};
		left = new_node(n);
		if (!left)
		{
			destroy_tree(right);
			return (NULL);
		}
	}
	return (left);
}

node *parse_expr_wrapper(char *s)
{
	char *ptr = s;
	node *ret = parse_expr(&ptr);
	if (ret && *ptr)
	{
		unexpected(*ptr);
		destroy_tree(ret);
		return (NULL);
	}
	return (ret);
}

int eval_tree(node *tree)
{
    switch (tree->type)
    {
        case ADD:
            return (eval_tree(tree->l) + eval_tree(tree->r));
        case MULTI:
            return (eval_tree(tree->l) * eval_tree(tree->r));
		case DIV:
			return (eval_tree(tree->l) / eval_tree(tree->r));
		case SUB:
			return (eval_tree(tree->l) - eval_tree(tree->r));
        case VAL:
            return (tree->val);
    }
	return (0);
}

int main(int argc, char **argv)
{
    if (argc != 2)
        return (1);
    node *tree = parse_expr_wrapper(argv[1]);
    if (!tree)
        return (1);
    printf("%d\n", eval_tree(tree));
    destroy_tree(tree);
	return (0);
}
