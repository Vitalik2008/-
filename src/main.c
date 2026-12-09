#include "avlset.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    AvlSet *set = avlset_create();

    if (!set) {
        fputs("avlset_create failed\n", stderr);
        return EXIT_FAILURE;
    }
    char cmd[32];

    int status = EXIT_SUCCESS;
    while (scanf("%31s", cmd) == 1) {
        long long x, y;
        int32_t res;
        if (strcmp(cmd, "INSERT") == 0) {
            scanf("%lld", &x);
            avlset_insert(set, (int32_t)x);
        } else if (strcmp(cmd, "DELETE") == 0) {
            scanf("%lld", &x);
            avlset_delete(set, (int32_t)x);
        } else if (strcmp(cmd, "EXISTS") == 0) {
            scanf("%lld", &x);
            puts(avlset_exists(set, (int32_t)x) ? "true" : "false");
        } else if (strcmp(cmd, "NEXT") == 0) {
            scanf("%lld", &x);
            if (avlset_next(set, (int32_t)x, &res)) printf("%d\n", res);
            else puts("none");
        } else if (strcmp(cmd, "PREV") == 0) {
            scanf("%lld", &x);
            if (avlset_prev(set, (int32_t)x, &res)) printf("%d\n", res);
            else puts("none");
        } else if (strcmp(cmd, "KTH") == 0) {
            scanf("%lld", &x);
            if (avlset_kth(set, (uint32_t)x, &res)) printf("%d\n", res);
            else puts("none");
        } else if (strcmp(cmd, "RANK") == 0) {
            scanf("%lld", &x);
            printf("%u\n", avlset_rank(set, (int32_t)x));
        } else if (strcmp(cmd, "RANGE_COUNT") == 0) {
            scanf("%lld %lld", &x, &y);
            printf("%u\n", avlset_range_count(set, (int32_t)x, (int32_t)y));
        } else if (strcmp(cmd, "RANGE_SUM") == 0) {
            scanf("%lld %lld", &x, &y);
            printf("%lld\n", (long long)avlset_range_sum(set, (int32_t)x, (int32_t)y));
        } else if (strcmp(cmd, "DELETE_RANGE") == 0) {
            scanf("%lld %lld", &x, &y);
            avlset_delete_range(set, (int32_t)x, (int32_t)y);
        }
    }
    avlset_destroy(set);
    return status;
}
