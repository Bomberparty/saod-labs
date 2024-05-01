#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

typedef struct btree_node {
    int isLeaf;
    int n;
    int* key;
    Node** c;
} Node;

typedef struct btree {
    int t;
    Node* root;
} BTree;

/*
void B-Tree-Insert(T: BTree, k: int):
    r = T.root
    if r.n == 2T.t - 1
        s = Allocate-Node()
        T.root = s
        s.leaf = false
        s.n = 0
        s.c[1] = r
        B-Tree-Split-Child(s, T.t, 1)
        B-Tree-Insert-Nonfull(s, k, T.t)
    else
        B-Tree-Insert-Nonfull(r, k, T.t)
*/

void BTree_SplitChild(Node* x, int t, int i)
{
    Node* z = (Node*)malloc(sizeof(Node));
    Node* y = x->c[i];
    z->isLeaf = y->isLeaf;
    z->n = t - 1;
    for (int j = 1; j <= t - 1; j++) {
        z->key[j] = y->key[j + t];
    }
    if (!(y->isLeaf)){
        for (int j = 1; j <= t; j++) {
            z->c[j] = y->c[j + t];
        }
    }
    y->n = t - 1;
    for (int j = x->n; j >= i; j--) {

    }
}

void BTree_InsertNonfull(Node* x, int k, int t);

void BTree_Insert(BTree* T, int k)
{
    Node* root = T->root;
    if (root->n == 2 * T->t - 1) {
        Node* s = (Node*)malloc(sizeof(Node));
        T->root = s;
        s->isLeaf = 0;
        s->n = 0;
        s->c[0] = root;
    }
}

