#pragma once
#include "../Model/SampleModel.h"
#include "../Model/OrderModel.h"
#include "../Model/ProductionLine.h"
#include "../View/SampleView.h"
#include "../View/OrderView.h"
#include "../View/ProductionView.h"
#include "../View/MonitorView.h"
#include "../Service/StockAlertService.h"
#include "../Service/OrderEventDispatcher.h"
#include "../Service/ConsoleEventLogger.h"
#include "SampleController.h"
#include "OrderController.h"
#include "ApprovalController.h"
#include "ReleaseController.h"
#include "MonitorController.h"
#include "ProductionController.h"
#include <string>

class MainController {
public:
    MainController();
    void run();

private:
    // Models
    SampleModel    sampleModel_;
    OrderModel     orderModel_;
    ProductionLine prodLine_;

    // Services
    OrderEventDispatcher dispatcher_;
    ConsoleEventLogger   eventLogger_;

    // Views
    SampleView     sampleView_;
    OrderView      orderView_;
    ProductionView prodView_;
    MonitorView    monitorView_;

    // Controllers
    SampleController     sampleCtrl_;
    OrderController      orderCtrl_;
    ApprovalController   approvalCtrl_;
    ReleaseController    releaseCtrl_;
    MonitorController    monitorCtrl_;
    ProductionController prodCtrl_;

    void showMainMenu();
    void runStockAlert();
    void loadData();
    void saveData();
    void seedDefaultSamples();

    static const std::string kSamplesFile;
    static const std::string kOrdersFile;
};
