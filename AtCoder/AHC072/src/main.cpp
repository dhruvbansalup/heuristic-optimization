#include <bits/stdc++.h>
using namespace std;

using ll=long long;
using ld=long double;


int color(char c){
    if ('a'<=c && c<='z') return c-'a';
    if ('A'<=c && c<='Z') return c-'A';
    return -1;
}


struct Operation{
    // source (i, j), leave behind k, direction d (U, D, L, R), distance l
    pair<int,int>source;
    int k;
    char d;
    int l;

    Operation(int i, int j, int k, char d, int l){
        this->source={i, j};
        this->k=k;
        this->d=d;
        this->l=l;
    }

    pair<int, int> dest() const{
        int x=source.first;
        int y=source.second;

        if (d=='U') x-=l;
        else if (d=='D') x+=l;
        else if (d=='L') y-=l;
        else if (d=='R') y+=l;

        return {x, y};
    }

    void print(){
        cout<<source.first<<" ";
        cout<<source.second<<" ";
        cout<<k<<" ";
        cout<<d<<" ";
        cout<<l<<"\n";
    }
};


struct State{
    int N;
    int K;
    vector<vector<char>>grid; // # (Wall), .(Floor), A-L(nest)
    vector<vector<vector<char>>>towers; //Floor with slimes tower[i][j]=[a,b,c,....]
    map<char, pair<int, int>>nests; //Color:(i,j) //locations

    State(int N, int K, const vector<vector<char>>& init){
        this->N=N;
        this->K=K;
        grid=vector(N, vector<char>(N));
        towers=vector(N, vector<vector<char>>(N, vector<char>()));

        for (int i=0;i<N;i++){
            for (int j=0;j<N;j++){
                char cell=init[i][j];

                if ('a'<=cell && cell<='z'){ //slime
                    towers[i][j].push_back(cell);
                    grid[i][j]='.';
                }
                else if ('A'<=cell && cell<='Z'){ //nest
                    nests[cell]={i,j};
                    grid[i][j]=cell;
                }
                else{ //wall or flooe
                    grid[i][j]=cell;
                }
            }
        }
    }

    void returnHome(int i, int j){
        //check if does not has nest
        if (!('A'<=grid[i][j] && grid[i][j]<='Z')) return;

        vector<char>& currTower=towers[i][j];
        while (!currTower.empty() && color(currTower.back())==color(grid[i][j])){
            currTower.pop_back();
        }
    }

    // 1->success, 0-> fail
    bool canApply(const Operation& op) const{
        auto i=op.source.first;
        auto j=op.source.second;
        auto k=op.k;
        auto d=op.d;
        auto l=op.l;
        auto [x,y]=op.dest();

        if (1>l || l>k+1) return false; //noJump

        //check if destination is valid
        if (x<0 || x>=N || y<0 || y>=N) return false;

        // check tower height
        int NstartTower=towers[i][j].size();
        if (NstartTower<=k) return false;
        int nDestTower=towers[x][y].size();
        if (nDestTower+(NstartTower-k)>8) return false; // limit of 8

        //check if wall in between
        if (i!=x){ //check row
            for (int p=min(i, x); p<=max(i, x);p++){
                if (grid[p][j]=='#') return false;
            }
        }else{ //check col
            for (int q=min(j, y); q<=max(j, y);q++){
                if (grid[i][q]=='#') return false;
            }
        }

        return true;
    }

    void apply(const Operation& op){
        assert(canApply(op));

        auto i=op.source.first;
        auto j=op.source.second;
        auto k=op.k;
        auto [x,y]=op.dest();

        vector<char>& currTower = towers[i][j];
        vector<char>& destTower = towers[x][y];

        int nCurrTower=currTower.size();
        for (int p=0; p<nCurrTower-k; p++){
            destTower.push_back(currTower.back());
            currTower.pop_back();
        }

        // returnHome at source & destination
        returnHome(i, j);
        returnHome(x, y);
    }


};


struct Problem{
    State state; //init state

    void read(){
        int N, K;
        cin>>N>>K;
        vector<vector<char>>init;
        for (int i=0;i<N;i++){
            vector<char> temp(N);
            for (char& c:temp) cin>>c;
            init.push_back(temp);
        }
        //build state
        state=State(N, K, init);
    }
};

struct Solution{
    vector<Operation> ops;
    void output(){
        for (auto& op:ops){
            op.print();
        }
    }
};

ll score(const Problem& problem, const Solution& solution){
    ll res=0;

    //calculate score

    return res;
}

Solution initial_solution(const Problem& problem){
    Solution s;



    return s;
}



//Running 
void solve(){
    Problem problem;
    problem.read();

    Solution sol=initial_solution(problem);

    sol.output();
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    #ifndef ONLINE_JUDGE //local run
        freopen("input.txt", "r", stdin);
        freopen("output.txt", "w", stdout);
    #endif

    solve();
}