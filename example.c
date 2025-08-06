#include <string.h>
#define T_HASHM_IMPL
#include "hash.h"
#include <stdio.h>
#include <stdint.h>

struct data {
    int count;
    char *example_data;
};

void print_nodehm(hashm_node *node) {
    if (!node) return;
    if (!node->key) {
        printf("\tnull\n");
        return;
    }
    struct data *data = (struct data *) node->data;
    printf("\t%s: %d, %s\n", node->key, data->count, data->example_data);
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


void free_data(void *raw_data) {
    struct data *data = (struct data *) raw_data;
    free(data->example_data);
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

    /* use default hashing and freeing */
    hashm hashmap = create_hashm(15, NULL, free_data);

    char *example_data = "example";
    int example_sz = strlen(example_data)+1;

    char buf[128] = {0};
    while (fscanf(file, "%s", buf) != EOF) {
        struct data *data = get_element_hm(hashmap, buf);
        if (!data) {
            struct data new_data = {0};
            new_data.count = 1;
            new_data.example_data = calloc(example_sz, sizeof(char));
            strncpy(new_data.example_data, example_data, example_sz);

            add_element_hm(hashmap, buf, &new_data, sizeof(struct data));

            continue;
        }
        data->count++;
    }

    print_hm(hashmap);
    destroy_hashm(hashmap);

    fclose(file);

    return 0;
}
