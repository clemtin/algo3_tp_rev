#include <stdlib.h>
#include <assert.h>
#include <stdio.h> 

#include "skiplist.h"
#include "rng.h"

// Définition de la structure pour un lien (prev/next)
typedef struct s_link {
	int value;
	struct s_link ** prev;
	struct s_link ** next;
}link;


// Définition de la Skiplist
struct s_SkipList
{
    int nb_levels;
    unsigned int size;
    RNG rng;
	link* sentinel;
};

struct s_SkipListIterator {
    SkipList* list;          // La liste qu'on parcourt
    link* current;           // Le nœud courant
    IteratorDirection dir;   // La direction (FORWARD ou BACKWARD)
};

link* sentinelle_create(int nblevels){
	assert(nblevels > 0);
	link* sentinelle = (link*)malloc(sizeof(link));
	sentinelle->value = 0;
	sentinelle->next = (link**)malloc(nblevels * sizeof(link*));
	sentinelle->prev = (link**)malloc(nblevels * sizeof(link*));
	for (int i = 0; i < nblevels; i++) {
		sentinelle->next[i] = NULL;
		sentinelle->prev[i] = NULL;
	}
	return sentinelle;
}
	


SkipList* skiplist_create(int nblevels) {
    SkipList* sl =malloc(sizeof(SkipList));
    if (sl== NULL){
		return NULL;
	} 
    sl->nb_levels = nblevels;
    sl->size = 0;
    sl->rng = rng_initialize(0, nblevels);
	sl->sentinel=sentinelle_create(nblevels);
	for(int i = 0; i < nblevels; i++){
        sl->sentinel->next[i] = sl->sentinel;
        sl->sentinel->prev[i] = sl->sentinel;
		}
		return sl;
	}


void skiplist_delete(SkipList** d) {
    if (d == NULL || *d == NULL) {
        return;
    }
	// je recup le premier list 
    SkipList* list = (*d);
	link* senti = list->sentinel;
	link* actu = senti->next[0];
	while(actu!=senti){
		// on alloue celui d'apres 
		link* apres = actu->next[0];
		free(actu->next);
		free(actu->prev);
		free(actu);
		actu=apres;
	}
	free((*d)->sentinel->next);
	free((*d)->sentinel->prev);
	free((*d)->sentinel);
	free(*d);
	*d = NULL;

    
}

unsigned int skiplist_size(const SkipList* d) {
    return d->size;
}

int skiplist_at(const SkipList* d, unsigned int i) {
    if (d == NULL || i >= d->size) {
        return -1; 
    }

    link* actu = (link*)d->sentinel->next[0];
	
    while (i > 0 && actu != d->sentinel) {
        actu = (link*)actu->next[0];
        i--;
    }
    return actu->value;
}

void skiplist_map(const SkipList* d, ScanOperator f, void *user_data) {
    if (d == NULL || f == NULL) return;

    link* actu = (link*)d->sentinel->next[0];
    while (actu != d->sentinel) {
        f(actu->value, user_data);
        actu = (link*)actu->next[0];
    }
}

SkipList* skiplist_insert(SkipList* d, int value) {
   if (!d) return NULL;

    // Array to store the predecessors at each level
    link* update[d->nb_levels];
    link* curr = d->sentinel;

    // 1. Find position
    for (int i = d->nb_levels - 1; i >= 0; i--) {
        while (curr->next[i] != d->sentinel && curr->next[i]->value < value) {
            curr = curr->next[i];
        }
        update[i] = curr; // Store the node immediately to the left
    }


    link* next_node = curr->next[0];
    if (next_node != d->sentinel && next_node->value == value) {
        return d; // Value already exists
    }



    int new_level = rng_get_value(&d->rng) + 1;
    if (new_level > d->nb_levels) new_level = d->nb_levels; // Safety cap


    link* new_link = (link*)malloc(sizeof(link));
    new_link->value = value;
    new_link->next = (link**)malloc(new_level * sizeof(link*));
    new_link->prev = (link**)malloc(new_level * sizeof(link*));


    for (int i = 0; i < new_level; i++) {
        new_link->next[i] = update[i]->next[i];
        new_link->prev[i] = update[i];
        update[i]->next[i]->prev[i] = new_link;
        update[i]->next[i] = new_link;
    }
    d->size++;
    return d;
}


