#include "bstree.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include "queue.h"


/*------------------------  BSTreeType  -----------------------------*/

struct _bstree {
    BinarySearchTree* parent;
    BinarySearchTree* left;
    BinarySearchTree* right;
    int key;
};

/*------------------------  BaseBSTree  -----------------------------*/

BinarySearchTree* bstree_create(void) {
    return NULL;
}

/* This constructor is private so that we can maintain the oredring invariant on
 * nodes. The only way to add nodes to the tree is with the bstree_add function
 * that ensures the invariant.
 */
BinarySearchTree* bstree_cons(BinarySearchTree* left, BinarySearchTree* right, int key) {
    BinarySearchTree* t = malloc(sizeof(struct _bstree));
    t->parent = NULL;
    t->left = left;
    t->right = right;
    if (t->left != NULL)
        t->left->parent = t;
    if (t->right != NULL)
        t->right->parent = t;
    t->key = key;
    return t;
}

void freenode(const BinarySearchTree* t, void* n) {
    (void)n;
    free((BinarySearchTree*)t);
}

void bstree_delete(ptrBinarySearchTree* t) {
    bstree_depth_postfix(*t, freenode, NULL);
    *t=NULL;
}

bool bstree_empty(const BinarySearchTree* t) {
    return t == NULL;
}

int bstree_key(const BinarySearchTree* t) {
    assert(!bstree_empty(t));
    return t->key;
}

BinarySearchTree* bstree_left(const BinarySearchTree* t) {
    assert(!bstree_empty(t));
    return t->left;
}

BinarySearchTree* bstree_right(const BinarySearchTree* t) {
    assert(!bstree_empty(t));
    return t->right;
}

BinarySearchTree* bstree_parent(const BinarySearchTree* t) {
    assert(!bstree_empty(t));
    return t->parent;
}

/*------------------------  BSTreeDictionary  -----------------------------*/

/* Obligation de passer l'arbre par référence pour pouvoir le modifier */
void bstree_add(ptrBinarySearchTree* t, int v) {
   BinarySearchTree* parent = NULL;
    BinarySearchTree* actu = *t;

    while (actu != NULL) {
        parent = actu;
        if (v < actu->key) {
            actu = actu->left;
        } else if (v > actu->key) {
            actu = actu->right;
        } else {

            return;
        }
    }
    BinarySearchTree* new_node = bstree_cons(NULL, NULL, v);
    new_node->parent = parent;


    if (parent == NULL) {
        *t = new_node; 
    } else if (v < parent->key) {
        parent->left = new_node;
    } else {
        parent->right = new_node;
    }
}

const BinarySearchTree* bstree_search(const BinarySearchTree* t, int v) {
    assert(!bstree_empty(t));
    const BinarySearchTree* new= t;
    while(new){
        if(bstree_key(new)==v){
            return new;
            
        }
        else if(bstree_key(new)<v){
            new=new->right;
            
        }
        else{
            new=new->left;
            
        }
    }
    // NULL maybe
    return new;

}




typedef const BinarySearchTree* (*AccessFunction)(const BinarySearchTree* node);

static const BinarySearchTree* access_left(const BinarySearchTree* node) {
    return node ? node->left : NULL;
}

static const BinarySearchTree* access_right(const BinarySearchTree* node) {
    return node ? node->right : NULL;
}

typedef struct {
    AccessFunction left;
    AccessFunction right;
} ChildAccessors;

static const BinarySearchTree* find_next(const BinarySearchTree* x, ChildAccessors access){
    assert(x != NULL);

    if (access.right(x)) {
        const BinarySearchTree* new = access.right(x);
        while (access.left(new)) {
            new = access.left(new);
        }
        return new;

    } else {
        const BinarySearchTree* new = x->parent;
        while (new && x == access.right(new)) {
            x = new;
            new = new->parent;
        }
        return new;
    }
}



