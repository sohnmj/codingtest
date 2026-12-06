/*
[로직] b 시작점을 오른쪽으로 밀며, b보다 앞에서 시작하는 A 구간합 최댓값 ma만 들고 가면 a<b 조건 자동 충족 (O(N))
[문법] 슬라이딩 윈도우: sum -= x[s]; sum += x[s+K]로 구간 한 칸 이동. 안쪽 while로 sa를 sb 직전까지 따라오게 함
[실수] cin >> N,K는 쉼표 연산자라 K를 안 읽음(컴파일 에러 없음!) → cin >> N >> K. 변수명 대소문자(k/K) 혼동
[엣지] a<b라 b는 1부터 시작(0-index). 음수 값이 있으니 최댓값은 0 말고 첫 구간 값으로 초기화. 합 최대 2*10^8이라 int OK
*/
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;

int main() {
	int N,K;
	cin >> N>>K;
	int suma=0;
	int sumb=0;
	vector<int>a(N);
	vector<int>b(N);
	for(int j=0;j<N;j++){
		cin>>a[j];
		if(j<K){
			suma+=a[j];
		}
	}
	for(int j=0;j<N;j++){
		cin>>b[j];
		if(j>=1&&j<=K){
			sumb+=b[j];
		}
	}
	int sa=0,sb=1;
	int ma=suma;
	int mb=sumb;
	int max_sum=ma+sumb;
	while(sb<N-K){
		while(sa<sb){
			suma-=a[sa];
			suma+=a[sa+K];
			if(ma<suma){
				ma=suma;
			}
			sa++;
		}
		sb++;
		sumb-=b[sb-1];
		sumb+=b[sb+K-1];
		if(max_sum<sumb+ma){
			max_sum=sumb+ma;
		}

	}
	cout<<max_sum;
}
