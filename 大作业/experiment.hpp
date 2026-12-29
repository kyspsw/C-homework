#pragma once
#include "storage.hpp"
namespace lab {
struct Stats {
    int count=0, success=0;
    long long steps=0;
    void add(bool ok,int len) {
        ++count;
        if(ok) { ++success; steps+=len; }
    }
    string mean() const {
        if(!success) return "NA";
        ostringstream out;
        out<<fixed<<setprecision(2)<<double(steps)/success;
        return out.str();
    }
};
inline void benchmark(const Grid& g,Config c,int rounds,const string& prefix) {
    require(rounds>0 && rounds<=5000 && 1LL*rounds*c.limit<=2000000,"单组最多 5000 回合、200 万步");
    ofstream out(prefix+"_runs.csv"), summary(prefix+"_summary.csv");
    require(out && summary,"无法写入实验表");
    out<<"alpha,epsilon,seed,rounds,train_wins,eval_win,eval_steps,bfs,gap,reason\n";
    summary<<"alpha,epsilon,rounds,seeds,wins,rate_pct,mean_success_steps,bfs\n";
    auto path=g.shortest();
    int bfs=int(path.size())-1;
    cout<<"学习率  探索率  成功次数  成功平均步数  BFS\n";
    for(double alpha:{.1,.4,.8}) for(double epsilon:{0.,.2,.6}) {
        c.alpha=alpha; c.epsilon=epsilon;
        Stats stat;
        for(int seed:{7,19,42,73,101,137,211,307,401,503}) {
            c.seed=seed;
            Agent a(g,c);
            a.train(rounds);
            auto r=a.evaluate();
            int wins=0;
            for(auto x:a.history) wins+=x.success;
            stat.add(r.ok(),r.steps());
            out<<alpha<<','<<epsilon<<','<<seed<<','<<rounds<<','<<wins<<','<<r.ok()
               <<','<<r.steps()<<','<<bfs<<','<<(r.ok()?to_string(r.steps()-bfs):"NA")
               <<','<<(r.ok()?"ok":r.status=="循环"?"cycle":"timeout")<<'\n';
        }
        summary<<alpha<<','<<epsilon<<','<<rounds<<','<<stat.count<<','<<stat.success
               <<','<<100.0*stat.success/stat.count<<','<<stat.mean()<<','<<bfs<<'\n';
        cout<<alpha<<"       "<<epsilon<<"       "<<stat.success<<"/10       "
            <<stat.mean()<<"        "<<bfs<<'\n';
    }
    out.close(); summary.close();
    require(out && summary,"实验表写入失败");
}
}
