/* Bruno Raimundo 56322
*  Vasco Maria 56374
*  Diogo Chambel
*  Grupo 41
*/
#include <stdio.h>
#include <stdlib.h>
#include "data.h"
#include "entry.h"
#include "tree-private.h"
#include "tree.h"
#include <string.h>
#include "data.h"

/* Função para criar uma nova árvore tree vazia.
 * Em caso de erro retorna NULL.
 */
struct tree_t *tree_create(){
    struct tree_t *nTree;
    nTree = (struct tree_t*) malloc(sizeof(struct tree_t));
    if (nTree == NULL)
        return NULL;
    nTree->size=0;
    nTree->head=NULL;
    nTree->left = NULL;
    nTree->right = NULL;

    return nTree;
};

/* Função para libertar toda a memória ocupada por uma árvore.
 */
void tree_destroy(struct tree_t *tree){
  if (tree != NULL){
    if (tree->head != NULL){
      entry_destroy(tree->head);
      if (tree->left != NULL){
        tree_destroy(tree->left);
      }
      if (tree->right != NULL) {
        tree_destroy(tree->right);
      }
        
    }
     free(tree);
  } 
};

/* Função para adicionar um par chave-valor à árvore.
 * Os dados de entrada desta função deverão ser copiados, ou seja, a
 * função vai *COPIAR* a key (string) e os dados para um novo espaço de
 * memória que tem de ser reservado. Se a key já existir na árvore,
 * a função tem de substituir a entrada existente pela nova, fazendo
 * a necessária gestão da memória para armazenar os novos dados.
 * Retorna 0 (ok) ou -1 em caso de erro.
 */
int tree_put(struct tree_t *tree, char *key, struct data_t *value){
    
    struct data_t *n_value = data_dup(value);
    char *n_key = malloc(strlen(key)+1);
    strcpy(n_key,key);
    struct entry_t *entry = entry_create(n_key,n_value);
    
   if(tree->head == NULL){

        tree->head= entry;
        // entry_dup(entry);

       // entry_destroy(entry);
        
        //tree->left = tree_create();
        //tree->right = tree_create();
        
        tree->size=tree->size +1;
        
        return 0;
    }
    struct tree_t * sitioColocar =encontraEntry(tree, entry);
    if (sitioColocar ==NULL){
      return -1;
    }
    int comparador = entry_compare(entry,sitioColocar->head);
    if (comparador > 0)
    {  
      struct tree_t * colocado = tree_create();
      colocado->head = entry;
      sitioColocar->right= colocado;
      tree->size = tree->size + 1;
      colocado->size = tree->size + 1;
      return 0;
      
    }
    else if(comparador < 0){
      struct tree_t * colocado = tree_create();
      colocado->head = entry;
      sitioColocar->left= colocado;
      tree->size = tree->size + 1;
      colocado->size = tree->size + 1;
      return 0;
    }

    else { 
      //data_replace(tree->head->value,n_value->datasize,n_value->data);
      // entry_replace(tree->head, n_key, n_value);
      //free(entry);
      entry_destroy(sitioColocar->head);
      sitioColocar->head = entry;
      return 0;
    }
    entry_destroy(entry);
     return -1;

}

struct tree_t * encontraEntry(struct tree_t *tree, struct entry_t *entry){
  
  if (tree == NULL) {
    return NULL;

  }
  if (entry == NULL){
    return NULL;
  }
  int value = entry_compare(tree->head, entry);

  if (value == 0) {
    return tree; 

  } else if (value < 0 && tree->right == NULL) {
    return tree;  
    
  } else if (value < 0 && tree->right != NULL) {
    return encontraEntry(tree->right, entry);

  } else if (value > 0 && tree->left == NULL) {
    return tree; 

  } else {
    return encontraEntry(tree->left, entry);
  }

  return tree;
}


/* Função para obter da árvore o valor associado à chave key.
 * A função deve devolver uma cópia dos dados que terão de ser
 * libertados no contexto da função que chamou tree_get, ou seja, a
 * função aloca memória para armazenar uma *CÓPIA* dos dados da árvore,
 * retorna o endereço desta memória com a cópia dos dados, assumindo-se
 * que esta memória será depois libertada pelo programa que chamou
 * a função. Devolve NULL em caso de erro.
 */
struct data_t *tree_get(struct tree_t *tree, char *key){
    char *nova_key= malloc(strlen(key)+1);
    strcpy(nova_key,key);
    struct entry_t *entrada =entry_create(nova_key,NULL);
    struct tree_t *n_tree = encontraEntry(tree,entrada);

    if (n_tree== NULL) {

        entry_destroy(entrada);
        return NULL;
    }

    if (n_tree->head == NULL) {
      entry_destroy(entrada);
       tree_destroy(n_tree);
        return NULL;
    }
    
