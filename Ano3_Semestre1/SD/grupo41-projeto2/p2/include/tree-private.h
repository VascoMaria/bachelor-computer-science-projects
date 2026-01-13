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




#endif
