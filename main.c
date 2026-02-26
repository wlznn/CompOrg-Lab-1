#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "build_tree.h"

int get_str(char s[], int lim)
{
    int c, i;

    i = 0;

    for (i=0; i<lim-1 && (c=getchar())!=EOF && c!='\n'&& c!='\r'; ++i){
        s[i] = c;
    }
    s[i] = '\0';
    return i;
}

void postorder(struct node* root)
{
    if (root == NULL)
        return;

    postorder(root->left);
    postorder(root->right);

    switch (root->type) {
        case VAR:
            printf("%c ", (char)(root->data + 'a'));
            break;

        case CONST:
            printf("%d ", root->data);
            break;

        case UNARYOP:
        case BINARYOP:
            printf("%s ", optable[root->data].symbol);
            break;

        default:
            printf("Unknown ");
    }
}

int main()
{
    char expr1[MAXEXPRLENGTH];
    struct node* root;

    while (get_str(expr1, MAXEXPRLENGTH)) {
        printf("Expression to parse: %s\n", expr1);
        root = build_tree(expr1);
        if(root == NULL){
            printf("tree null"); //debugging cause postfix wouldn't print
        }
        printf("Postfix: ");
        postorder(root);
        printf("\n");
        printf("\n");
    }
    return 0;
}