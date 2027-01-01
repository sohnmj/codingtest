/*
[로직] 동시 이동 = 전원을 이전 칸에서 먼저 제거 → 전원 배치. 들어갈 칸이 정확히 1일 때만 answer++ → 3대가 모여도 1번만 셈
[문법] 목표와 좌표를 비교해 r 먼저, r이 같아지면 c를 1칸씩 이동(if-else if 체인) + comp 0/1/2로 이동중/도착/퇴장 구분
[실수] 제거와 배치를 한 루프에서 해 아직 안 떠난 뒤 로봇과 충돌로 셈 → 루프 2개로 분리. 판 전체 검사 땐 j<100으로 100열 누락
[엣지] 시작 위치 충돌도 세기. 도착한 턴까지는 충돌 대상이라 comp=1로 두고 다음 턴에 제거, comp=2는 다시 빼지 않기
*/
#include<iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include<queue>

using namespace std;
typedef struct robot{
    int r;
    int c;
    int comp;
    int route;
}robot;
int board[101][101]={0,}; 
vector<robot>robots(100);
int answer = 0;
int complete=0;
int robot_cnt;
void robot_move(vector<vector<int>>& points, vector<vector<int>>& routes){
    for(int i=0;i<robot_cnt;i++){
        if(robots[i].comp<=1) board[robots[i].r][robots[i].c]--;
    }
    for(int i=0;i<robot_cnt;i++){
        int cr=robots[i].r,cc=robots[i].c,comp=robots[i].comp;
        if(comp>=1){
            if(comp==1) {
                robots[i].comp++;
                complete++;
            }
            continue;
        }
        int route=robots[i].route;
        int p=routes[i][route+1];
        int dr=points[p-1][0],dc=points[p-1][1];
        if(dr-cr>0){
            cr++;
        }
        else if(dr-cr<0){
            cr--;
        }
        else{
            if(dc>cc){
                cc++;
            }
            else if(dc<cc){
                cc--;
            }
        }
        if(dr==cr&&dc==cc){
            route++;
            if(route==routes[i].size()-1){
                robots[i].comp=1;
            }
        }
        if(board[cr][cc]==1){
            answer++;
        }
        board[cr][cc]++;
        robots[i].r=cr;
        robots[i].c=cc;
        robots[i].route=route;
        
    }
}
int solution(vector<vector<int>> points, vector<vector<int>> routes) {


    robot_cnt=routes.size();

    for(int i=0;i<robot_cnt;i++){
        int p=routes[i][0];
        p--;
        int cr=points[p][0], cc=points[p][1];
        robots[i].r=cr;
        robots[i].c=cc;
        robots[i].route=0;
        robots[i].comp=0;
        if(board[cr][cc]==1){
            answer++;
        }
        board[cr][cc]++;
    }
    while(1){
        if(complete==robot_cnt){
            break;
        }
        robot_move(points,routes);
        
    }
    
    return answer;
}
