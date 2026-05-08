#pragma once
#include <string>

struct Sample {
    std::string id;           // "S-001"
    std::string name;         // "실리콘 웨이퍼-8인치"
    double      avgProdTime;  // min/ea
    double      yield;        // 0.0 ~ 1.0
    int         stock;        // ea
};
