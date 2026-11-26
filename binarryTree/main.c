#include <stdio.h>
#include <stdlib.h>
#define MAXN 100

typedef char Data;

typedef struct Tree{
    struct Tree* left;
    struct Tree* right;
    Data value;
} Tree;

void initTree(Tree* tree){
    tree->left = NULL;
    tree->right = NULL;
}


typedef struct{
    Tree* data[MAXN];
    int top;
} Stack;

void initStack(Stack* stack){
    stack->top = -1;
}

void push(Stack* stack, Tree* value){
    stack->data[++(stack->top)] = value;
}

Tree* top(Stack* stack){
    return stack->data[stack->top];
}

void pop(Stack* stack){
    --(stack->top);
}

int isEmptyStack(Stack* stack){
    return stack->top == -1;
}




Tree* createTreeFromStdin(){
    Tree* now;
    Data input;
    scanf("%c", &input);
    getchar();
    if(input == '0'){
        now = NULL;
    } else{
        now = (Tree*)malloc(sizeof(Tree));
        now->value = input;
        printf("%c LEFT: ", input);
        now->left = createTreeFromStdin();  
        printf("%c RIGHT: ", input);
        now->right = createTreeFromStdin();
    }
    return now;
}

void RootLeftRight(Tree* tree){
    if(tree == NULL) return;
    printf("%c ", tree->value);
    RootLeftRight(tree->left);
    RootLeftRight(tree->right);
}

void LeftRootRight(Tree* tree){
    if(tree == NULL) return;
    LeftRootRight(tree->left);
    printf("%c ", tree->value);
    LeftRootRight(tree->right);
}

void LeftRightRoot(Tree* tree){
    if(tree == NULL) return;
    LeftRightRoot(tree->left);
    LeftRightRoot(tree->right);
    printf("%c ", tree->value);
}

void RootLeftRightStack(Tree* tree){
    Stack s;
    initStack(&s);
    push(&s, tree);

    while(!isEmptyStack(&s)){
        Tree* now = top(&s);
        pop(&s);
        if(now == NULL) continue;

        printf("%c ", now->value);
        push(&s, now->right);
        push(&s, now->left);
    }
}

void LeftRootRightStack(Tree* tree){
    Stack s;
    initStack(&s);
    push(&s, tree);

    while(!isEmptyStack(&s)){
        Tree* now = top(&s);
        pop(&s);

        if(now != NULL){
            if(now->right != NULL) push(&s, now->right);
            push(&s, now);
            push(&s, NULL);
            if(now->left != NULL) push(&s, now->left);
        } else{
            Tree* output = top(&s);
            pop(&s);
            printf("%c ", output->value);
        }
    }
}

void LeftRightRootStack(Tree* tree){
    Stack s;
    initStack(&s);
    push(&s, tree);

    while(!isEmptyStack(&s)){
        Tree* now = top(&s);
        pop(&s);

        if(now != NULL){ 
            push(&s, now);
            push(&s, NULL);
            if(now->right != NULL) push(&s, now->right); 
            if(now->left != NULL) push(&s, now->left);
        } else{
            Tree* output = top(&s);
            pop(&s);
            printf("%c ", output->value);
        }
    }
}


int main(){
    Tree* tree;
    printf("ROOT: ");
    tree = createTreeFromStdin();
    RootLeftRight(tree);
    putchar('\n');
    LeftRootRight(tree);
    putchar('\n');
    LeftRightRoot(tree);

    putchar('\n');

    RootLeftRightStack(tree);
    putchar('\n');
    LeftRootRightStack(tree);
    putchar('\n');
    LeftRightRootStack(tree);

    return 0;
}