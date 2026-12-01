/*
[로직] 종료 시각 정렬 후 dp[i]=0~i번 중 최대 수익(단조 증가) → 안 겹치는 미팅 중 맨 뒤 하나 dp[k-1]만 보면 됨 (O(N log N))
[문법] upper_bound(ends, s_i)-begin = 종료<=시작인 개수 k. 끝=시작 허용이라 lower 말고 upper. sort 람다 인자 타입은 원소 타입(vector<ll>)과 일치시킬 것
[실수] 시각(10^9)을 인덱스로 잡으려다 메모리 걱정 → 미팅 번호로. dp를 "j로 끝나는"으로 잡아 O(N^2), dp[i] 저장 누락, vector<int>(1000) 크기·오버플로
[엣지] N=1이면 루프 1번에 dp[0]=p, 답 dp[N-1]. 합 최대 10^5*10^9라 ll 필수. 자기 자신은 e>s라 k-1 범위에 안 들어감
*/
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;

int main() {
	int N;
	cin >> N;
	vector<vector<ll>> ts(N, vector<ll>(3));
	for (int i = 0; i < N; i++)
		for (int j = 0; j < 3; j++)
			cin >> ts[i][j];

	sort(ts.begin(), ts.end(), [](const vector<ll>& a, const vector<ll>& b) {
		return a[1] < b[1];   // 종료 시각 오름차순
		});

	vector<ll> ends(N);       // 정렬된 종료 시각만 따로 (이분탐색용)
	for (int i = 0; i < N; i++) ends[i] = ts[i][1];

	vector<ll> dp(N);         // dp[i] = 0~i번 중에서 골랐을 때 최대 수익
	for (int i = 0; i < N; i++) {
		// 종료 시각 <= 내 시작 시각인 미팅 개수 = k → 그중 마지막은 k-1번
		int k = upper_bound(ends.begin(), ends.end(), ts[i][0]) - ends.begin();
		ll take = ts[i][2] + (k > 0 ? dp[k - 1] : 0);   // i번을 고르는 경우
		ll skip = (i > 0 ? dp[i - 1] : 0);              // i번을 안 고르는 경우
		dp[i] = max(take, skip);
	}
	cout << dp[N - 1];
}