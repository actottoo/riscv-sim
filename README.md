# riscv-sim

C++로 만드는 RISC-V RV32I 명령어 시뮬레이터 (진행 중)

## 목표
휴학 중 부족한 실습 경험을 키우기 위해 직접 rc32i 명령어 시뮬레이터 제작  (한두 문장: 왜 만드는지)

## 지금 되는 것
- 32비트 명령어(16진수)를 넣으면 opcode, rd, rs1, funct3 를 잘라서 출력 rs2 나 그 외 fucnt 도 가능
  I포맷 즉시값 부호 확장(-2048~2047)

## 실행 방법
```
g++ -std=c++17 -Wall -o decode src/main.cpp
echo 00500093 | ./decode
```

## 결과 로그
```
lsshu@cjlabtop:~/riscv-sim$ g++ -std=c++17 -Wall -o decode src/main.cpp
lsshu@cjlabtop:~/riscv-sim$ echo 00600093 | ./decode
inst  = 0x00600093
opcode = 0x13
rd =  x1
funct3 = 0
rs1 = x0
---

lsshu@cjlabtop:~/riscv-sim$ cat docs/step1-result.txt
inst  = 0x00500093
opcode = 0x13
rd =  x1
funct3 = 0
rs1 = x0
rs2   = x5
funct7 = 0x00
imm_i = 5
---
inst  = 0x002081B3
opcode = 0x33
rd =  x3
funct3 = 0
rs1 = x1
rs2   = x2
funct7 = 0x00
imm_i = 2
---
inst  = 0x407302B3
opcode = 0x33
rd =  x5
funct3 = 0
rs1 = x6
rs2   = x7
funct7 = 0x20
imm_i = 1031
---
inst  = 0x0000A303
opcode = 0x03
rd =  x6
funct3 = 2
rs1 = x1
rs2   = x0
funct7 = 0x00
imm_i = 0
---
inst  = 0xFFB30393
opcode = 0x13
rd =  x7
funct3 = 0
rs1 = x6
rs2   = x27
funct7 = 0x7F
imm_i = -5
---
inst  = 0x80000413
opcode = 0x13
rd =  x8
funct3 = 0
rs1 = x0
rs2   = x0
funct7 = 0x40
imm_i = -2048
---
inst  = 0x7FF00493
opcode = 0x13
rd =  x9
funct3 = 0
rs1 = x0
rs2   = x31
funct7 = 0x3F
imm_i = 2047
---

## 확인방법 
 어셈블로로 만든 기대값 표와 대조, 경계값 -2048~2047

## 막혔던 문제와 해결
- ___
1.첫 회차라 크게 어려움 없이 해결
2.  (v >> 20) & 0x800 으로 11번째 비트 외엔느 마스킹 후 최상위 비트인 11번 비트가 1인지 0인지 알기 위해 2048(2^11) 으로 값 비교 후 4096을 뺄지 말지 결정

## AI 활용 기록
| 날짜 | AI에게 시킨 일 | AI가 틀리거나 애매했던 점 | 검증 방법 | 배운 점 |
|---|---|---|---|---|
| 2026-11-15 | 0x00C00513 해독 | ai 같은 경우 addi x10, x0, 12 를 li a0, 12 로도 쓴다고 했는데 rars 에서는 그렇게 쓰지 않음 | 내 decode 출력, RARS Code 칸  |일치 (rd x10, rs1 x0, funct3 0) / Code 0x00c00513 |  |