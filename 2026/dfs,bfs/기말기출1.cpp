/*
[로직] 8방향으로 붙어 있고 RGB 세 값이 모두 같은 칸이 한 물체 → 아직 방문하지 않은 칸에서 DFS를 시작할 때마다 answer++ (연결 요소 개수)
[문법] board[y][x][3]으로 한 칸의 RGB를 묶어 저장, dt[8][2]={dy,dx}로 8방향 순회. 좌표는 (y,x)=(행,열) 순서로 통일
[엣지] 전부 같은 색이면 재귀 깊이가 최대 N*M → 런타임 에러가 나면 BFS(queue)로 바꿀 것. 시작 칸은 dfs 전에 visited 표시를 안 하지만 이웃이 다시 표시해 줘서 답은 같음
*/
#include <iostream>
#include<vector>
using namespace std;
int board[1000][1000][3];
int visited[1000][1000] = { 0, };
vector<vector<int>>vis;
int N;
int M;
int dt[8][2] = { {0,-1},{-1,-1},{-1,0},{-1,1},{0,1},{1,1},{1,0},{1,-1} };
void dfs(int y, int x, int r, int g, int b) {
	for (int i = 0;i < 8;i++) {
		int nx = x + dt[i][1], ny = y + dt[i][0];
		if (nx >= M || nx < 0 || ny >= N || ny < 0) continue;
		if (r == board[ny][nx][0] && g == board[ny][nx][1] && b == board[ny][nx][2]) {
			if (visited[ny][nx] == 0) {
				visited[ny][nx] = 1;
				dfs(ny, nx, r, g, b);
			}
		}
	}
}


int main() {
	cin >> N >> M;
	for (int i = 0;i < N;i++) {
		for (int j = 0;j < M;j++) {
			for (int k = 0;k < 3;k++) {
				cin >> board[i][j][k];
			}
		}
	}
	int answer = 0;

	for (int i = 0;i < N;i++) {
		for (int j = 0;j < M;j++) {
			if (visited[i][j] == 0) {
				int r = board[i][j][0], g = board[i][j][1], b = board[i][j][2];
				answer++;
				dfs(i, j, r, g, b);
			}
		}
	}
	cout << answer;

}