const BinarySearchTree* bstree_successor(const BinarySearchTree* x) {
    assert(x != NULL);
    ChildAccessors successor_access = { access_left, access_right };
    return find_next(x, successor_access);
    }

const BinarySearchTree* bstree_predecessor(const BinarySearchTree* x){
    assert(x != NULL);
    ChildAccessors predecessor_access = { access_right, access_left };
    return find_next(x, predecessor_access);
    }

void bstree_swap_nodes(ptrBinarySearchTree* tree, ptrBinarySearchTree from, ptrBinarySearchTree to) {
    assert(!bstree_empty(*tree) && !bstree_empty(from) && !bstree_empty(to));

    BinarySearchTree* pereF = from->parent;
    BinarySearchTree* pereT = to->parent;
    BinarySearchTree* gaucheF = from->left;
    BinarySearchTree* gaucheT = to->left;
    BinarySearchTree* droiteF = from->right;
    BinarySearchTree* droiteT = to->right;

    // on fait donc le switch mtn 
    if(pereF){
        if(pereF->left == from )
        pereF->left=to;
        else{
            pereF->right=to;
        }
    }

    if(pereT){
        if(pereT->left == to )
        pereT->left=from;
        else{
            pereT->right=from;
        }
    }

    //on switch les enfants aussi

    from->left = gaucheT;
    from->right = droiteT;
    to->left = gaucheF;
    to->right = droiteF;

    gaucheF->parent=to;
    droiteF->parent=to;
    gaucheT->parent=from;
    droiteT->parent=from;

    from->parent=pereT;
    to->parent=pereF;
     // Maj root si nécessaire
    if (*tree == from) *tree = to;
    else if (*tree == to) *tree = from;


}

// t -> the tree to remove from, current -> the node to remove
void bstree_remove_node(ptrBinarySearchTree* t, ptrBinarySearchTree current) {
   
        ptrBinarySearchTree* link_to_modify = NULL;

    // Determine the parent-child link to modify
    if (!current->parent) {
        // Current node is the root
        link_to_modify = t;
    } else if (current->parent->left == current) {
        // Current node is the left child
        link_to_modify = &(current->parent->left);
    } else {
        // Current node is the right child
        link_to_modify = &(current->parent->right);
    }

    // Case 1: Current node is a leaf
    if (current->left == NULL && current->right == NULL) {
        *link_to_modify = NULL; // Disconnect the node
        free(current);
        return;
    }

    // Case 2: Current node has only the right child
    if (current->left == NULL) {
        *link_to_modify = current->right;
        current->right->parent = current->parent; // Update parent pointer
        free(current);
        return;
    }

    // Case 3: Current node has only the left child
    if (current->right == NULL) {
        *link_to_modify = current->left;
        current->left->parent = current->parent; // Update parent pointer
        free(current);
        return;
    }

    // Case 4: Current node has both children
    ptrBinarySearchTree successor = (ptrBinarySearchTree)bstree_successor(current);
    if (successor) {
        // Copy the successor's key to the current node
        current->key = successor->key;
        // Recursively remove the successor
        bstree_remove_node(t, successor);
    }
}

void bstree_remove(ptrBinarySearchTree* t, int v) {
    ptrBinarySearchTree current = *t;
    while (current){
    if (current->key == v)
      break;
    current = ( (current->key > v) ? current->left : current->right );
  }
  if (current) {
    bstree_remove_node(t, current);
  }
}

/*------------------------  BSTreeVisitors  -----------------------------*/

void bstree_depth_prefix(const BinarySearchTree* t, OperateFunctor f, void* environment) {
    if (bstree_empty(t)){
        return;
    }
    f(t,environment);
    bstree_depth_prefix((t->left),f,environment);
    bstree_depth_prefix((t->right), f,environment);

}

void bstree_depth_infix(const BinarySearchTree* t, OperateFunctor f, void* environment) {
    if (bstree_empty(t)){
        return;
    }
    bstree_depth_infix((t->left),f,environment);
    f(t,environment);
    bstree_depth_infix((t->right), f,environment);
}

