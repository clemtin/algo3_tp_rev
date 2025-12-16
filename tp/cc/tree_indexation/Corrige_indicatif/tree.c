#include "tree.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

/*------------------------  StaticSearchTree  -----------------------------*/

enum LinkDestination{LEFT = 0, RIGHT, PARENT};

typedef struct _node {
    // Size of the tree rooted at this node
    int size;
    // Key of the node
    int key;
    // Links towards subtrees
    // Use enum values LEFT, RIGHT and PARENT to access to corresponding subtree
    int links[3];

} Node;

struct _tree {
    // number of nodes in the tree
    int num_nodes;
    // node capacity (max number of node before reallocation)
    int capacity;
    // index of the root node
    int root;
    Node* tabNodes;
};

// ----- management of the node array ----- //
bool tree_reserve(StaticSearchTree* tree, int capacity) {
    assert(tree!=NULL);
    Node* newnodes = realloc( tree->tabNodes, sizeof(struct _node) * capacity );
    if ( newnodes == NULL ) {
        return false;
    }
    tree->tabNodes = newnodes;
    tree->capacity = capacity;
    return true;
}

// Note due to realloc, if the link pointer is an address into the node array then, after this call, the link pointer may be invalid.
int tree_add_node(StaticSearchTree* tree, int key, int parent, int* link) {
    assert(tree!=NULL);
    // Store the new node index into the given link
    *link = tree->num_nodes;
    // Check size and reallocate if needed
    if(tree->num_nodes == tree->capacity) {
        if ( !tree_reserve(tree, tree->capacity*2) ) {
            return -1;
        };
    }
    // store the node
    tree->tabNodes[tree->num_nodes].size = 0;
    tree->tabNodes[tree->num_nodes].key = key;
    tree->tabNodes[tree->num_nodes].links[PARENT] = parent;
    tree->tabNodes[tree->num_nodes].links[LEFT] = tree->tabNodes[tree->num_nodes].links[RIGHT] =  -1;
    return tree->num_nodes++;
}

/** Constructor : builds an empty StaticSearchTree
 */
StaticSearchTree* tree_create() {
    StaticSearchTree* tree = malloc( sizeof(struct _tree) );
    tree->num_nodes = 0;
    tree->root = -1;
    tree->tabNodes = NULL;
    tree_reserve(tree, 1);
    return tree;
}

void tree_delete(StaticSearchTree* t) {
    free(t->tabNodes);
    free(t);
}
/** Operator : is the tree empty ?
 * tree_empty : StaticSearchTree -> boolean
 */
bool tree_empty(const StaticSearchTree* t) {
    assert(t!=NULL);
    return t->num_nodes == 0;
}

/** Operator : return the size (number of nodes) of the tree rooted at node.
 */
int tree_size(const StaticSearchTree* t, int node) {
    return tree_isvalidnode(t, node) ? t->tabNodes[node].size : 0;
}

/** Operator : test if a node index is valid for the tree.
 * tree_isvalidnode : StaticSearchTree -> bool
 */
bool tree_isvalidnode(const StaticSearchTree* t, int node) {
    assert(t!=NULL);
    return node >= 0 && node < t->num_nodes;
}

/** Operator : return the root node of the tree
 * @pre !tree_empty(t)
 */
int tree_rootnode(const StaticSearchTree* t) {
    assert ( !tree_empty(t) );
    return t->root;
}

/** Operator : returns the left subtree of the given node.
 * @pre tree_isvalidnode(t) 
 */
int tree_left(const StaticSearchTree* t, int node) {
    assert (tree_isvalidnode(t, node));
    return t->tabNodes[node].links[LEFT];
}

/** Operator : returns the right subtree of the given node.
 * @pre tree_isvalidnode(t) 
 */
int tree_right(const StaticSearchTree* t, int node) {
    assert (tree_isvalidnode(t, node));
    return t->tabNodes[node].links[RIGHT];
}

/** Operator : returns the parent subtree of the given node.
 * @pre tree_isvalidnode(t) 
 */
int tree_parent(const StaticSearchTree* t, int node) {
    assert (tree_isvalidnode(t, node));
    return t->tabNodes[node].links[PARENT];
}

/** Operator : returns the value of the given node of the tree.
 * @pre tree_isvalidnode(t) 
 */
int tree_key(const StaticSearchTree* t, int node) {
    assert (tree_isvalidnode(t, node));
    return t->tabNodes[node].key;
}

/*************************************************************************/
/**                         Control start here                          **/
/*************************************************************************/
/** Nom :                 Prenom :               Num Etud  :            **/

