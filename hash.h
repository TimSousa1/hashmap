#ifndef T_HASHM
#define T_HASHM

#include <stdlib.h>
#include <stdint.h>
#include <string.h>

typedef struct _node{
    char *key;
    void *data;
    uint64_t data_size;
    struct _node *next;
} hashm_node;

typedef struct hashm {
    hashm_node *list;
      uint64_t  size;
      uint64_t (*t_hash)         (char *key);
          void (*free_node_data) (void *data);
} hashm;

uint64_t          t_hash(char *key);
   hashm    create_hashm(const uint64_t size, uint64_t (*t_hash) (char *), void (*free_node_data) (void *data));
    void *get_element_hm(hashm, char *key);
    void   destroy_hashm(hashm);
 int32_t   rm_element_hm(hashm, char *key);
 int32_t  add_element_hm(hashm, char *key, void *data, uint64_t data_size);
    void  free_node_data(void *data);


#ifdef T_HASHM_IMPL
uint64_t t_hash(char *key) {
    uint64_t hash = 5381;

    char c = 0;

    while ((c = *key++)) hash = hash*33 + c;

    return hash;
}

void free_node_data(void *data) {
    return;
}

hashm create_hashm(const uint64_t size, uint64_t (*hash_func) (char *), void (*free_node) (void *data)) {
    hashm hm = {0};

    hm.list = (hashm_node*) calloc(size, sizeof(hashm_node));
    hm.size = size;
    hm.t_hash = hash_func;
    hm.free_node_data = free_node;

    if (!hm.t_hash) hm.t_hash = t_hash;
    if (!hm.free_node_data) hm.free_node_data = free_node_data;

    return hm;
}

void *get_element_hm(hashm hashmap, char *key) {
    uint64_t hash = hashmap.t_hash(key) % hashmap.size;
    hashm_node *cur = hashmap.list+hash;
    hashm_node *it = NULL;

    for (it = cur; it; it = it->next) {
        if (!it->key) return NULL;
        if (strcmp(key, it->key) == 0) {
            return it->data;
        }
    }
    return NULL;
}

void destroy_hashm(hashm hashmap) {
    uint64_t i = 0;
    for (; i < hashmap.size; i++) {
        hashm_node *next = NULL;
        hashm_node *it = hashmap.list+i;
        for (; it; it = next) {
            free(it->key);
            hashmap.free_node_data(it->data);
            free(it->data);
            next = it->next;
            if (it != hashmap.list+i) free(it);
        }
    }
    free(hashmap.list);
}

int32_t rm_element_hm(hashm hashmap, char *key) {
    uint64_t hash = hashmap.t_hash(key) % hashmap.size;
    hashm_node *cur = hashmap.list+hash;
    hashm_node *it = NULL;
    hashm_node *last = NULL;

    if (!cur->key) return 0;

    for (it = cur; it; it = it->next) {
        if (strcmp(it->key, key) == 0) {
            free(it->key);
            hashmap.free_node_data(it->data);
            free(it->data);

            it->key = NULL;
            it->data = NULL;

            if (it == cur && !it->next) {
                return 0;
            }
            else if (it == cur) {
                hashmap.list[hash] = *(cur->next);
                return 0;
            }

            last->next = cur->next;
            free(cur);
            cur = NULL;

            return 0;
        }
        last = it;
    }

    return 0;
}

int32_t add_element_hm(hashm hashmap, char *key, void *data, uint64_t data_size) {
    uint64_t hash = hashmap.t_hash(key) % hashmap.size;

    hashm_node *cur = hashmap.list+hash;
    hashm_node *it = NULL;
    hashm_node *last = NULL;

    if (!cur->key) {      /* it's the first element!*/
        cur->data = malloc(data_size);
        if (!cur->data) return -2;

        memcpy(cur->data, data, data_size);

        cur->key = (char *) malloc(strlen(key)+1);
        if (!cur->key) return -2;

        strcpy(cur->key, key);

        cur->next = NULL;
        return 0;
    }

    for (it = cur; it; it = it->next) {
        last = it;
        if (strcmp(it->key, key) == 0) {
            if (it->data_size >= data_size) {
                memset(it->data, 0, it->data_size);
                memcpy(it->data, data, data_size);
            }
            else {
                hashmap.free_node_data(it->data);
                free(it->data);
                it->data = malloc(data_size);
                if (!it->data) return -2;

                memcpy(it->data, data, data_size);
            }

            return 0;
        }
    }

    /* create new member and assign the data */
    last->next = (hashm_node*) calloc(1, sizeof(hashm_node));
    if (!last->next) return -2;

    last = last->next;

    last->data = malloc(data_size);
    if (!last->data) return -2;

    memcpy(last->data, data, data_size);

    last->key = (char *) malloc(strlen(key)+1);
    if (!last->key) return -2;

    strcpy(last->key, key);

    last->next = NULL;

    return 0;
}
#endif

#endif