void bstree_depth_postfix(const BinarySearchTree* t, OperateFunctor f, void* environment) {
    if (bstree_empty(t)){
        return;
    }
    bstree_depth_postfix((t->left),f,environment);
    bstree_depth_postfix((t->right), f,environment);
    f(t,environment);
}

void bstree_iterative_breadth(const BinarySearchTree* t, OperateFunctor f, void* environment) {
    assert(!bstree_empty(t));
    ptrQueue queue = create_queue();
    queue = queue_push(queue, t);
    while (!queue_empty(queue)) {
        const BinarySearchTree* current = (const BinarySearchTree*)queue_top(queue);
        f(current, environment);
        queue = queue_pop(queue);
        if (current->left) 
            queue = queue_push(queue, current->left);
        if (current->right) 
            queue = queue_push(queue, current->right);
    }
    delete_queue(&queue);
}


void bstree_iterative_depth_infix(const BinarySearchTree* t, OperateFunctor f, void* environment) {
   const BinarySearchTree* current = t;
    const BinarySearchTree* prev = NULL;

    while (current) {
        if (!prev || prev == current->parent) {
            // Descend left if possible
            if (current->left) {
                prev = current;
                current = current->left;
            } else {
                // Visit current node
                f(current, environment);
                prev = current;
                current = current->right ? current->right : current->parent;
            }
        } else if (prev == current->left) {
            // Coming back from the left child
            f(current, environment);
            prev = current;
            current = current->right ? current->right : current->parent;
        } else {
            // Coming back from the right child
            prev = current;
            current = current->parent;
        }
    }
}

/*------------------------  BSTreeIterator  -----------------------------*/

struct _BSTreeIterator {
    /* the collection the iterator is attached to */
    const BinarySearchTree* collection;
    /* the first element according to the iterator direction */
    const BinarySearchTree* (*begin)(const BinarySearchTree* );
    /* the current element pointed by the iterator */
    const BinarySearchTree* current;
    /* function that goes to the next element according to the iterator direction */
    const BinarySearchTree* (*next)(const BinarySearchTree* );
};

/* minimum element of the collection */
const BinarySearchTree* goto_min(const BinarySearchTree* e) {
    if(!e){
        return NULL;
    }
    while (e->left)
    {
        e=e->left;
    }
    
	return e;

}

/* maximum element of the collection */
const BinarySearchTree* goto_max(const BinarySearchTree* e) {
    if(!e){
        return NULL;
    }
    while (e->right)
    {
        e=e->right;
    }
    
	return e;
}


/* constructor */
BSTreeIterator* bstree_iterator_create(const BinarySearchTree* collection, IteratorDirection direction) {
    if (!collection){
        return NULL;
    }
    BSTreeIterator* iterator = (BSTreeIterator*)malloc(sizeof(BSTreeIterator));
    if(!iterator){
        return NULL;
    }
    iterator->begin= (direction == forward) ? goto_min : goto_max;
    iterator->collection=collection;
    iterator->current= iterator->begin(collection);
    iterator->next=(direction == forward) ? bstree_successor : bstree_predecessor;
    return iterator;
}

/* destructor */
void bstree_iterator_delete(ptrBSTreeIterator* i) {

    if(i &&*i){
        free(*i);
    }
    *i = NULL;
}

BSTreeIterator* bstree_iterator_begin(BSTreeIterator* i) {
    i->current = i->begin(i->collection);
    return i;
}

bool bstree_iterator_end(const BSTreeIterator* i) {
    return i->current == NULL;
}

BSTreeIterator* bstree_iterator_next(BSTreeIterator* i) {
    i->current = i->next(i->current);
    return i;
}

const BinarySearchTree* bstree_iterator_value(const BSTreeIterator* i) {
    return i->current;
}