/*
 *  Barème :  
 *    
 *  - Exercice 1 : (2 points)
 *      implantation iterative du constructeur : 1 point
 *      tree_map_on_nodes et tree_search : 1 point
 * 
 *  - Exercice 2 : (4 points)
 *      Visite iterative "simple" dans l'ordre croissant : 1 points
 *      Identification des symetries, et programmation d'ordre supérieur : 2 points
 *      Appel paramétré dans l'ordre croissant et dans l'ordre décroissant : 1 point
 * 
 *  - Exercice 3 : (2 points)
 *      Etablissement de l'invariant de taile sur tous les sous arbre : 2 point
 * 
 *   - Compilation - execution correcte et qualité du code ( 2 points)
 *      Compilation et execution sans warning ni fuite de mémoire : 1 point
 *      Qualité du code : 1 point
 * 
 *    - Exercice 4 : (4 points) 
 *       Indexation itérative dans l'ordre croissant "simple" : 1 points
 *       Identification des symetries définition des foncteurs et code paramétré : 2 points
 *       Appel paramétré dans l'ordre croissant et dans l'ordre décroissant : 1 point
 * 
 *    - Exercice 5 : (5 points) 
 *       Calcul du rang dans l'ordre croissant  "simple" : 1 points
 *       Identification des symetries définition des foncteurs et code paramétré : 3 points
 *       Appel paramétré dans l'ordre croissant et dans l'ordre décroissant : 1 point
 * 
 *    - Compilation - execution correcte ( 1 points)
 *       Compilation et execution sans warning ni fuite de mémoire : 1 point
 */

/* 
 * Exercice 1 : implantation iterative du constructeur
 */
/** Constructor : add a new value to a StaticSearchTree.
 * @param t the tree in which the new key will be added
 * @param k the key to add
 * @return the node id of the added node
 */
int tree_add(StaticSearchTree* t, int k) {
    // Exercice 1 : construction de l'arbre binaire de recherche
    // Algorithme 1.2.2 du sujet, identique aux algorithmes vus en 
    // cours-TD et implantés en TP, seule la représentation interne de l'arbre change
    // lien à mettre à jour
    int* link = &t->root;
    int parent = -1;
    // parcours de l'arbre binaire de recherche jusqu'a la feuille d'insertion
    while ( *link != -1 ) {
        int curkey = tree_key(t, *link);
        parent = *link;
        if ( curkey > k) {
            link = t->tabNodes[parent].links + LEFT;
        } else if ( curkey < k) {
            link = t->tabNodes[parent].links + RIGHT;
        } else {
            // la clé existe, on ne l'ajoute pas
            return *link;
        }
    }
    // On ajoute le nœud sur la feuille trouvée
    int nodeidx = tree_add_node(t, k, parent, link);
    /*
     * Exercice 3 : Etablissement de le l'invariant sur les tailles des sous-arbres
     */
    // On remonte dans l'arbre à partir du nœud inséré en incrémentant les tailles 
    for (int n = nodeidx; n!=-1; n = tree_parent(t, n)) {
        ++t->tabNodes[n].size;
    }
    return nodeidx;
}

/*
 * Exercice 1 : application d'un foncteur sur tous les noeuds sans tenir compte de la topologie
 */
/**
 * Apply a functor on each node of the tree, independantly from the tree topology.
 * @param t the tree to visit
 * @param f the functor to apply on visited nodes
 * @param env opaque pointer to pass to the functor
 */
void tree_map_on_nodes(const StaticSearchTree* t, VisitFunctor f, void* env) {
    // Simple parcours du tableau de nœuds
    for(int i=0; i< t->num_nodes; ++i) {
        f(t, i, env);
    }
}

/*
 * Exercice 1 : Recherche recursive d'une cle dans un arbre
 */
/*
 * recursive helper : nécessaire pour parcourir l'arbre enraciné sur le nœud `node`
 * algorithme identique à celui vu en cours-TD et implanté en TP
 */
int tree_search_helper(const StaticSearchTree* t, int v, int node){
    if (node == -1 || tree_key(t, node) == v) {
        return node;
    }
    if ( tree_key(t, node) > v ) {
        return tree_search_helper(t, v, tree_left(t, node));
    } else {
        return tree_search_helper(t, v, tree_right(t, node));
    }
}

/**
 * search a key on a tree
 * @param t the tree to search in
 * @param k the key to search
 * @return the node index if the node is found, the value -1 if not
 */
int tree_search(const StaticSearchTree* t, int k){
    // recherche récursive à partir de la racine de l'arbre
    return tree_search_helper(t, k, tree_rootnode(t));
}

