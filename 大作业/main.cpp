#include "experiment.hpp"
#ifdef _WIN32
#include <windows.h>
#endif
using namespace lab;

string ask(string prompt) {
    cout<<prompt<<flush;
    string line;
    if(!getline(cin,line)) throw runtime_error("输入结束");
    return line;
}
template<class... Args> void input(string line,Args&... fields) {
    istringstream in(line);
    require(bool((in>>...>>fields)),"请输入指定类型的完整数据");
    finished(in);
}
int number(string prompt) {
    int n; input(ask(prompt),n); return n;
}
string name() {
    string s=ask("文件名（不含扩展名，仅英文、数字、下划线或短横线）> ");
    require(!s.empty() && s.size()<=48 && s.find_first_not_of(
        "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")==string::npos,"文件名无效");
    return s;
}
void route(const Agent& a) {
    auto b=a.grid.shortest();
    cout<<"BFS 最短路  ";
    if(b.empty()) cout<<"不可达\n";
    else { cout<<b.size()-1<<" 步\n"; a.grid.show(b); }
    if(a.history.empty()) { cout<<"尚未训练\n"; return; }
    Route r=a.evaluate();
    cout<<"贪心评估  "<<r.status<<"  "<<r.steps()<<" 步\n";
    a.grid.show(r.path);
    for(int s:r.path) cout<<'('<<s/a.grid.w+1<<','<<s%a.grid.w+1<<") ";
    cout<<'\n';
    if(r.ok()) cout<<"比最短路多 "<<r.steps()-int(b.size())+1<<" 步\n";
}
void stats(const Agent& a) {
    if(a.history.empty()) { cout<<"暂无记录\n"; return; }
    Stats st;
    for(auto r:a.history) st.add(r.success,r.steps);
    cout<<"训练成功 "<<st.success<<'/'<<st.count<<"  成功率 "<<100.*st.success/st.count
        <<"%  成功平均步数 "<<st.mean()<<'\n';
    int lo,hi;
    input(ask("查询起止回合（如 1 10）> "),lo,hi);
    require(lo>=1 && hi<=st.count && lo<=hi,"回合范围无效");
    for(int i=lo;i<=hi;++i) {
        auto r=a.history[i-1];
        cout<<i<<"  步数 "<<r.steps<<"  成功 "<<r.success<<"  碰撞 "<<r.hits<<"  奖励 "<<r.reward<<'\n';
    }
}
bool confirm() { return ask("将替换当前模型及记录，确认请输入 y > ")=="y"; }
void menu(Agent& a) {
    while(cin) try {
        auto c=a.cfg;
        cout<<"\n=== GridLab | 网格机器人 ===  "<<a.grid.rows.size()<<"×"<<a.grid.w
            <<"  已训练 "<<a.history.size()<<" 回合\n"
            <<"1 地图与参数   2 加载地图   3 编辑格子   4 修改参数\n"
            <<"5 训练或续训   6 路线与BFS  7 历史统计   8 查询Q值\n"
            <<"9 保存快照    10 恢复快照  11 导出CSV   12 对比实验   0 退出\n";
        int k=number("选择 > ");
        if(k==0) break;
        if(k==1) {
            a.grid.show();
            cout<<"学习率 折扣 探索率 步奖 撞墙奖 终点奖 步限 种子\n"
                <<c.alpha<<' '<<c.gamma<<' '<<c.epsilon<<' '<<c.step<<' '
                <<c.wall<<' '<<c.win<<' '<<c.limit<<' '<<c.seed<<'\n';
        } else if(k==2 || k==3) {
            Grid g=a.grid;
            if(k==2) g=Grid::load(ask("地图路径，如 maps/maze.txt > "));
            else {
                int y,x; char ch;
                input(ask("行 列 新字符（从1开始，S/G/./#）> "),y,x,ch);
                require(y>=1 && y<=int(g.rows.size()) && x>=1 && x<=g.w,"坐标越界");
                char& old=g.rows[y-1][x-1];
                require(old!=ch,"重复修改");
                if(ch=='S'||ch=='G') for(auto& line:g.rows)
                    for(char& z:line) if(z==ch) z='.';
                old=ch;
                stringstream in;
                for(auto& row:g.rows) in<<row<<'\n';
                g=Grid::read(in);
            }
            g.show();
            if(g.shortest().empty()) cout<<"警告：终点不可达\n";
            if(confirm()) a=Agent(g,c);
        } else if(k==4) {
            input(ask("学习率 折扣 探索率 步奖 撞墙奖 终点奖 步限 种子\n如 0.4 0.97 0.2 -1 -5 100 250 42 > "),
                  c.alpha,c.gamma,c.epsilon,c.step,c.wall,c.win,c.limit,c.seed);
            c.check();
            if(confirm()) a=Agent(a.grid,c);
        } else if(k==5) {
            int n=number("追加回合数 > ");
            a.train(n,ask("逐回合显示？输入 y 开启 > ")=="y");
            cout<<"训练完成\n"; route(a);
        } else if(k==6) route(a);
        else if(k==7) stats(a);
        else if(k==8) {
            int y,x; input(ask("行 列 > "),y,x);
            require(y>0&&x>0&&y<=int(a.grid.rows.size())&&x<=a.grid.w,"坐标越界");
            require(a.grid.rows[y-1][x-1]!='#',"该格是墙");
            cout<<"上 右 下 左  ";
            for(double v:a.q[(y-1)*a.grid.w+x-1]) cout<<v<<' ';
            cout<<'\n';
        } else if(k==9) {
            string f=name()+".sav";
            if(ifstream(f) && ask("覆盖同名快照？输入 y 确认 > ")!="y") continue;
            a.save(f); cout<<"已保存 "<<f<<'\n';
        } else if(k==10) {
            auto temp=Agent::load(name()+".sav");
            if(confirm()) { a=temp; cout<<"已恢复\n"; }
        } else if(k==11) { a.csv(name()); cout<<"已导出历史与Q表\n"; }
        else if(k==12) benchmark(a.grid,c,number("每次独立训练回合数 > "),"compare");
        else cout<<"无此选项\n";
    } catch(const exception& e) { cout<<"提示："<<e.what()<<'\n'; }
}
int main(int argc,char** argv) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8); SetConsoleCP(CP_UTF8);
#endif
    try {
        istringstream fallback("S..\n.#.\n..G");
        Grid g=Grid::read(fallback);
        if(argc==4 && string(argv[1])=="--bench") {
            int n; input(argv[3],n);
            benchmark(Grid::load(argv[2]),Config{},n,"compare");
            return 0;
        }
        try { g=Grid::load("maps/campus.txt"); }
        catch(const exception& e) { cout<<e.what()<<"，启用内置地图\n"; }
        Agent a(g,Config{});
        menu(a);
    } catch(const exception& e) { cerr<<e.what()<<'\n'; return 1; }
}
