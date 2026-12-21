// Research simulation. One call per team and step. No changes to the standalone player.
#include "soccer.hpp"
#include "arena.hpp"
#include <ctime>
#include <algorithm>

static long long now(clockid_t id) {
    timespec t{};
    if (clock_gettime(id, &t)) _exit(40);
    return t.tv_sec * 1000000000LL + t.tv_nsec;
}

int main(int argc, char **argv) {
    if (argc != 6) return 1;
    TeamBot a(argv[1]), b(argv[2]);
    const int seed = std::atoi(argv[3]), seat = std::atoi(argv[4]);
    if (seed < 0 || (seat != 0 && seat != 1)) return 2;
    FILE *raw = std::fopen(argv[5], "w");
    if (!raw) return 3;
    std::fprintf(raw, "step,A_cpu_ns,A_wall_ns,B_cpu_ns,B_wall_ns\n");
    soccer::Game g(soccer::Config{},seed,seed&1,false);
    int hold=0, lost=0, steal=0, conceded=0, late[2]{};
    while (!g.over) {
        soccer::Action actions[4]{};
        std::fprintf(raw, "%lld", g.t);
        for (int j=0; j<2; ++j) {
            int i = 2*(seat^j);
            auto start=now(CLOCK_THREAD_CPUTIME_ID), wall=now(CLOCK_MONOTONIC);
            (j?b:a).run(g,i,actions);
            auto cpu=now(CLOCK_THREAD_CPUTIME_ID)-start;
            std::fprintf(raw, ",%lld,%lld",cpu,now(CLOCK_MONOTONIC)-wall);
            if (cpu > (g.t ? 30000000LL : 1000000000LL)) {
                ++late[j];
                actions[i] = actions[i+1] = soccer::Action{};
            }
        }
        std::fputc('\n',raw);
        for (auto &act: actions) if (!soccer::Game::action_in_range(act)) return 43;
        const int kickoff=g.kick_team;
        int scored=g.step(actions);
        if (scored<0) continue;
        if (kickoff==seat) ++(scored==seat ? hold : lost);
        else ++(scored==seat ? steal : conceded);
    }
    if (std::fclose(raw)) return 41;
    if (g.t!=1200 || g.score[seat]!=hold+steal || g.score[1-seat]!=lost+conceded) return 44;
    std::printf("%lld,%lld,%d,%d,%d,%d,%d,%d,%s\n", g.score[seat], g.score[1-seat],
                hold,lost,steal,conceded,late[0],late[1],g.digest().c_str());
}
