#define T_HASHM_IMPL
#include "hash.h"
#include <stdio.h>
#include <stdint.h>

void print_nodehm(hashm_node *node) {
    if (!node) return;
    if (!node->key) {
        printf("\tnull\n");
        return;
    }
    printf("\t%s: %d\n", node->key, *(int*) node->data);
}

void print_hm(hashm hm) {
    for (uint64_t i = 0; i < hm.size; i++) {
        printf("node %lu\n", i);
        for (hashm_node *node = hm.list+i; node; node = node->next) {
            print_nodehm(node);
        }
    }
    printf("\n\n\n");
}


int main(int argc, char **argv) {


    if (argc != 2) {
        fprintf(stderr, "Too many/Not enough arguments!");
        return -1;
    }

    char *filename = argv[1];
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("fopen()");
        return -1;
    }

    hashm hashmap = create_hashm(512, t_hash);

    char buf[128] = {0};
    while (fscanf(file, "%s", buf) != EOF) {
        int *data = get_element_hm(hashmap, buf);
        if (!data) {
            int val = 1;
            add_element_hm(hashmap, buf, &val, sizeof(int));
            continue;
        }
        *data = *data+1;
    }

    print_hm(hashmap);
    destroy_hashm(hashmap);

    fclose(file);

    return 0;
}
