/*
[로직] 각 칸까지의 최대합은 바로 위·왼쪽 위 두 칸의 최대합에만 의존 → 위에서 아래로 dp 채우고 마지막 행 최댓값이 답
[문법] dt 방향 배열로 (i-1,k), (i-1,k-1) 두 칸만 탐색. 방향이 2개뿐이면 max(dp[i-1][k-1], dp[i-1][k]) 한 줄이 더 간단
[실수] 범위 체크를 nx>i로 해서 윗행에 없는 dp[i-1][i](초기화 안 된 쓰레기값)를 읽음 → 윗행 인덱스는 0~i-1, 지역 배열은 ={0}으로 초기화
[엣지] 높이 1이면 for문이 안 돌아 0 반환 → answer=triangle[0][0]으로 시작. 값이 0 이상이라 ans=0 시작 OK, 최대합 약 500만이라 int 충분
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

using namespace std;
int dt[2][2]={{-1,0},{-1,-1}};
int solution(vector<vector<int>> triangle) {
    int len=triangle.size();
    int dp[500][500]={0};
    dp[0][0]=triangle[0][0];
    int answer=dp[0][0];
    for(int i=1;i<len;i++){
        for(int k=0;k<=i;k++){
            int ans=0;
            int ny,nx;
            for(int j=0;j<2;j++){
                ny=i+dt[j][0];
                nx=k+dt[j][1];
                if(nx>i-1||nx<0||ny<0){
                    continue;
                }
                ans=max(ans,dp[ny][nx]+triangle[i][k]);
            }
            dp[i][k]=ans;
            if(i==len-1){
                answer=max(ans,answer);
            }
        }
    }
    return answer;
}
