#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Package {
    char id[21];
    int weight;
    struct Package* next;
} Package;

typedef struct PostOffice {
    int min_weight, max_weight;
    Package* head;
    Package* tail;
} PostOffice;

typedef struct Town {
    char name[21];
    int num_offices;
    PostOffice* offices;
} Town;

// Utility to create a package node
Package* create_package(char* id, int weight) {
    Package* p = (Package*)malloc(sizeof(Package));
    strcpy(p->id, id);
    p->weight = weight;
    p->next = NULL;
    return p;
}

// Add package to the tail of the queue
void add_package(PostOffice* office, Package* p) {
    if (!office->head) {
        office->head = office->tail = p;
    } else {
        office->tail->next = p;
        office->tail = p;
    }
}

// Count number of packages in a post office
int count_packages(PostOffice* office) {
    int count = 0;
    Package* curr = office->head;
    while (curr) {
        count++;
        curr = curr->next;
    }
    return count;
}

// Transaction between post offices
void send_packages(PostOffice* sender, PostOffice* receiver) {
    Package* curr = sender->head;
    Package* prev = NULL;
    Package* new_head = NULL;
    sender->tail = NULL; // will rebuild tail with rejected packages

    while (curr) {
        Package* next = curr->next;
        if (curr->weight >= receiver->min_weight && curr->weight <= receiver->max_weight) {
            // move to receiver
            curr->next = NULL;
            add_package(receiver, curr);
        } else {
            // keep in sender's queue
            if (!new_head) {
                new_head = curr;
                sender->tail = curr;
            } else {
                sender->tail->next = curr;
                sender->tail = curr;
            }
            curr->next = NULL;
        }
        curr = next;
    }
    sender->head = new_head;
}

// Print all packages in a town
void print_town(Town* town) {
    printf("%s:\n", town->name);
    for (int i = 0; i < town->num_offices; i++) {
        printf("\t%d:\n", i);
        Package* curr = town->offices[i].head;
        while (curr) {
            printf("\t\t%s\n", curr->id);
            curr = curr->next;
        }
    }
}

// Find town with max number of packages
Town* town_with_most_packages(Town* towns, int n) {
    int max_count = -1;
    Town* result = NULL;
    for (int i = 0; i < n; i++) {
        int sum = 0;
        for (int j = 0; j < towns[i].num_offices; j++)
            sum += count_packages(&towns[i].offices[j]);
        if (sum > max_count) {
            max_count = sum;
            result = &towns[i];
        }
    }
    return result;
}

// Find town by name
Town* find_town_by_name(Town* towns, int n, char* name) {
    for (int i = 0; i < n; i++)
        if (strcmp(towns[i].name, name) == 0)
            return &towns[i];
    return NULL;
}

int main() {
    int T;
    scanf("%d", &T);
    Town* towns = (Town*)malloc(T * sizeof(Town));

    for (int i = 0; i < T; i++) {
        scanf("%s", towns[i].name);
        int M;
        scanf("%d", &M);
        towns[i].num_offices = M;
        towns[i].offices = (PostOffice*)malloc(M * sizeof(PostOffice));

        for (int j = 0; j < M; j++) {
            int P, min_w, max_w;
            scanf("%d %d %d", &P, &min_w, &max_w);
            towns[i].offices[j].min_weight = min_w;
            towns[i].offices[j].max_weight = max_w;
            towns[i].offices[j].head = towns[i].offices[j].tail = NULL;

            for (int k = 0; k < P; k++) {
                char id[21];
                int w;
                scanf("%s %d", id, &w);
                add_package(&towns[i].offices[j], create_package(id, w));
            }
        }
    }

    int Q;
    scanf("%d", &Q);
    while (Q--) {
        int type;
        scanf("%d", &type);
        if (type == 1) {
            char town_name[21];
            scanf("%s", town_name);
            Town* t = find_town_by_name(towns, T, town_name);
            print_town(t);
        } else if (type == 2) {
            char town1[21], town2[21];
            int office1, office2;
            scanf("%s %d %s %d", town1, &office1, town2, &office2);
            Town* t1 = find_town_by_name(towns, T, town1);
            Town* t2 = find_town_by_name(towns, T, town2);
            send_packages(&t1->offices[office1], &t2->offices[office2]);
        } else if (type == 3) {
            Town* t = town_with_most_packages(towns, T);
            printf("Town with the most number of packages is %s\n", t->name);
        }
    }

    return 0;
}

