#include "solver.h"

static int blocks_survive(int n, uint32_t stride)
{
    int i;

    cache_flush();
    for (i = 0; i < n; i++)
        cache_load((uint32_t)i * stride);
    for (i = 0; i < n; i++) {
        if (!cache_load((uint32_t)i * stride))
            return 0;
    }
    return 1;
}

void solve(void)
{
    int b = 0;
    int s;
    int E;
    int write_allocate;
    int policy = POLICY_LRU;
    uint32_t stride;

    cache_flush();
    cache_load(0);
    while (b < 31 && cache_load(1u << b))
        b++;

    stride = 1u << (b + 9);
    for (E = 1; blocks_survive(E + 1, stride); E++)
        ;

    for (s = 0; blocks_survive(E + 1, 1u << (b + s)); s++)
        ;
    stride = 1u << (b + s);

    cache_flush();
    cache_store(0);
    write_allocate = cache_load(0);

    if (E > 1) {
        int trial;
        int i;
        int victim;
        int could_be_lru = 1;
        int could_be_fifo = 1;

        for (trial = 0; trial < 64; trial++) {
            cache_flush();
            for (i = 0; i < E; i++)
                cache_load((uint32_t)i * stride);
            cache_load(0);
            cache_load((uint32_t)E * stride);

            for (victim = 0; victim < E; victim++) {
                if (!cache_load((uint32_t)victim * stride))
                    break;
            }
            if (victim != 1)
                could_be_lru = 0;
            if (victim != 0)
                could_be_fifo = 0;
            if (!could_be_lru && !could_be_fifo)
                break;
        }

        if (could_be_lru)
            policy = POLICY_LRU;
        else if (could_be_fifo)
            policy = POLICY_FIFO;
        else
            policy = POLICY_RANDOM;
    }

    report(b, s, E, policy, write_allocate);
}
