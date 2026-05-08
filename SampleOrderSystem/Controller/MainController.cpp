#include "MainController.h"
#include "../View/Console.h"
#include <iostream>
#include <iomanip>
#include <ctime>

const std::string MainController::kSamplesFile = "Data/samples.json";
const std::string MainController::kOrdersFile  = "Data/orders.json";

MainController::MainController()
    : sampleCtrl_(sampleModel_, sampleView_),
      orderCtrl_(sampleModel_, orderModel_, orderView_),
      approvalCtrl_(sampleModel_, orderModel_, prodLine_,
                    orderView_, prodView_, dispatcher_),
      releaseCtrl_(orderModel_, sampleModel_, orderView_, dispatcher_),
      monitorCtrl_(sampleModel_, orderModel_, monitorView_),
      prodCtrl_(sampleModel_, orderModel_, prodLine_, prodView_, dispatcher_)
{
    dispatcher_.addListener(&eventLogger_);
}

void MainController::run() {
    loadData();
    if (sampleModel_.count() == 0) seedDefaultSamples();

    while (true) {
        clearScreen();
        showMainMenu();

        int ch = 0;
        std::cin >> ch;
        std::cin.ignore(1000, '\n');

        switch (ch) {
        case 1: sampleCtrl_.run();   break;
        case 2: orderCtrl_.run();    break;
        case 3: approvalCtrl_.run(); break;
        case 4: monitorCtrl_.run();  break;
        case 5: prodCtrl_.run();     break;
        case 6: releaseCtrl_.run();  break;
        case 7: runStockAlert();     break;
        case 0:
            saveData();
            std::cout << "\n  데이터를 저장하고 종료합니다.\n";
            return;
        default:
            break;
        }
    }
}

void MainController::showMainMenu() {
    time_t now = time(nullptr);
    struct tm t;
    localtime_s(&t, &now);
    char timeBuf[20];
    strftime(timeBuf, sizeof(timeBuf), "%Y-%m-%d %H:%M:%S", &t);

    printLine('=', 62);
    printColored("   S-Semi 반도체 샘플 생산주문 관리 시스템\n", Color::Cyan);
    printLine('=', 62);

    int sampleCount = sampleModel_.count();
    int totalStock  = sampleModel_.totalStock();
    int orderCount  = orderModel_.totalCount();
    int prodWait    = prodLine_.pendingCount() + (prodLine_.hasWork() ? 1 : 0);

    std::cout << "  등록 시료: " << std::setw(3) << sampleCount
              << "종  │  총 재고: " << std::setw(6) << totalStock
              << " ea  │  전체 주문: " << std::setw(4) << orderCount
              << "건  │  생산대기: " << prodWait << "건\n";
    std::cout << "  현재 시각: " << timeBuf << "\n";
    printLine('-', 62);

    std::cout << "  [1] 시료 관리\n";
    std::cout << "  [2] 시료 주문\n";
    std::cout << "  [3] 주문 승인/거절\n";
    std::cout << "  [4] 모니터링\n";
    std::cout << "  [5] 생산라인 조회/완료\n";
    std::cout << "  [6] 출고 처리\n";
    std::cout << "  [7] 재고 경보\n";
    std::cout << "  [0] 종료\n";
    printLine('=', 62);
    std::cout << "  선택: ";
}

void MainController::runStockAlert() {
    clearScreen();
    printLine('=', 62);
    printColored("   [재고 경보]\n", Color::Cyan);
    printLine('=', 62);
    std::cout << "  경보 기준 재고 수량 (ea, 기본값 50): ";
    int threshold = 50;
    std::string input;
    std::getline(std::cin, input);
    if (!input.empty()) {
        try { threshold = std::stoi(input); } catch (...) {}
    }
    printLine('-', 62);

    // IAlertSink 구현 (콘솔 출력)
    struct ConsoleAlertSink : IAlertSink {
        void onLowStock(const std::string& id, const std::string& name,
                        int stock, int thr) override {
            setColor(Color::Yellow);
            std::cout << "  [주의] " << id << " " << name
                      << " — 재고 " << stock << " ea (기준 " << thr << " ea 미만)\n";
            resetColor();
        }
        void onStockOut(const std::string& id, const std::string& name) override {
            setColor(Color::Red);
            std::cout << "  [고갈] " << id << " " << name << " — 재고 없음!\n";
            resetColor();
        }
    } alertSink;

    StockAlertService svc(sampleModel_, alertSink);
    int count = svc.checkAll(threshold);

    printLine('-', 62);
    if (count == 0)
        printColored("  모든 시료 재고 정상입니다.\n", Color::Green);
    else
        std::cout << "  총 " << count << " 건의 경보가 발생했습니다.\n";
    printLine('=', 62);
    pausePrompt();
}

void MainController::loadData() {
    sampleModel_.load(kSamplesFile);
    orderModel_.load(kOrdersFile);
}

void MainController::saveData() {
    system("if not exist Data mkdir Data");
    sampleModel_.save(kSamplesFile);
    orderModel_.save(kOrdersFile);
}

void MainController::seedDefaultSamples() {
    sampleModel_.add({"S-001", "실리콘 웨이퍼-8인치",  0.5, 0.92, 480});
    sampleModel_.add({"S-002", "GaN 에피택셀-4인치",  0.3, 0.78, 220});
    sampleModel_.add({"S-003", "SiC 파워기판-6인치",  0.8, 0.92,  30});
    sampleModel_.add({"S-004", "포토레지스트-PR7",    0.2, 0.95, 910});
    sampleModel_.add({"S-005", "산화막 웨이퍼-SiO2", 0.6, 0.88,   0});
}
