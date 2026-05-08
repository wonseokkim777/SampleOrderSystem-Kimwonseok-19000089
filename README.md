# SampleOrderSystem

S-Semi 반도체 회사의 샘플(Sample) 생산 주문 관리 시스템.  
고객 주문 접수부터 생산, 출고까지의 전체 흐름을 관리하는 Win32 콘솔 애플리케이션.

---

## 주요 기능

| 메뉴 | 기능 |
|------|------|
| 시료 관리 | 시료 등록 / 목록 조회 / 이름 검색 |
| 시료 주문 | 고객 주문 접수 → `RESERVED` 상태 생성 |
| 주문 승인/거절 | 재고 기반 자동 분기 → `CONFIRMED` / `PRODUCING` / `REJECTED` |
| 모니터링 | 주문 현황 / 재고 현황 (컬러 바 그래프) |
| 생산라인 조회 | FIFO 생산 큐 확인 및 완료 처리 |
| 출고 처리 | `CONFIRMED` 주문 출고 → `RELEASED` 전환 |

---

## 주문 상태 흐름

```
[RESERVED] ──── 승인 ────▶ 재고 충분 ──▶ [CONFIRMED] ──▶ [RELEASED]
               │                                               (출고)
               │           재고 부족 ──▶ [PRODUCING]
               │                          (생산 완료 후 CONFIRMED)
               └─── 거절 ──▶ [REJECTED]
```

| 상태 | 설명 |
|------|------|
| `RESERVED` | 주문 접수 완료, 승인 대기 |
| `CONFIRMED` | 승인 완료, 출고 대기 (재고 즉시 차감) |
| `PRODUCING` | 재고 부족, 생산 큐 등록 |
| `RELEASED` | 출고 완료 |
| `REJECTED` | 거절 처리 |

---

## 기술 스택

- **언어**: C++17
- **빌드**: Visual Studio 2022 (MSVC v143, x64)
- **JSON**: [nlohmann/json](https://github.com/nlohmann/json) v3.11.3 (단일 헤더)
- **테스트**: Google Test + gMock v1.14.0

---

## 프로젝트 구조

```
SampleOrderSystem/
├── .claude/
│   ├── agents/          # compliance-verifier, doc-consistency-verifier
│   ├── docs/            # prd.md, plan.md
│   └── skills/          # test-driven-development
├── SampleOrderSystem/   # C++ 소스
│   ├── main.cpp
│   ├── Model/           # Sample, Order, ProductionLine (엔티티 + 모델)
│   ├── View/            # Console UI (Win32 컬러 출력)
│   ├── Controller/      # MVC 컨트롤러 6종
│   └── nlohmann/        # json.hpp
├── Tests/
│   ├── googletest/      # Google Test v1.14.0
│   ├── SampleModelTest.cpp
│   ├── OrderModelTest.cpp
│   ├── ProductionLineTest.cpp
│   └── ApprovalLogicTest.cpp
├── CLAUDE.md
└── SampleOrderSystem.sln
```

---

## 빌드 및 실행

### Visual Studio

```
SampleOrderSystem.sln 열기 → 플랫폼: x64 Debug → Ctrl+F5
```

### MSBuild (CLI)

```bat
MSBuild SampleOrderSystem\SampleOrderSystem.vcxproj /p:Configuration=Debug /p:Platform=x64
```

실행 파일 위치: `SampleOrderSystem\x64\Debug\SampleOrderSystem.exe`

> 최초 실행 시 `Data/` 폴더에 샘플 데이터가 자동 생성됩니다.  
> 종료 시 `Data/samples.json`, `Data/orders.json`으로 자동 저장됩니다.

---

## 테스트 실행

```bat
MSBuild Tests\SampleOrderSystemTests.vcxproj /p:Configuration=Debug /p:Platform=x64
Tests\x64\Debug\SampleOrderSystemTests.exe
```

**테스트 현황: 37/37 통과**

| 테스트 클래스 | 건수 | 검증 항목 |
|--------------|------|-----------|
| `SampleModelTest` | 10 | 등록·중복 거부·검색·재고 증감 |
| `OrderModelTest` | 11 | 주문번호 채번·상태 전환·수량 집계 |
| `ProductionLineTest` | 8 | FIFO 순서·생산량 공식(ceil)·완료 처리 |
| `ApprovalLogicTest` | 5 | 재고 충분/부족 분기·실생산량 계산 |
| `ApprovalIntegrationTest` | 3 | 승인 시 재고 차감·출고 시 차감 없음 |

---

## 핵심 비즈니스 로직

**재고 차감 시점 (Note 4)**
- 승인(`CONFIRMED`) 시점에만 재고를 차감한다.
- 출고(`RELEASED`) 시점에는 상태 전환만 수행한다.

**실생산량 계산**
```
부족분    = 주문 수량 − 현재 재고
실생산량  = ceil(부족분 / (수율 × 0.9))
총생산시간 = 평균 생산시간(min/ea) × 실생산량
```

**주문번호 채번 규칙**
```
ORD-{YYYYMMDD}-{NNNN}   예) ORD-20260508-0001
```

**재고 부족 판정 (모니터링)**
```
여유: RESERVED 주문 수량 합 ≤ 현재 재고
부족: 현재 재고 > 0 이고 RESERVED 주문 수량 합 > 현재 재고
고갈: 현재 재고 = 0
```

---

## 기본 제공 시료 데이터

| ID | 시료명 | 생산시간 | 수율 | 초기 재고 |
|----|--------|---------|------|-----------|
| S-001 | 실리콘 웨이퍼-8인치 | 0.5 min/ea | 0.92 | 480 ea |
| S-002 | GaN 에피택셀-4인치 | 0.3 min/ea | 0.78 | 220 ea |
| S-003 | SiC 파워기판-6인치 | 0.8 min/ea | 0.92 | 30 ea |
| S-004 | 포토레지스트-PR7 | 0.2 min/ea | 0.95 | 910 ea |
| S-005 | 산화막 웨이퍼-SiO2 | 0.6 min/ea | 0.88 | 0 ea |
