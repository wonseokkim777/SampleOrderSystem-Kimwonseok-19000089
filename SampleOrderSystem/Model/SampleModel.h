#pragma once
#include "Sample.h"
#include <vector>
#include <optional>
#include <string>

class SampleModel {
public:
    bool add(const Sample& s);
    std::optional<Sample> findById(const std::string& id) const;
    std::vector<Sample> findByName(const std::string& keyword) const;
    std::vector<Sample> all() const;
    bool updateStock(const std::string& id, int delta);
    int totalStock() const;
    int count() const;

    bool load(const std::string& path);
    bool save(const std::string& path) const;

private:
    std::vector<Sample> samples_;
};
