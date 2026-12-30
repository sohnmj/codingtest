/*
[로직] 조건대로 두 명씩 세우면 같은 사람이 또 나올 때 꼬임 → 8명을 먼저 다 세우고(8!=40320) 조건은 나중에 검사
[문법] next_permutation은 정렬된 상태에서 시작 + do-while로 돌려야 첫 순열까지 포함해 전부 순회
[실수] DFS로 조건 기준 배치하다 중복 등장에서 막힘. 이후 return answer 누락으로 segfault(반환 없는 함수 = UB)
[엣지] 거리 = 사이에 있는 사람 수라 abs(ui-vi)-1, 바로 옆이면 0. <, >는 간격이 dist와 같아도 탈락
*/
#include <bits/stdc++.h>

using namespace std;

int solution(int n, vector<string> data) {
    int answer = 0;
    string line = "ACFJMNRT";

    do {
        bool ok = true;
        for (const string& dt : data) {
            char u = dt[0], v = dt[2];
            char opt = dt[3];
            int dist = dt[4] - '0';
            int ui = 0, vi = 0;
            for (int i = 0; i < 8; i++) {
                if (line[i] == u) ui = i;
                if (line[i] == v) vi = i;
            }
            int gap = abs(ui - vi) - 1;   // 사이에 있는 사람 수

            if (opt == '=') {
                if (dist != gap) { ok = false; break; }
            }
            else if (opt == '<') {
                if (dist <= gap) { ok = false; break; }
            }
            else {
                if (dist >= gap) { ok = false; break; }
            }
        }
        if (ok) answer++;
    } while (next_permutation(line.begin(), line.end()));

    return answer;
}
