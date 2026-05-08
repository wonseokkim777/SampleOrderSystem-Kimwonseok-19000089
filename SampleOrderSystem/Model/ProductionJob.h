#pragma once
#include <string>

struct ProductionJob {
    std::string orderId;
    std::string sampleId;
    int         shortage;      // 부족분 (ea)
    int         actualQty;     // 실 생산량 = ceil(부족분 / (yield * 0.9))
    double      totalMinutes;  // avgProdTime * actualQty
};
