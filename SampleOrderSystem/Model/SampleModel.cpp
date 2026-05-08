#include "SampleModel.h"
#include "../nlohmann/json.hpp"
#include <fstream>
#include <algorithm>

using json = nlohmann::json;

bool SampleModel::add(const Sample& s) {
    if (findById(s.id)) return false;
    samples_.push_back(s);
    return true;
}

std::optional<Sample> SampleModel::findById(const std::string& id) const {
    for (const auto& s : samples_)
        if (s.id == id) return s;
    return std::nullopt;
}

std::vector<Sample> SampleModel::findByName(const std::string& keyword) const {
    std::vector<Sample> result;
    for (const auto& s : samples_)
        if (s.name.find(keyword) != std::string::npos) result.push_back(s);
    return result;
}

std::vector<Sample> SampleModel::all() const { return samples_; }

bool SampleModel::updateStock(const std::string& id, int delta) {
    for (auto& s : samples_) {
        if (s.id == id) { s.stock += delta; return true; }
    }
    return false;
}

int SampleModel::totalStock() const {
    int total = 0;
    for (const auto& s : samples_) total += s.stock;
    return total;
}

int SampleModel::count() const { return static_cast<int>(samples_.size()); }

bool SampleModel::save(const std::string& path) const {
    json arr = json::array();
    for (const auto& s : samples_) {
        arr.push_back({
            {"id",          s.id},
            {"name",        s.name},
            {"avgProdTime", s.avgProdTime},
            {"yield",       s.yield},
            {"stock",       s.stock}
        });
    }
    std::ofstream f(path);
    if (!f) return false;
    f << arr.dump(2);
    return true;
}

bool SampleModel::load(const std::string& path) {
    std::ifstream f(path);
    if (!f) return false;
    json arr;
    try { f >> arr; } catch (...) { return false; }
    samples_.clear();
    for (const auto& j : arr) {
        samples_.push_back({
            j.at("id").get<std::string>(),
            j.at("name").get<std::string>(),
            j.at("avgProdTime").get<double>(),
            j.at("yield").get<double>(),
            j.at("stock").get<int>()
        });
    }
    return true;
}
