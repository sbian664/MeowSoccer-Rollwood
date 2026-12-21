#pragma once
// Local team ABI. Isolate symbols with dlmopen on glibc and RTLD_FIRST on macOS.
#include <cassert>
#include <cstdlib>
#include <dlfcn.h>
#include <sys/wait.h>
#include <unistd.h>

using Fn = void (*)(const long long *, const long long *, int *, int *);
struct TeamBot {
    void *h; Fn play;
    int twice = 0;
    explicit TeamBot(const char *name) {
#ifdef __APPLE__
        h = dlopen(name, RTLD_NOW | RTLD_LOCAL | RTLD_FIRST);
#else
        h = dlmopen(LM_ID_NEWLM, name, RTLD_NOW | RTLD_LOCAL);
#endif
        if (!h) {
            fprintf(stderr, "%s\n", dlerror());
            exit(1);
        }
        play = reinterpret_cast<Fn>(dlsym(h, "arena_decide_team"));
        if (!play)
            std::abort();
        if (auto p = static_cast<int *>(dlsym(h, "arena_team_calls_twice")))
            twice = *p != 0;
    }
    void run(const soccer::Game &g, int i, soccer::Action a[4]) const {
        long long raw[2][29]{};
        for (int j = 0; j <= twice; ++j) {
            auto o = g.observe(i + j);
            auto r = raw[j];
            r[0] = o.t;
            r[1] = o.left;
            r[2] = o.my_score;
            r[3] = o.opp_score;
            r[4] = o.mate_msg;
            r[5] = o.bx;
            r[6] = o.by;
            r[7] = o.bvx;
            r[8] = o.bvy;
            for (int h = 0; h < 4; ++h) {
                auto p = o.pl[h];
                auto t = r + 9 + 5 * h;
                t[0] = p.x;
                t[1] = p.y;
                t[2] = p.vx;
                t[3] = p.vy;
                t[4] = p.cd;
            }
        }
        int u[2][5]{};
        play(raw[0], twice ? raw[1] : nullptr, u[0], u[1]);
        for (int j = 0; j < 2; ++j) {
            auto v = u[j];
            a[i + j] = {v[0], v[1], v[2], v[3], v[4]};
        }
    }
};
