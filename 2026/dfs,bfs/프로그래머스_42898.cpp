/*
[로직] BFS는 가까운 칸부터 꺼내므로 꺼낸 칸의 개수는 이미 확정 → 같은 최단거리로 또 도착하면 개수 누적, 첫 도착이면 거리+1과 개수 복사
[문법] dp[y][x][0]=거리, [1]=개수. 개수 누적은 vis 검사 밖에서, 큐 push는 vis로 한 번만(여러 번 넣으면 중복 카운트)
[실수] "오른쪽·아래로만 이동" 조건을 놓치고 4방향으로 풂. 2방향이면 이중 for문 DP(왼쪽+위)로 충분, 이 코드는 4방향 최단경로 개수용 틀
[엣지] 돌아가는 길만 있으면 정답은 0인데 이 코드는 1 이상(dt를 2방향으로 줄이면 해결). 거리 0이 미방문 표시라 시작점은 continue로 제외
*/
#include<iostream>
#include <string>
#include <vector>
#include<map>
#include<queue>
#include<stack>
#include<utility>
#include<algorithm>
#include<cmath>
#include<set>
#include <unordered_map>
int dt[4][2]={{1,0},{-1,0},{0,1},{0,-1}};

using namespace std;
int solution(int m, int n, vector<vector<int>> puddles) {
    int dp[100][100][2]={0,};
    dp[0][0][0]=0;
    dp[0][0][1]=1;
    queue<pair<int,int>>q;
    int mp[100][100]={0,};
    int vis[100][100]={0,};
    vis[0][0]=1;
    for(auto puddle:puddles){
        mp[puddle[1]-1][puddle[0]-1]=1;
    }
    q.push({0,0});
    while(!q.empty()){
        pair<int,int>cur=q.front();
        q.pop();
        int x=cur.first,y=cur.second;
        
        for(int i=0;i<4;i++){
            int nx=x+dt[i][0],ny=y+dt[i][1];
            if(nx<0||nx>=m||ny<0||ny>=n){
                continue;
            }
            if(mp[ny][nx]==1) continue;
            if(ny==0&&nx==0)continue;
            if(dp[ny][nx][0]==dp[y][x][0]+1){
                dp[ny][nx][1]=(dp[ny][nx][1]+dp[y][x][1])%1000000007;
            }
            else if(dp[ny][nx][0]>dp[y][x][0]+1||dp[ny][nx][0]==0){
                dp[ny][nx][1]=dp[y][x][1];
                dp[ny][nx][0]=dp[y][x][0]+1;
            }
            if(vis[ny][nx]==0){
                q.push({nx,ny});
                vis[ny][nx]=1;
            }
        }
    }
    // for(int i=0;i<n;i++){
    //     for(int j=0;j<m;j++){
    //         cout<<dp[i][j][0]<<' ';
    //     }
    //     cout<<endl;
    // }
    return dp[n-1][m-1][1];
}
