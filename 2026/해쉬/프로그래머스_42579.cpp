/*
[로직] 장르 문자열→번호로 바꿔 장르별 곡 인덱스를 모음. 정렬 기준이 장르(총합)/곡(재생수) 2단계라 따로 정렬하고 장르마다 앞 2곡만 뽑기
[문법] m.find(key)==m.end()면 key가 없음(m[key]는 없으면 0으로 자동 생성되니 먼저 확인) / 정렬 람다에서 바깥 변수 plays를 쓰려면 [&] 캡처
[실수] 새 장르 확인은 find()==end()인데 !=로 반대로 씀, 캡처를 &[]로 씀, 번호는 0~genre_cnt-1이라 i<genre_cnt인데 genre_cnt-1까지만 돌림
[엣지] 곡이 1개뿐인 장르는 size()>1일 때만 두 번째 곡 추가, 재생수가 같으면 고유번호 작은 순(a<b)
*/
#include <bits/stdc++.h>

using namespace std;

vector<int> solution(vector<string> genres, vector<int> plays) {
    vector<int> answer;
    unordered_map<string,int>genre_idx;
    vector<vector<int>>genre_songs(100);
    int genre_cnt=0;
    int i=0;
    for(string genre:genres){
        int idx;
        if(genre_idx.find(genre)==genre_idx.end()){
            genre_idx[genre]=genre_cnt++;
        }
        idx=genre_idx[genre];
        genre_songs[idx].push_back(i++);
    }
    vector<pair<int,int>>genre_score;
    for(int i=0;i<genre_cnt;i++){
        int sm=0;
        sort(genre_songs[i].begin(),genre_songs[i].end(),[&](int a,int b){
            if(plays[a]==plays[b]){
                return a<b;
            }
            return plays[a]>plays[b];
        });
        for(int j:genre_songs[i]){
            sm+=plays[j];
        }
        genre_score.push_back({sm,i});
    }
    sort(genre_score.begin(),genre_score.end(),[](pair<int,int>&a,pair<int,int>&b){
        return a.first>b.first;
    });
    for(auto cur:genre_score){
        int genre=cur.second;
        answer.push_back(genre_songs[genre][0]);
        if(genre_songs[genre].size()>1){
            answer.push_back(genre_songs[genre][1]);
        }
    }
    
    return answer;
}
