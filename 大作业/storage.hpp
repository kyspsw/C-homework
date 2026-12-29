#pragma once
#include "grid.hpp"

namespace lab {
// 同一个快照记录环境、参数、Q 表、训练历史和随机数状态。
inline void Agent::save(const string& file) const {
    ofstream out(file);
    require(bool(out),"无法写入快照");
    out<<setprecision(17)<<"GRIDLAB1 "<<grid.rows.size()<<'\n';
    for(auto& s:grid.rows) out<<s<<'\n';
    out<<cfg.alpha<<' '<<cfg.gamma<<' '<<cfg.epsilon<<' '<<cfg.step<<' '
       <<cfg.wall<<' '<<cfg.win<<' '<<cfg.limit<<' '<<cfg.seed<<'\n';
    for(auto& row:q) {
        for(double v:row) out<<v<<' ';
        out<<'\n';
    }
    out<<history.size()<<'\n';
    for(auto r:history) out<<r.steps<<' '<<r.success<<' '<<r.hits<<' '<<r.reward<<'\n';
    out<<rng<<"\nEND\n";
    out.close();
    require(bool(out),"快照写入失败");
}
inline Agent Agent::load(const string& file) {
    ifstream in(file);
    require(bool(in),"快照不存在");
    int h,n;
    string tag,s;
    require(bool(in>>tag>>h) && tag=="GRIDLAB1" && h>0 && h<=40,"快照头损坏");
    stringstream map;
    while(h--) { require(bool(in>>s)); map<<s<<'\n'; }
    Config c;
    require(bool(in>>c.alpha>>c.gamma>>c.epsilon>>c.step>>c.wall>>c.win>>c.limit>>c.seed));
    Agent a(Grid::read(map),c);
    for(auto& row:a.q) for(double& v:row)
        require(bool(in>>v) && isfinite(v) && abs(v)<=1e12,"Q 表损坏");
    require(bool(in>>n) && n>=0 && n<=100000,"记录数量错误");
    while(n--) {
        Record r;
        require(bool(in>>r.steps>>r.success>>r.hits>>r.reward) &&
            r.steps>=1 && r.steps<=c.limit && r.hits>=0 && r.hits<=r.steps &&
            (r.success==1 || (r.success==0 && r.steps==c.limit)) &&
            isfinite(r.reward),"训练记录损坏");
        a.history.push_back(r);
    }
    require(bool(in>>a.rng>>tag) && tag=="END","快照不完整");
    finished(in);
    return a;
}
inline void Agent::csv(const string& prefix) const {
    ofstream data(prefix+"_history.csv"), values(prefix+"_q.csv");
    require(data && values,"无法导出");
    data<<"episode,steps,success,hits,reward\n"<<setprecision(17);
    int i=0;
    for(auto r:history)
        data<<++i<<','<<r.steps<<','<<r.success<<','<<r.hits<<','<<r.reward<<'\n';
    values<<"row,col,up,right,down,left\n"<<setprecision(17);
    for(int s=0;s<grid.size();++s) {
        values<<s/grid.w+1<<','<<s%grid.w+1;
        for(double v:q[s]) values<<','<<v;
        values<<'\n';
    }
    data.close(); values.close();
    require(data && values,"CSV 写入失败");
}
}
