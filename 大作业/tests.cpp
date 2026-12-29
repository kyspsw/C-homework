#include "experiment.hpp"
#include <cstdio>
using namespace lab;
int passed=0;
void test(bool ok,string label) {
    require(ok,label);
    cout<<"PASS "<<++passed<<"  "<<label<<'\n';
}
template<class F> bool rejects(F f) {
    try { f(); } catch(const runtime_error&) { return true; }
    return false;
}
int main() {
    try {
        Grid g=Grid::load("maps/campus.txt");
        test(g.shortest().size()==23,"默认地图最短距离 22");
        test(g.move(0,0)==0 && g.move(0,3)==0 && g.move(1,2)==1,"越界与撞墙留在原位");
        test(rejects([]{Grid::load("maps/invalid.txt");}),"拒绝非矩形");
        test(rejects([]{istringstream in("SSG");Grid::read(in);}),"拒绝重复起点");
        test(rejects([]{istringstream in("");Grid::read(in);}),"拒绝空地图");
        test(rejects([]{Grid::load("maps/no_such_map.txt");}),"缺失文件");
        Config c;
        c.epsilon=1.1;
        test(rejects([&]{c.check();}),"探索率越界");
        c=Config{};
        Agent b(Grid::load("maps/blocked.txt"),c);
        b.train(3);
        test(b.grid.shortest().empty() && !b.evaluate().ok() &&
             b.history.back().steps==c.limit,"不可达地图与回合上限");
        Agent tiny(Grid::load("maps/one.txt"),c);
        tiny.q[1][0]=999;
        test(tiny.target(100,1)==100,"终点不引入后续价值");
        tiny.q[0][1]=20;
        test(tiny.evaluate().steps()==1 && tiny.evaluate().ok(),"相邻终点");
        Agent a(g,c),ref(g,c);
        test(rejects([&]{a.train(-1);}),"拒绝负回合数");
        test(a.evaluate().status=="循环","确定性策略循环检测");
        a.train(40);
        a.save("gridlab_test_temp.sav");
        Agent copy=Agent::load("gridlab_test_temp.sav");
        test(a.q==copy.q && copy.history.size()==40 && copy.grid.rows==g.rows,"快照恢复");
        copy.train(60); ref.train(100);
        test(copy.q==ref.q && copy.history.size()==ref.history.size(),"40+60 回合与连续 100 回合 Q 表相同");
        auto old=ref.q;
        auto path=ref.evaluate();
        test(ref.q==old && path.path==ref.evaluate().path,"评估不写表且可重复");
        test(path.ok() && path.steps()==22,"默认种子达到最短路");
        ofstream("gridlab_test_temp.sav")<<"GRIDLAB1 2\nS.\n.G\n";
        test(rejects([]{Agent::load("gridlab_test_temp.sav");}),"拒绝截断快照");
        remove("gridlab_test_temp.sav");
        c.limit=2;
        Agent shortRun(g,c);
        shortRun.train(10);
        test(!shortRun.evaluate().ok() && shortRun.history.back().steps==2,"步限短于最短路");
        Stats s;
        s.add(false,250); s.add(true,22); s.add(true,24);
        test(s.mean()=="23.00" && Stats{}.mean()=="NA","均值排除失败并处理零成功");
        test(Grid::load("maps/maze.txt").shortest().size()==77,"蛇形走廊最短路 76");
    } catch(const exception& e) { cerr<<"FAIL "<<e.what()<<'\n'; return 1; }
}
