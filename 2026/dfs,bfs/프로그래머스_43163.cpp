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
/*
[로직] 단어=정점, 한 글자 차이=간선(비용 1)인 그래프로 보면 최소 변환 횟수=최단거리 → BFS로 target을 처음 꺼낸 순간이 답
[문법] queue<pair<string,int>>로 {단어, 단계 수}를 함께 저장, 다음 단계는 cur.second+1로 push (별도 dist 배열 불필요)
[엣지] target이 words에 없으면 큐가 비어 return 0. visited는 push할 때 체크해야 같은 단어가 큐에 중복으로 안 들어감
*/
using namespace std;
int visited[50] = { 0, };
bool comp(string a,string b){
    int len=a.size();
    int cnt =1;
    for(int i=0;i<len;i++){
        if(a[i]!=b[i]){
            if(cnt==0){
                return false;
            }
            else{
                cnt--;
            }
        }
    }
    return true;
}
int bfs(string begin,string target,vector<string>&words){
    queue<pair<string,int>>que;
    que.push({begin,0});
    while(!que.empty()){
        pair<string,int> cur=que.front();
        string word=cur.first;
        if(word==target){
            return cur.second;
        }
        que.pop();
        for(int i=0;i<words.size();i++){
            if(visited[i]==1) continue;
            if(comp(word,words[i])){
                visited[i]=1;
                que.push({words[i],cur.second+1});
            }
        }
    }
    return 0;
}
int solution(string begin, string target, vector<string> words) {
    int answer = 0;
    answer = bfs(begin, target, words);
    return answer;
}
