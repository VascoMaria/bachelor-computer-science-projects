#ifndef _TREE_PRIVATE_H
#define _TREE_PRIVATE_H
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "entry.h"
#include "tree-private.h"
#include "tree.h"
#include "data.h"

struct tree_t{
    struct entry_t *head;
    struct tree_t *left;
    struct tree_t *right;
    int size;
};

struct tree_t *search_entry(struct tree_t * tree, struct entry_t *entry);

struct tree_t *encontraEntry(struct tree_t *tree, struct entry_t *entry);

struct tree_t  *search_minimo(struct tree_t * tree);

struct tree_t  *search_maximo(struct tree_t * tree);

struct tree_t *encontra_pai(struct tree_t *filho, struct tree_t *tree);

int max (int x , int y);

void  add_elem_value(void** array,struct tree_t *tree ,int *index);

void add_elem(char** array,struct tree_t *tree ,int *index);

#endif