    else if(entry_compare(n_tree->head,entrada) !=0){
        entry_destroy(entrada);
        return NULL;
    }

    else{
        struct data_t *data =data_dup(n_tree->head->value);
        if(data==NULL){
            data_destroy(data);
            entry_destroy(entrada);
            return NULL;
        }
        
        entry_destroy(entrada);
        return data;
        
    }
};

/* Função para remover um elemento da árvore, indicado pela chave key,
 * libertando toda a memória alocada na respetiva operação tree_put.
 * Retorna 0 (ok) ou -1 (key not found).
 */
int tree_del(struct tree_t *tree, char *key){
  
  if (tree == NULL || key == NULL){
    return -1;
  }

  char * n_key = malloc(strlen(key)+1);
  n_key = strcpy(n_key,key);

  struct entry_t * entry_to_del = entry_create(n_key, NULL);
  
  if (entry_to_del == NULL){
    free(n_key);
    return -1;
  }

  struct tree_t * target = encontraEntry (tree, entry_to_del);

  if (entry_compare(target->head, entry_to_del) != 0){
    entry_destroy (entry_to_del);
    free(target);
    return -1;
  }
  //1 caso - target tem um filho a esquerda
  if (target->left != NULL && target->right == NULL){

    //maior entry na sub-tree esquerda
    struct tree_t * maximo = search_maximo (target->left);
    
    if (maximo == NULL){
      entry_destroy(entry_to_del);
      free (target);
      return -1;
    } 
    // "Elimina" o valor de target, e substitui pelo valor do maximo
    entry_replace(target->head, maximo->head->key, maximo->head->value);
    target = maximo;

    //caso 1-1 O maior valor na sub-tree esquerda tem filhos a esquerda 
    while (target->left != NULL){
      maximo = search_maximo(target->left);

      if (maximo == NULL){
        entry_destroy(entry_to_del);
        free (target);
        return -1;
      } 

      entry_replace(target->head, maximo->head->key, maximo->head->value);
      target = maximo;
    }

    struct tree_t * target_father = encontra_pai(target, tree);
      
    
    if (target_father == NULL) {
        free(maximo);
        free(target);
        tree->size = tree->size - 1;
        return 0;
      }else {
        if (target_father->left == target){
          tree_destroy(target);
          target_father->left = NULL;
        } else {
          tree_destroy(target);
          target_father->right = NULL;
        }
        entry_destroy(entry_to_del);
        free(maximo);
        tree->size = tree->size - 1;
        return 0;
        }
  }

  //2 caso - target tem um filho a direita
  else if (target->left == NULL && target->right != NULL){
    struct tree_t * minimo = search_minimo(target->right);

    if (minimo == NULL){
      entry_destroy(entry_to_del);
      free(target);
      return -1;
    }

    //"Elimina" o valor do target e substitui pelo do minimo
    entry_replace(target->head, minimo->head->key, minimo->head->value);
    target = minimo;

    //caso 2 - 1 O menor valor na sub-tree direita tem filhos a direita
    while(target->right != NULL){
      minimo = search_minimo(target->right);

      if (minimo == NULL){
        entry_destroy(entry_to_del);
        free(target);
        return -1;
      }

      entry_replace(target->head, minimo->head->key, minimo->head->value);
      target = minimo;
    }

    struct tree_t * target_father = encontra_pai(target, tree);
      
    
    if (target_father == NULL) {
        free(minimo);
        free(target);
        tree->size = tree->size - 1;
        return 0;
      }else {
        if (target_father->left == target){
          tree_destroy(target);
          target_father->left = NULL;
        } else {
          tree_destroy(target);
          target_father->right = NULL;
        }
        entry_destroy(entry_to_del);
        free(minimo);
        tree->size = tree->size - 1;
        return 0;
        }
  }

  //3 caso - target ter 2 filhos
  else if(target->left != NULL && target->right != NULL){
    
    //caso 3 - 1 O filho a esquerda nao ter filho a direita
    if (target->left->right == NULL){
      entry_replace (target->head, target->left->head->key, target->left->head->value);
      target = target->left;

      struct tree_t * maximo;

      while (target->left != NULL){
        maximo = search_maximo (target->left);

        if (maximo == NULL){
          entry_destroy(entry_to_del);
          free (target);
          return -1;
        }

        entry_replace (target->head, maximo->head->key, maximo->head->value);
        target = maximo;
      }

      struct tree_t * target_father = encontra_pai(target, tree);
      
      if (target_father == NULL) {
        free(maximo);
        free(target);
        tree->size = tree->size - 1;
        return 0;
      }else {
        if (target_father->left == target){
          tree_destroy(target);
          target_father->left = NULL;
        } else {
          tree_destroy(target);
          target_father->right = NULL;
        }
        entry_destroy(entry_to_del);
        free(maximo);
        tree->size = tree->size - 1;
        return 0;
        }
    }

    //caso 3 - 2 O filho a direita nao ter filho a esquerda
    else if (target->right->left == NULL){
      entry_replace (target->head, target->right->head->key, target->right->head->value);
      target = target->right;

      struct tree_t * minimo;

      while (target->right != NULL){
        minimo = search_minimo(target->right);

        if (minimo == NULL){
          entry_destroy(entry_to_del);
          free (target);
          return -1;
        } 

        entry_replace(target->head, minimo->head->key, minimo->head->value);
        target = minimo;
      }
      struct tree_t * target_father = encontra_pai(target, tree);

      if (target_father == NULL) {
        free(minimo);
        free(target);
        tree->size = tree->size - 1;
        return 0;
      }else {
        if (target_father->left == target){
          tree_destroy(target);
          target_father->left = NULL;
        } else {
          tree_destroy(target);
          target_father->right = NULL;
        }
        entry_destroy(entry_to_del);
        free(minimo);
        tree->size = tree->size - 1;
        return 0;
        }
    }

    //caso 3 - 3 a sub - tree a esquerda ser menos profunda que a sub tree a direita
    else if((tree_height(target->left)) < tree_height(target->right)) {
      //maior entry na sub-tree esquerda
      struct tree_t * maximo = search_maximo (target->left);
    
      if (maximo == NULL){
        entry_destroy(entry_to_del);
        free (target);
        return -1;
      } 
      // "Elimina" o valor de target, e substitui pelo valor do maximo
      entry_replace(target->head, maximo->head->key, maximo->head->value);
      target = maximo;
      //caso 3-3-1 O maior valor na sub-tree esquerda tem filhos a esquerda 
      while (target->left != NULL){
        maximo = search_maximo(target->left);
        

        if (maximo == NULL){

          entry_destroy(entry_to_del);
          free (target);
          return -1;
        }
        
        entry_replace(target->head, maximo->head->key, maximo->head->value);
        target = maximo;
      }

      struct tree_t * target_father = encontra_pai(target, tree);
      if (target_father == NULL) {
        free(maximo);
        free(target);
        tree->size = tree->size - 1;
        return 0;
      }else {
        if (target_father->left == target){
          tree_destroy(target);
          target_father->left = NULL;
        } else {
          tree_destroy(target);
          target_father->right = NULL;
        }
        entry_destroy(entry_to_del);
        free(maximo);
        tree->size = tree->size - 1;
        return 0;
        }

      
      if (target_father == NULL) {
        free(maximo);
        free(target);
        tree->size = tree->size - 1;
        return 0;
      }else {
        if (target_father->left == target){
          tree_destroy(target);
          target_father->left = NULL;
        } else {
          tree_destroy(target);
          target_father->right = NULL;
        }
        entry_destroy(entry_to_del);
        free(maximo);
        tree->size = tree->size - 1;
        return 0;
        }
    } 
    
    //caso 3 - 4 a sub - tree a esquerda ser menos profunda que a sub tree a direita
    else {
       struct tree_t * minimo = search_minimo(target->right);

      if (minimo == NULL){
        entry_destroy(entry_to_del);
        free(target);
        return -1;
      }

      //"Elimina" o valor do target e substitui pelo do minimo
      entry_replace(target->head, minimo->head->key, minimo->head->value);
      target = minimo;

      //caso 3- 4 - 1 O menor valor na sub-tree direita tem filhos a direita
      while(target->right != NULL){
        minimo = search_minimo(target->right);

        if (minimo == NULL){
          entry_destroy(entry_to_del);
          free(target);
          return -1;
        }

        entry_replace(target->head, minimo->head->key, minimo->head->value);
        target = minimo;
      }

      struct tree_t * target_father = encontra_pai(target, tree);
      if (target_father == NULL) {
        free(minimo);
        free(target);
        tree->size = tree->size - 1;
        return 0;
      }else {
        if (target_father->left == target){
          tree_destroy(target);
          target_father->left = NULL;
        } else {
          tree_destroy(target);
          target_father->right = NULL;
        }
        entry_destroy(entry_to_del);
        free(minimo);
        tree->size = tree->size - 1;
        return 0;
        }
    }
  } else {
    entry_destroy(entry_to_del);
    struct tree_t * target_father = encontra_pai(target, tree);

    if (target_father == NULL) {
        free(target);
        tree->size = tree->size - 1;
        return 0;
      }else {
        if (target_father->left == target){
          tree_destroy(target);
          target_father->left = NULL;
        } else {
          tree_destroy(target);
          target_father->right = NULL;
        }
        entry_destroy(entry_to_del);
        tree->size = tree->size - 1;
        return 0;
        }
  }

};


