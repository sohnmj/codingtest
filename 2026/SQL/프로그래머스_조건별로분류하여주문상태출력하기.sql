/*
[로직] FOOD_ORDER에서 OUT_DATE를 5/1 기준으로 3분류
[문법] CASE WHEN 조건 THEN 값 ... ELSE 값 END AS 별칭, DATE_FORMAT(OUT_DATE, '%Y-%m-%d')로 시간 부분 제거
[실수] END 뒤 별칭(출고여부), ORDER BY, 날짜 형식을 빠뜨리고 테이블명도 오타 → 제출 전 컬럼명·정렬·예시 출력 형식 확인
[엣지] NULL은 <=, > 비교가 모두 참이 아니라 ELSE(출고미정)로 감. ELSE를 출고대기로 쓰려면 IS NULL 조건을 먼저, 5/1 당일은 <=로 출고완료에 포함
*/
SELECT ORDER_ID,
       PRODUCT_ID,
       DATE_FORMAT(OUT_DATE, '%Y-%m-%d') AS OUT_DATE,
       CASE WHEN OUT_DATE <= '2022-05-01' THEN '출고완료'
            WHEN OUT_DATE > '2022-05-01' THEN '출고대기'
            ELSE '출고미정'
       END AS 출고여부
FROM FOOD_ORDER
ORDER BY ORDER_ID;