/* 
 * Exerice 2 : visite iterative dans l'ordre et dans l'ordre inverse avec 
 programmation d'ordre supérieur.
 La synétrie porte sur les access aux fils :
  - par ordre croissant, gauche-racine-droite
  - par ordre decroissant droite-racine-gauche
 */

/* Accessors and function helper */
typedef struct _accessFunctions {
    int (*left)(const StaticSearchTree* , int);
    int (*right)(const StaticSearchTree* , int);
} ChildAccessFunctors;

// Algorithme vu en cours-TD et programmé en TP
void tree_visit_infix(const StaticSearchTree* t, VisitFunctor f, void* env, ChildAccessFunctors accessors) {
    int current = tree_rootnode(t);
    int next = tree_parent(t,current);
    int prev = next;
    while (tree_isvalidnode(t, current)) {
        if (prev == tree_parent(t, current) ) {
            next = accessors.left(t, current);
        }
        if( !tree_isvalidnode(t, next) || prev == accessors.left(t, current)) {
            f(t, current, env);
            next = accessors.right(t, current);
        }
        if( !tree_isvalidnode(t, next) || prev == accessors.right(t, current)) {
            next = tree_parent(t, current);
        }
        prev = current;
        current = next;
    }
}

/** inorder visitor
 * @param t the tree to visit
 * @param f the functor to apply on visited nodes
 * @param env opaque pointer to pass to the functor
 */
void tree_inorder(const StaticSearchTree* t, VisitFunctor f, void* env) {
    ChildAccessFunctors accessors = { tree_left, tree_right};
    tree_visit_infix(t, f, env, accessors);
}

/** reverse order visitor
 * @param t the tree to visit
 * @param f the functor to apply on visited nodes
 * @param env opaque pointer to pass to the functor
 */
void tree_reverseorder(const StaticSearchTree* t, VisitFunctor f, void* env) {
    ChildAccessFunctors accessors = { tree_right, tree_left};
    tree_visit_infix(t, f, env, accessors);
}

/*
 * Exercice 4 : Acces à la clé à partir de son rang dans la suite ordonnée des clés
 *  - gestion des ordres croissants et décroissants par programmation d'ordre supérieur, 
 *  - algorithme 1.2.3 du sujet
 */
/**
 * without code duplication, find the key whose rank in the given order is k
 */
int tree_ith_key(const StaticSearchTree* t, int i, ChildAccessFunctors accessors){
    assert(0 <= i && i < t->num_nodes);
    int n = tree_rootnode(t);
    int r = tree_size(t, accessors.left(t, n));
    while (r!=i) {
        if (r>i) {
            n = accessors.left(t, n);
        } else {
            n = accessors.right(t, n);
            i-= r+1;
        }
        r = tree_size(t, accessors.left(t, n));
    }
    return tree_key(t, n);
}

int tree_ith_lower(const StaticSearchTree* t, int i) {
    ChildAccessFunctors a = {tree_left, tree_right};
    return tree_ith_key(t, i, a);
}

int tree_ith_greater(const StaticSearchTree* t, int i){    
    ChildAccessFunctors a = {tree_right, tree_left};
    return tree_ith_key(t, i, a);
}


/*
 * Exercice 5 : Acces à l'indice, dans la suite ordonnée des clés, d'une clé à partir de sa valeur
 *  - gestion des ordres croissants et décroissants par programmation d'ordre supérieur, 
 */

/* Accessors and function helper 
 * En plus des fonctions d'access, il est necessaire de connaitre la rlation d'ordre (fonction de comparaison)
 */
typedef struct _orderFunctions {
    bool (*order)(int, int); // < ou > 
    ChildAccessFunctors access;
} OrderingFunctors;

bool lt(int a, int b) {
     return a<b;
}

bool gt(int a, int b) {
     return a>b;
}

// Algorithme 1.2.4 du sujet
int get_rank(const StaticSearchTree* t, int k, OrderingFunctors f) {
   assert(tree_search(t, k) > -1);
   int n = tree_rootnode(t);
   int r = 0;
   int tk = tree_key(t, n);
   while( k != tk) {
        if ( f.order(k, tk) ){
            n = f.access.left(t,n);
        } else {
            r += tree_size(t, f.access.left(t, n)) + 1;
            n = f.access.right(t,n);
        }
        tk = tree_key(t, n);
   }
   return r+tree_size(t, f.access.left(t, n));
}

int get_rank_increasing(const StaticSearchTree* t, int k) {
    OrderingFunctors a = {lt, {tree_left, tree_right} };
    return get_rank(t, k, a);
}

int get_rank_decreasing(const StaticSearchTree* t, int k) {
    OrderingFunctors a = {gt, {tree_right, tree_left}};
    return get_rank(t, k, a);
}