struct tree_t *encontra_pai(struct tree_t *filho, struct tree_t *tree) {

  int value = entry_compare(tree->head, filho->head);

  if(value > 0 && tree->left != NULL){
    if(tree->left != filho){
      return encontra_pai(filho, tree->left);
    }else
    return tree;
  }
  else if (value < 0 && tree->right != NULL ){
    if(tree->right != filho){
      return encontra_pai(filho, tree->right);
    }else
    return tree;
  }

  return NULL;

}






/* Função que devolve o número de elementos contidos na árvore.
 */
int tree_size(struct tree_t *tree){
  return tree->size;
};

/* Função que devolve a altura da árvore.
 */
int tree_height(struct tree_t *tree){
  if(tree == NULL){
    return 0;
  }

  else {
    return 1+ max(tree_height(tree->left),tree_height(tree->right));
  }
 
};

/* Função que devolve um array de char* com a cópia de todas as keys da
 * árvore, colocando o último elemento do array com o valor NULL e
 * reservando toda a memória necessária. As keys devem vir ordenadas segundo a ordenação lexicográfica das mesmas.
 */
char **tree_get_keys(struct tree_t *tree){
  if(tree == NULL){
    return NULL;
  }
  char **result= (char **) calloc(tree_size(tree) +1, sizeof(char*));
  add_elem(result,tree,0);
  result[tree_size(tree)]= NULL;
  return result;
};

