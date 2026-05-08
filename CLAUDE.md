# CLAUDE.md

## 프로젝트 개요

S-Semi 반도체 회사의 샘플(Sample) 생산 주문 관리 시스템.
C++ Win32 콘솔 애플리케이션, MVC 패턴 적용.

## 문서

- [PRD](.claude/docs/prd.md) — 제품 요구사항 정의서
- [Plan](.claude/docs/plan.md) — 구현 계획 (Phase 1~8)

## 기술 스택

- 언어: C++17
- 빌드: Visual Studio 2022 (v143, x64)
- JSON: nlohmann/json v3.11.3 (단일 헤더)
- 데이터 저장: `Data/samples.json`, `Data/orders.json`

## 프로젝트 구조

```
SampleOrderSystem/
├── .claude/
│   ├── docs/          # prd.md, plan.md
│   ├── agents/        # 에이전트 정의
│   └── skills/        # 커스텀 스킬
├── SampleOrderSystem/ # C++ 소스
│   ├── main.cpp
│   ├── Model/         # Sample, Order, ProductionLine
│   ├── View/          # Console UI (Win32 컬러)
│   ├── Controller/    # MVC 컨트롤러
│   └── nlohmann/      # json.hpp
├── CLAUDE.md
├── README.md
└── SampleOrderSystem.sln
```

## 주문 상태 흐름

```
RESERVED → CONFIRMED (재고 충분)
         → PRODUCING (재고 부족, 생산 큐 등록)
PRODUCING → CONFIRMED (생산 완료 후)
CONFIRMED → RELEASED (출고 처리)
RESERVED  → REJECTED (거절)
```

## 빌드 및 실행

```
# Visual Studio
SampleOrderSystem.sln 열기 → x64 Debug → Ctrl+F5

# MSBuild
MSBuild SampleOrderSystem\SampleOrderSystem.vcxproj /p:Configuration=Debug /p:Platform=x64
```

## 핵심 비즈니스 로직

- **유효재고** = `sample.stock` − CONFIRMED 주문 수량 합산 (출고 대기분 차감)
- **실생산량** = `ceil(부족분 / (yield × 0.9))`
- **주문번호** = `ORD-{YYYYMMDD}-{NNNN}`
- **생산 큐** = FIFO, 단일 라인
- **데이터 저장** = 종료 시 자동 저장, 시작 시 자동 로드
