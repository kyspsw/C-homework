#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <queue>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace lab {
using namespace std;
inline void require(bool ok, const string& msg="数据格式错误") {
    if (!ok) throw runtime_error(msg);
}
inline void finished(istream& in) {
    string extra;
    require(!(in >> extra) && in.eof(), "多余数据或读取失败");
}
struct Grid {
    vector<string> rows;
    int w=0, start=-1, goal=-1;
    int size() const { return int(rows.size())*w; }
    static Grid read(istream& in) {
        Grid g;
        string s;
        while (in >> s) {
            if (!g.w) g.w=int(s.size());
            require(g.w<=40 && int(s.size())==g.w && g.rows.size()<40,"地图须为矩形，最大 40×40");
            for(int x=0;x<g.w;++x) {
                char c=s[x];
                require(string("SG.#").find(c)!=string::npos,"未知地图字符");
                if(c=='S' || c=='G') {
                    int& pos=c=='S'?g.start:g.goal;
                    require(pos==-1,"重复的起点或终点");
                    pos=g.size()+x;
                }
            }
            g.rows.push_back(s);
        }
        require(in.eof() && g.start>=0 && g.goal>=0,"缺少起点或终点");
        return g;
    }
    static Grid load(string file) {
        ifstream in(file);
        require(bool(in),"地图打开失败");
        return read(in);
    }
    // 上、右、下、左。越界或撞墙时状态不变。
    int move(int s,int a) const {
        static const int dy[]={-1,0,1,0}, dx[]={0,1,0,-1};
        int y=s/w+dy[a], x=s%w+dx[a];
        if(y<0 || x<0 || y>=int(rows.size()) || x>=w || rows[y][x]=='#') return s;
        return y*w+x;
    }
    vector<int> shortest() const {
        vector<int> parent(size(),-1);
        queue<int> q;
        q.push(start); parent[start]=start;
        while(!q.empty()) {
            int s=q.front(); q.pop();
            if(s==goal) break;
            for(int a=0;a<4;++a) {
                int t=move(s,a);
                if(parent[t]!=-1) continue;
                parent[t]=s; q.push(t);
            }
        }
        vector<int> path;
        if(parent[goal]<0) return path;
        for(int s=goal;s!=start;s=parent[s]) path.push_back(s);
        path.push_back(start);
        reverse(path.begin(),path.end());
        return path;
    }
    void show(const vector<int>& path={}) const {
        auto view=rows;
        for(int s:path) if(s!=start && s!=goal) view[s/w][s%w]='*';
        for(auto& line:view) cout<<"  "<<line<<'\n';
    }
};
struct Config {
    double alpha=.4, gamma=.97, epsilon=.2, step=-1, wall=-5, win=100;
    int limit=250, seed=42;
    void check() const {
        require(alpha>0 && alpha<=1 && gamma>=0 && gamma<=1 &&
                epsilon>=0 && epsilon<=1 && abs(step)<=1000 &&
                abs(wall)<=1000 && abs(win)<=1000 && limit>=1 &&
                limit<=5000 && seed>=0,"参数超出允许范围");
    }
};
struct Record { int steps, success, hits; double reward; };
struct Route {
    vector<int> path;
    string status;
    int steps() const { return int(path.size())-1; }
    bool ok() const { return status=="成功"; }
};
class Agent {
    mt19937 rng;
    // 用原始随机数定义采样规则，减少不同标准库间的差异。
    double random01() { return rng()/4294967296.0; }
public:
    Grid grid;
    Config cfg;
    vector<array<double,4>> q;
    vector<Record> history;
    Agent(Grid g,Config c):rng(c.seed),grid(g),cfg(c),q(g.size(),array<double,4>{}) {
        cfg.check();
    }
    int greedy(int s) const {
        return int(max_element(q[s].begin(),q[s].end())-q[s].begin());
    }
    int choose(int s) {
        if(random01()<cfg.epsilon) return int(rng()%4);
        double best=q[s][greedy(s)];
        int ties[4], n=0;
        for(int a=0;a<4;++a) if(q[s][a]==best) ties[n++]=a;
        return ties[rng()%n];
    }
    double target(double reward,int t) const {
        if(t==grid.goal) return reward;
        return reward+cfg.gamma*q[t][greedy(t)];
    }
    Record episode() {
        Record rec{};
        int s=grid.start;
        while(rec.steps<cfg.limit && s!=grid.goal) {
            int a=choose(s), t=grid.move(s,a);
            double r=t==grid.goal?cfg.win:(s==t?cfg.wall:cfg.step);
            q[s][a]+=cfg.alpha*(target(r,t)-q[s][a]);
            ++rec.steps; rec.hits+=s==t; rec.reward+=r;
            s=t;
        }
        rec.success=s==grid.goal;
        return rec;
    }
    void train(int n,bool verbose=false) {
        require(n>0 && history.size()+n<=100000,"回合总数须为 1 至 100000");
        while(n--) {
            Record r=episode();
            history.push_back(r);
            if(verbose) cout<<history.size()<<"  "<<r.steps<<" 步  "
                <<(r.success?"成功":"超时")<<"  碰撞 "<<r.hits<<"  奖励 "<<r.reward<<'\n';
        }
    }
    // 正式评估不使用随机数，不更新 Q。确定性策略重访同一状态必然循环。
    Route evaluate() const {
        int s=grid.start;
        Route r{{s},"超时"};
        vector<bool> seen(grid.size());
        seen[s]=true;
        while(r.steps()<cfg.limit) {
            s=grid.move(s,greedy(s));
            r.path.push_back(s);
            if(s==grid.goal) { r.status="成功"; break; }
            if(seen[s]) { r.status="循环"; break; }
            seen[s]=true;
        }
        return r;
    }
    void save(const string&) const;
    static Agent load(const string&);
    void csv(const string&) const;
};
}