void add_elem(char** array,struct tree_t *tree ,int *index){
   
   
   if(tree == NULL){
    return;
    }
  
  
  if(tree->left != NULL){
    add_elem(array,tree->left,index);
    char *chave_array = malloc(strlen(tree->head->key)+1);
    strcpy(chave_array,tree->head->key);
    array[*index] =  chave_array;
    *index++;
  }
  else
  {
    char *chave_array = malloc(strlen(tree->head->key)+1);
    strcpy(chave_array,tree->head->key);
    array[*index] = chave_array;
    *index++;
  
  }
  if(tree->right != NULL){
    add_elem(array,tree->right,index);
  }

  return ;

};


/* Função que devolve um array de void* com a cópia de todas os values da
 * árvore, colocando o último elemento do array com o valor NULL e
 * reservando toda a memória necessária.
 */
void **tree_get_values(struct tree_t *tree){
  void **result= (void **) calloc(tree_size(tree) +1, sizeof(char*));
  add_elem_value(result,tree,0);
  result[tree_size(tree)]= NULL;
};

void  add_elem_value(void** array,struct tree_t *tree ,int *index){
   
   
   if(tree == NULL){
    return;
    }
  
  
  if(tree->left != NULL){
    add_elem_value(array,tree->left,index);
    struct data_t *value_array = data_create2(tree->head->value->datasize,tree->head->value->data);
    array[*index] =  value_array;
    *index++;
  }
  else
  {
    struct data_t *value_array = data_create2(tree->head->value->datasize,tree->head->value->data);
    array[*index] =  value_array;
    *index++;
  
  }
  if(tree->right != NULL){
     add_elem_value(array,tree->right,index);
  }

  return ;


};


/* Função que liberta toda a memória alocada por tree_get_keys().
 */
void tree_free_keys(char **keys){
  int i = 0;
  while(keys[i] != NULL){
    free(keys[i]);
    i+=1;
  }
  free(keys);
};

/* Função que liberta toda a memória alocada por tree_get_values().
 */
void tree_free_values(void **values){
  int i = 0;
  while(values[i] != NULL){
    free(values[i]);
    i+=1;
  }
  free(values);

};


struct tree_t *search_entry(struct tree_t * tree, struct entry_t *entry){
	 if (tree == NULL || entry == NULL) {
    	return NULL;
  	}

  int value = entry_compare(tree->head,entry);


  if (value == 0) {
    return tree; 
  } else if (value < 0 && tree->right == NULL) {
    return NULL;
  } else if (value > 0 && tree->left == NULL) {
    return NULL;
  } else if (value < 0 && tree->right != NULL) {
    return search_entry(tree->right, entry);
  } else {
    return search_entry(tree->left, entry);
  }
};

struct tree_t *search_minimo(struct tree_t * tree){
    if (tree->left == NULL)
    {
        return tree;
    }
    else {
       return  search_minimo(tree->left);
    }
    
};

struct tree_t *search_maximo(struct tree_t * tree){
    if (tree->right == NULL)
    {
        return tree;
    }
    else {
       return  search_maximo(tree->right);
    }
    
};

int max (int x , int y){
  int res;
  if(x>y) return x;
  else return y;
};
