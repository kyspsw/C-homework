#include "experiment.hpp"
using namespace lab;
int main() {
    try {
        for(string name:{"campus","maze"}) {
            auto g=Grid::load("maps/"+name+".txt");
            for(int n:{30,100,500}) {
                cout<<name<<" / "<<n<<"\n";
                benchmark(g,Config{},n,"results/"+name+to_string(n));
            }
            Agent a(g,Config{});
            a.train(500);
            a.csv("results/"+name);
            a.save("results/"+name+".sav");
        }
    } catch(const exception& e) { cerr<<e.what()<<'\n'; return 1; }
}