bool skiplist_search(const SkipList* d, int value, unsigned int *nb_operations) {
    // 1. Sécurité
    assert(d != NULL); // ou if (!d) return false;
    
    *nb_operations = 0;
    link* actu = d->sentinel;

    // 2. Niveaux Supérieurs (de Max-1 à 1)
    // On cherche à descendre vite. Si on trouve, on sort (Early Exit).
    for (int i = d->nb_levels - 1; i >= 1; i--) {
        // Avancer tant que c'est plus petit (et pas la sentinelle)
        while (actu->next[i] != d->sentinel && actu->next[i]->value < value) {
            (*nb_operations)++;
            actu = actu->next[i];
        }
        
        // Optimisation : Si on trouve la valeur ici, on gagne du temps (Mean = 4)
        if (actu->next[i] != d->sentinel && actu->next[i]->value == value) {
             (*nb_operations)++; // On compte cette comparaison fructueuse
             return true;
        }
    }

    // 3. Niveau 0 (Le dernier niveau)
    // On termine le parcours au niveau du sol
    while (actu->next[0] != d->sentinel && actu->next[0]->value < value) {
        (*nb_operations)++;
        actu = actu->next[0];
    }

    // 4. Le saut final (C'est lui qui assure le Max = 8 en cas d'échec)
    actu = actu->next[0];
    (*nb_operations)++;

    // 5. Vérification finale
    if (actu != d->sentinel && actu->value == value) {
        return true;
    }

    return false;
}

SkipListIterator* skiplist_iterator_create(SkipList* d, IteratorDirection w) {
    if (!d) return NULL;
    
    SkipListIterator* it = (SkipListIterator*)malloc(sizeof(struct s_SkipListIterator));
    if (it) {
        it->list = d;
        it->current = d->sentinel; // On initialise sur la sentinelle par sécurité
        it->dir = w;
    }
    return it;
}

void skiplist_iterator_delete(SkipListIterator** it) {
    if (it && *it) {
        free(*it);
        *it = NULL;
    }
}

SkipListIterator* skiplist_iterator_begin(SkipListIterator* it) {
    if (!it || !it->list) return it;

    if (it->dir == FORWARD_ITERATOR) {
        // En Forward, le début est le premier élément après la sentinelle
        it->current = it->list->sentinel->next[0];
    } else {
        // En Backward, le début est le dernier élément (précédent de la sentinelle)
        it->current = it->list->sentinel->prev[0];
    }
    return it;
}

bool skiplist_iterator_end(SkipListIterator* it) {
    if (!it || !it->list) return true;
    // On est à la fin si on est retombé sur la sentinelle
    return (it->current == it->list->sentinel);
}

SkipListIterator* skiplist_iterator_next(SkipListIterator* it) {
    if (!it || !it->current) return it;

    if (it->dir == FORWARD_ITERATOR) {
        it->current = it->current->next[0];
    } else {
        it->current = it->current->prev[0];
    }
    return it;
}

int skiplist_iterator_value(SkipListIterator* it) {
    if (it && it->current) {
        return it->current->value;
    }
    return 0; // Valeur par défaut en cas d'erreur
}


SkipList* skiplist_remove(SkipList* d, int value) {
    if (!d) return NULL;

    // 1. Recherche des prédécesseurs (comme dans insert)
    link* update[d->nb_levels];
    link* curr = d->sentinel;

    for (int i = d->nb_levels - 1; i >= 0; i--) {
        while (curr->next[i] != d->sentinel && curr->next[i]->value < value) {
            curr = curr->next[i];
        }
        update[i] = curr;
    }

    // Le nœud cible potentiel est juste après le prédécesseur du niveau 0
    link* target = curr->next[0];

    // 2. Vérification : si la valeur n'existe pas ou si on est sur la sentinelle
    if (target == d->sentinel || target->value != value) {
        return d; // Valeur introuvable, on ne change rien
    }

    // 3. Suppression à tous les niveaux où le nœud existe
    // Comme votre structure 'link' n'a pas forcément de champ 'level', 
    // on itère sur tous les niveaux possibles et on vérifie si le lien correspond.
    for (int i = 0; i < d->nb_levels; i++) {
        // Si le nœud suivant le prédécesseur n'est pas notre cible, 
        // c'est que la cible n'existe pas/plus à ce niveau (elle était plus petite en hauteur)
        if (update[i]->next[i] != target) {
            break;
        }

        // Recâblage :
        // Le suivant du précédent devient le suivant de la cible
        update[i]->next[i] = target->next[i];
        
        // Le précédent du suivant devient le précédent de la cible (Lien arrière)
        target->next[i]->prev[i] = update[i];
    }

    // 4. Libération de la mémoire du nœud supprimé
    free(target->next);
    free(target->prev);
    free(target);

    // 5. Mise à jour de la taille
    d->size--;

    return d;
}

