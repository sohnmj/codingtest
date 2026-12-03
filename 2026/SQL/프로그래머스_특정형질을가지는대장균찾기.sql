/*
[로직] ECOLI_DATA에서 비트 조건(2번 없음, 1·3번 중 하나 이상)에 맞는 개체 수 세기
[문법] 형질 n번은 비트값 2^(n-1) → &1, &2, &4. MySQL은 &가 =보다 먼저 계산 (C++은 반대라 괄호 습관)
[실수] COUNT(GENOTYPE=1)로 조건 개수 세려다 틀림 → COUNT는 NULL만 빼서 0(거짓)도 셈. SUM(조건) 또는 COUNT(CASE WHEN 조건 THEN 1 END)
[엣지] 별칭 COUNT는 함수명과 같아서 다른 DB에선 오류 가능 → AS `COUNT`. 1번 또는 3번은 GENOTYPE&5>0으로 줄일 수 있음
*/
SELECT COUNT(ID) COUNT
FROM ECOLI_DATA
WHERE GENOTYPE&2=0 AND(GENOTYPE&1>0 OR GENOTYPE&4>0)
