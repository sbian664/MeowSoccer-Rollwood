namespace sampling {
struct DecisionRoot { int meta[12]; float x[3][96]; int y[3][24]; };
struct StepResult {int markers[6],clean,foe,won,lost,score,x,y,wing,deep,who;};
struct BranchBatch { DecisionRoot row[32];int count; };
static BranchBatch *batch;
static StepResult path[1201];
static int branch=-1,number=-1,cap=9,modulus=1,seen,game_seed,selected_index;
static long long skipTime[2];
static int noFork[2];
}
