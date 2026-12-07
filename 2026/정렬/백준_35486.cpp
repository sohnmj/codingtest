/*
[로직] 공통 이웃 c 기준으로 생각: c의 이웃 값들 중 두 개 골라 min|x+y| → 이웃을 값 순 정렬 후 투 포인터 (총 O(M log M))
[문법] 인덱스를 val 기준으로 정렬하는 람다 sort, 전역 val이라 캡처 없이 사용 가능
[실수] while(r<l)로 조건 뒤집어 루프 0회 → LLONG_MAX 출력. 비교 방향 확인
[엣지] 이웃 2개 미만이면 스킵. 합 최대 2*10^9라 long long 필수, llabs 사용
*/
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
vector<ll> val;
vector<vector<int>>adj;
ll ans=LLONG_MAX;
void search(int u){
	int l=0;
	int r=adj[u].size()-1;
	if(adj[u].size()<2){
		return;
	}
	while(r<l){
		ll sm=val[adj[u][r]]+val[adj[u][l]];
		ans=min(ans,llabs(sm));
		if(sm>0){
			r--;
		}
		else if(sm==0){
			break;
		}
		else{
			l++;
		}
	}
}
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    val.assign(n, 0);
    for (int i = 0; i < n; i++) cin >> val[i];

    adj.assign(n, vector<int>());
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        a--, b--;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    for (int i = 0; i < n; i++) {
        sort(adj[i].begin(), adj[i].end(), [](int a, int b) {
            return val[a] < val[b];
        });
    }
    for (int i = 0; i < n; i++) search(i);

    cout << ans << '\n';
    return 0;
}
