/*-----------------------------------------------------------------*/
/*
 Licence Informatique - Algorithmique 3
 Mathias Paulin (Mathias.Paulin@irit.fr)
 
 Interface pour l'implantation du TAD StaticSearchTree.

 */
/*-----------------------------------------------------------------*/
#ifndef __STATIC_TREE__H__
#define __STATIC_TREE__H__
#include <stdbool.h>

/*------------------------  StaticSearchTree  -----------------------------*/
/*------------------------  Operateurs fournis  -----------------------------*/

/** Opaque definition of the type StaticSearchTree */
typedef struct _tree StaticSearchTree;

/** Constructor : builds an empty StaticSearchTree
 */
StaticSearchTree* tree_create();

/** Desructor : deletes the StaticSearchTree
 */
void tree_delete(StaticSearchTree* t);

/** Operator : is the tree empty ?
 */
bool tree_empty(const StaticSearchTree* t);

/** Operator : test if a node index is valid for the tree.
 */
bool tree_isvalidnode(const StaticSearchTree* t, int node);

/** Operator : return the root node of the tree
 * @pre !tree_empty(t)
 */
int tree_rootnode(const StaticSearchTree* t);

/** Operator : returns the left subtree of the given node.
 * @pre tree_isvalidnode(t) 
 */
int tree_left(const StaticSearchTree* t, int node);

/** Operator : returns the right subtree of the given node.
 * @pre tree_isvalidnode(t) 
 */
int tree_right(const StaticSearchTree* t, int node);

/** Operator : returns the parent subtree of the given node.
 * @pre tree_isvalidnode(t) 
 */
int tree_parent(const StaticSearchTree* t, int node);

/** Operator : returns the value of the given node of the tree.
 * @pre tree_isvalidnode(t) 
 */
int tree_key(const StaticSearchTree* t, int node);

/** Operator : return the size (number of nodes) of the tree rooted at node.
 * @pre tree_isvalidnode(t, node)
 */
int tree_size(const StaticSearchTree* t, int node);

/** Functor with user data to be used with the several visitors that can run on trees.
 *  This functor receive as argument the tree, the node index that should be processed and an opaque
 *  pointer to user provided environment.
 */
typedef void(*VisitFunctor)(const StaticSearchTree* t, int nodeidx, void* env);

/***************************************************************************************/
/**             Control requires implementing these functions                         **/
/***************************************************************************************/

/*
 * Exercice 1 : add a key on a binary search tree and map a functor on all nodes of the tree 
 */
/** Constructor : add a new value to a StaticSearchTree.
 * @param t the tree in which the new key will be added
 * @param k the key to add
 * @return the node id of the added node
 */
int tree_add(StaticSearchTree* t, int k);

/**
 * Apply a functor on each node of the tree, independantly from the tree topology.
 * @param t the tree to visit
 * @param f the functor to apply on visited nodes
 * @param env opaque pointer to pass to the functor
 */
void tree_map_on_nodes(const StaticSearchTree* t, VisitFunctor f, void* env);

/*
 * Exercice 1 : search for a keay in a binary search tree
 */
/**
 * search a key on a tree
 * @param t the tree to search in
 * @param k the key to search
 * @return the node index if the node is found, the value -1 if not
 */
int tree_search(const StaticSearchTree* t, int k);

/*------------------------  TreeVisitors  -----------------------------*/

/*
 * Exercice 2 : visit a tree in key increasing order and in key decreasing order
 */
/** inorder visitor
 * @param t the tree to visit
 * @param f the functor to apply on visited nodes
 * @param env opaque pointer to pass to the functor
 */
void tree_inorder(const StaticSearchTree* t, VisitFunctor f, void *env);

/** reverse order visitor 
 * @param t the tree to visit
 * @param f the functor to apply on visited nodes
 * @param env opaque pointer to pass to the functor
 */
void tree_reverseorder(const StaticSearchTree* t, VisitFunctor f, void* env);

/* 
 * Exercice 3 : 
 * (in private implementation) : establish an invariant on all nodes allowing to 
 * developp the following functions
 */
/* 
 * Exercice 4 : 
 * without code duplication, find the key whose index (rank) in the identified order is i
 */
/**
 * Find the key at rank i in increasing order
 * @pre tree_isvalidnode(t, i)
 */
int tree_ith_lower(const StaticSearchTree* t, int i);

/**
 * Find the key at rank i in decreasing order
 * @pre tree_isvalidnode(t, i)
 */
int tree_ith_greater(const StaticSearchTree* t, int i);

/* 
 * Exercice 5 : 
 * without code duplication, find the rank of the key k and key whose rank in the identified
 */
/**
 * Find the rank, in increasing order, of the key k
 * @pre tree_search(t, k) > -1
 */
int get_rank_increasing(const StaticSearchTree* t, int k);

/**
 * Find the rank, in decreasing order, of the key k
 * @pre tree_search(t, k) > -1
 */
int get_rank_decreasing(const StaticSearchTree* t, int k);

#endif /* __STATIC_TREE__H__ */
