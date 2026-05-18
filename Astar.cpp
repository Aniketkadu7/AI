#include<bits/stdc++.h>
using namespace std;


int n,m;   // dimensions of maze
vector<vector<int>> grid; // maze

struct Node {
    int x,y,g,h,f;

    bool operator<(const Node & other) const{
        return f > other.f;
    }
};

int heuristic(int x1,int y1, int x2, int y2){
    return abs(x1-x2) + abs(y1-y2);
}

bool valid(int x, int y){
    return (x>=0 && x<n && y>=0 && y<m && grid[x][y] == 0);
}

void astar(int sx, int sy,int gx, int gy){
    priority_queue<Node>pq;

    vector<vector<pair<int,int>>> parent(n, vector<pair<int,int>>(m,{-1,-1}));

    vector<vector<int>>gcost(n, vector<int>(m,1e9));

    vector<int> dirx = {1,-1,0,0};
    vector<int>diry = {0,0,1,-1};

    pq.push({sx,sy,0,heuristic(sx,sy,gx,gy),heuristic(sx,sy,gx,gy)});
    gcost[sx][sy] = 0;

    while(!pq.empty()){

        auto p = pq.top();
        pq.pop();

        if(p.g > gcost[p.x][p.y]) continue;

        if(p.x == gx && p.y == gy){
            // we have reached the final node 

            int curx = p.x, cury= p.y;

            vector<pair<int,int>>path;

            while(curx!=sx || cury!= sy){
                path.push_back({curx,cury});

                auto par = parent[curx][cury];

                curx = par.first;
                cury = par.second;
            }

            //printint the path

            path.push_back({sx,sy});

            reverse(path.begin(), path.end());

            for(auto p : path){

                cout<<p.first<<" "<<p.second<<endl;
            }
            cout<<endl;
            return;

        }

        for(int i=0; i<4; i++){

            int nx = p.x + dirx[i];
            int ny = p.y + diry[i];

            if(valid(nx,ny)){

                int newg = gcost[p.x][p.y] + 1;

                if(newg < gcost[nx][ny]){

                    gcost[nx][ny] = newg;

                    int newh= heuristic(nx,ny,gx,gy);

                    int newf = newh+newg;

                    pq.push({nx,ny,newg,newh,newf});

                    parent[nx][ny] = {p.x,p.y};
                }
            }
        }


    }

    cout<<"No path found"<<endl;
}


int main(){

    cout<<"Enter the number of rows and columns in maze(n,m)"<<endl;
    cin>>n>>m;

    grid.resize(n, vector<int>(m));

    cout<<"Enter the maze where 0-> open cell, 1->blocked cell"<<endl;
    for(int i=0; i<n; i++){
        for(int j=0; j<m; j++){

            cin>>grid[i][j];
        }
    }

    int sx,sy;

    cin>>sx>>sy;

    int gx,gy;

    cin>>gx>>gy;

    astar(sx,sy,gx,gy);
}

