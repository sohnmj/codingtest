/*
[로직] 시뮬레이션. 구름 이동은 wrap, 물복사는 wrap 없이 범위 체크. 이동 후 위치 = 사라질 구름 칸이라 vis로 표시해 5단계 제외에 씀
[문법] C++ %는 왼쪽 부호를 따라감(-3%5=-3). m%=N 후 (x+N)%N 또는 ((x%N)+N)%N으로 양수화
[실수] m%=N 없이 (x+N)%N만 쓰면 s가 N보다 커서 x<-N일 때 여전히 음수 → 이동 거리부터 줄일 것
[엣지] 비 먼저 내려 구름 칸은 전부 1 이상이라 복사를 제자리에서 더해도 ==0 판정 안 바뀜. vis는 마지막 순회에서 바로 0으로 초기화
*/
#include <iostream>
#include<vector>
using namespace std;
vector<vector<int>>board;
vector<vector<int>>vis;
int N;
int M;
int dt[8][2] = { {0,-1},{-1,-1},{-1,0},{-1,1},{0,1},{1,1},{1,0},{1,-1} };
void moveCloud(int d, int m, vector<pair<int, int>>& candidate) {
	m %= N;

	for (auto& idx : candidate) {
		idx.first = (idx.first + m * dt[d][0] + N) % N;
		idx.second = (idx.second + m * dt[d][1] + N) % N;
		vis[idx.first][idx.second] = 1;
	}
}
void magic(int y, int x) {
	int dw = 0;
	for (int i = 1;i < 8;i += 2) {
		int ny = y + dt[i][0], nx = x + dt[i][1];
		if (ny < 0 || ny >= N || nx < 0 || nx >= N) continue;
		if (board[ny][nx] == 0)continue;
		dw++;
	}
	board[y][x] += dw;
}

int main() {
	cin >> N >> M;
	board.assign(N, vector<int>(N));
	vis.assign(N, vector<int>(N, 0));
	vector<pair<int, int>>candidate;
	for (int i = 0;i < N;i++) {
		for (int j = 0;j < N;j++) {
			cin >> board[i][j];
		}
	}
	candidate.push_back({ N - 1,0 });
	candidate.push_back({ N - 1,1 });
	candidate.push_back({ N - 2,0 });
	candidate.push_back({ N - 2,1 });
	for (int i = 0;i < M;i++) {
		int d, m;
		cin >> d >> m;
		d--;
		moveCloud(d, m, candidate);
		for (auto idx : candidate) {
			board[idx.first][idx.second]++;
		}
		for (auto idx : candidate) {
			magic(idx.first, idx.second);
			vis[idx.first][idx.second] = 1;
		}
		//for (int i = 0;i < N;i++) {
		//	for (int j = 0;j < N;j++) {
		//		cout << board[i][j] << ' ';
		//	}
		//	cout << endl;
		//}
		candidate.clear();
		for (int i = 0;i < N;i++) {
			for (int j = 0;j < N;j++) {
				if (vis[i][j] == 0 && board[i][j] >= 2) {
					candidate.push_back({ i,j });
					board[i][j] -= 2;
				}
				vis[i][j] = 0;
			}
		}

	}
	int answer = 0;
	for (int i = 0;i < N;i++) {
		for (int j = 0;j < N;j++) {
			answer += board[i][j];
		}
	}
	cout << answer;

}